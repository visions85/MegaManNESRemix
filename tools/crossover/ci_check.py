#!/usr/bin/env python3
"""The checks GitHub runs on every push and pull request (.github/workflows/check.yml). They need no game files.

  tools/crossover/ci_check.py [repo] [linux] [windows]      (no name: all three)

repo     nesrecomp and recomp-ui are still submodules, no game, key or program file is in git, CMakeLists.txt lists every
         source file.
linux    every file in src/ compiles with gcc.
windows  every file in src/ compiles with MinGW, and no pointer to a weak function lands beside it. That fault left
         MM5's castle without enemies in every Windows release before 0.97.2, with no warning from the compiler.

They do not link the game or start it: that takes a Mega Man 6 ROM. Needs gcc, SDL2's headers and x86_64-w64-mingw32-gcc.
"""
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import os
import re
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
ENGINE = ROOT / 'nesrecomp'
SUBMODULES = ('nesrecomp', 'recomp-ui')
# Never in git: games, their archives and sounds, signing keys, built programs.
BAD_NAMES = re.compile(r'\.(nes|unf|unif|fds|wad|brsar|brstm|arc|zip|7z|rar|pttune|ptcop|keystore|jks|p12|pem|exe|dll|so|dylib|apk|dmg|appimage)$', re.I)
BAD_STARTS = {b'NES\x1a': 'an NES game', b'\0\0\0\x20Is\0\0': 'a Wii WAD', b'RSAR': 'a Wii sound archive', b'PK\x03\x04': 'a zip archive',
              b'7z\xbc\xaf': 'a 7z archive', b'\xfe\xed\xfe\xed': 'a signing key', b'\x7fELF': 'a program', b'MZ': 'a Windows program'}
PRIVATE_KEY = re.compile(rb'^-----BEGIN [A-Z ]*PRIVATE KEY-----', re.M)

# What CMake gives these files. A new engine folder or switch that src/ needs goes in here too.
INCLUDES = ['nesrecomp/runner/cyc', 'nesrecomp/include', 'nesrecomp/runner/include', 'recomp-ui/src', 'recomp-ui/src/common',
            'nesrecomp/content/megaman', 'src', 'nesrecomp/runner/src', 'nesrecomp/runner/src/netplay',
            'nesrecomp/lib/retcomm-rbengine/include', 'nesrecomp/lib/recomp-net/include']
DEFINES = ['CYC_BUILD_REVISION="check"', 'CYC_BUILD_VERSION="0"', 'CYC_ENGINE_WIDESCREEN=1', 'CYC_GAME_BUTTONS=15', 'CYC_GAME_PLAYERS=2',
           'CYC_GAME_REGION=0', 'CYC_LAUNCHER_ROM_SHA256="0"', 'CYC_MOD_GAME_ID="mega-man-6-usa"', 'CYC_MOD_ROM_CRC32="0"', 'CYC_WITH_GLSL',
           'CYC_WITH_RECOMP_UI', 'CYC_WITH_SDL', 'NESRECOMP_ENABLE_MODS=1', 'NESRECOMP_GAME_PLAYERS=2', 'NESRECOMP_GAME_VERSION="0"',
           'NESRECOMP_NATIVE_INTERVALS=1', 'NESRECOMP_NATIVE_WAIT_LOOPS=1', 'NESRECOMP_NET=1', 'NESRECOMP_PPU_HLE=1', 'NESRECOMP_PPU_NATIVE=1',
           'NES_HOST_HAS_RECOMP_UI=1', 'NES_NET_HAS_SOURCE_ID=1', 'RECOMP_LAUNCHER', 'RECOMP_UI_ENABLE_MODS=1', 'RECOMP_UI_HAS_NETPLAY_HOST=1',
           'RNET_ENABLE_ICE=1', 'SDL_MAIN_HANDLED', 'NDEBUG']
# Faults that newer compilers (Fedora's MinGW, Apple's clang) refuse and older ones only warn about. ("-w" would silence these too.)
STRICT = ['implicit-function-declaration', 'implicit-int', 'int-conversion', 'incompatible-pointer-types', 'return-type']


def git(*args):
    return subprocess.run(['git', '-C', str(ROOT), *args], check=True, capture_output=True).stdout


def listed_sources():
    return set(re.findall(r'\$\{CMAKE_SOURCE_DIR\}/(src/\w+\.c)\b', (ROOT / 'CMakeLists.txt').read_text()))


def check_repo():
    bad, modes = [], {}
    for entry in git('ls-files', '-s', '-z').split(b'\0'):
        if entry:
            info, name = entry.split(b'\t', 1)
            modes[name.decode()] = info.split()[0].decode()
    for name in SUBMODULES:
        if modes.get(name) != '160000':
            bad.append(f'{name} is no submodule any more (mode {modes.get(name, "none: it is gone")}). '
                       'A worktree\'s link or folder was probably committed: stage files by name, not with "commit -a".')
    for name, mode in modes.items():
        if mode == '160000':
            continue
        if BAD_NAMES.search(name):
            bad.append(f'{name}: this kind of file does not belong in git')
            continue
        path = ROOT / name
        if mode == '120000' or not path.is_file():
            continue
        data = path.read_bytes()
        what = next((w for start, w in BAD_STARTS.items() if data.startswith(start)), None)
        if what or PRIVATE_KEY.search(data):
            bad.append(f'{name}: this looks like {what or "a private key"}')
    listed, there = listed_sources(), {n for n in modes if re.fullmatch(r'src/\w+\.c', n)}
    bad += [f'{n} is not in CMakeLists.txt, so it is not built' for n in sorted(there - listed)]
    bad += [f'{n} is in CMakeLists.txt but not in git' for n in sorted(listed - there)]
    return bad, f'{len(modes)} files in git'


def proto_sheet(folder):
    """mm6_proto_sheet.h, as CMakeLists.txt makes it from the two pictures."""
    art = ROOT / 'mods/preloaded/packages/mega-man-6-usa.character.protoman/1.0.0/assets'
    text = (ROOT / 'src/mm6_proto_sheet.h.in').read_text()
    for key, name in (('MM6_PROTO_PNG_BYTES', 'protoman.png'), ('MM6_PROTO_JUMP_PNG_BYTES', 'jump-open.png')):
        text = text.replace(f'@{key}@', ','.join(map(str, (art / name).read_bytes())))
    (folder / 'mm6_proto_sheet.h').write_text(text)


def misplaced_weak(obj):
    """{name: offset} of the weak symbols in a COFF object that something points beside instead of at."""
    b = obj.read_bytes()
    if b[:4] == b'\0\0\xff\xff':     # the format for many sections
        sections, (table, count), head, size = struct.unpack_from('<I', b, 44)[0], struct.unpack_from('<II', b, 48), 56, 20
    else:
        sections, (table, count), head, size = struct.unpack_from('<H', b, 2)[0], struct.unpack_from('<II', b, 8), 20, 18
    strings, weak, i = table + count * size, {}, 0
    while i < count:
        e = b[table + i * size:table + (i + 1) * size]
        if e[size - 2] == 105:       # IMAGE_SYM_CLASS_WEAK_EXTERNAL
            name = e[:8].rstrip(b'\0') if e[:4] != b'\0\0\0\0' else b[strings + struct.unpack_from('<I', e, 4)[0]:].split(b'\0', 1)[0]
            weak[i] = name.decode('latin1')
        i += 1 + e[size - 1]
    found = {}
    for k in range(sections):
        s = head + k * 40
        raw, relocs = struct.unpack_from('<II', b, s + 20)
        for j in range(struct.unpack_from('<H', b, s + 32)[0]):
            at, symbol, kind = struct.unpack_from('<IIH', b, relocs + j * 10)
            if symbol in weak:
                offset = struct.unpack_from('<q' if kind == 1 else '<i', b, raw + at)[0]   # 1: a 64-bit address
                if offset:
                    found[weak[symbol]] = offset
    return found


def compile_all(windows):
    sources = sorted(ROOT / n for n in listed_sources() if (ROOT / n).is_file())
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        proto_sheet(tmp)
        flags = ['-std=gnu11', '-O1', *(f'-Werror={w}' for w in STRICT), *(f'-D{d}' for d in DEFINES), f'-I{tmp}',
                 *(f'-I{ROOT / i}' for i in INCLUDES), *(f'-I{p}' for p in sorted(ENGINE.glob('external/shared-cores/*/include')))]
        if windows:
            command = ['x86_64-w64-mingw32-gcc', *flags, f'-I{ENGINE / "runner/external/SDL2/include"}', '-c']
        else:
            sdl = subprocess.run(['pkg-config', '--cflags', 'sdl2'], check=True, capture_output=True, text=True).stdout.split()
            command = ['gcc', *flags, *sdl, '-fsyntax-only']

        def one(path):
            obj = tmp / (path.stem + '.obj')
            r = subprocess.run([*command, str(path), *(['-o', str(obj)] if windows else [])], capture_output=True, text=True)
            if r.returncode:
                lines = r.stderr.splitlines()     # from the first error on, without the warnings before it
                first = next((i for i, line in enumerate(lines) if 'error:' in line), 0)
                return [f'src/{path.name} does not compile:\n' + '\n'.join(lines[first:first + 30])]
            return [f'src/{path.name}: Windows would miss {name} by {offset} bytes. Give it no weak default with a body in this file; '
                    'call the real function.' for name, offset in misplaced_weak(obj).items()] if windows else []

        with ThreadPoolExecutor(os.cpu_count()) as pool:
            return [line for lines in pool.map(one, sources) for line in lines], f'{len(sources)} source files'


CHECKS = {'repo': check_repo, 'linux': lambda: compile_all(False), 'windows': lambda: compile_all(True)}


def main():
    names = sys.argv[1:] or list(CHECKS)
    if any(n not in CHECKS for n in names):
        sys.exit(__doc__)
    failed = False
    for name in names:
        bad, seen = CHECKS[name]()
        print(f'{name}: {seen}, ' + (f'{len(bad)} wrong' if bad else 'all right'), flush=True)
        for line in bad:
            print(f'  {line}', flush=True)
        failed |= bool(bad)
    sys.exit(failed)


if __name__ == '__main__':
    main()
