#!/usr/bin/env python3
"""Does every system compute the same game? (online play between systems depends on it)

  state_compare.py run OUT_DIR --rom-dir DIR [-j N] [--part K/N] [--only NAME,...] -- COMMAND ...
  state_compare.py cmp OUT_DIR OUT_DIR ...

run: every routes/x-*.route with a full save state each 250 frames, kept as one digest per record.
     COMMAND starts the build (Windows build on Linux: wine PATH.exe). TMPDIR needs a few MB per job.
cmp: what differs from the first. AOUT, MOUT and PIC* are this computer's sound and picture buffers: the online
     check leaves them out, and so does the verdict. Exit 0 = the same in everything else.
Run it once per system, copy the folders together, then cmp. Needs the player's ROMs (read at run time only)."""
import collections, glob, hashlib, os, shutil, struct, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__)); EVERY = 250
LOCAL = ("AOUT", "MOUT", "PIC")


def records(b):
    out, at = [("head", b[:32])], 32
    while len(b) - at >= 8:
        n = struct.unpack_from("<I", b, at + 4)[0]
        if n > len(b) - at - 8: break
        tag, v = b[at:at + 4].decode("latin1").strip(), b[at + 8:at + 8 + n]
        if tag in ("MOD", "MOUT"): tag += "/" + v[:64].split(b"\0")[0].decode().replace(" ", "_")
        out.append((tag, v)); at += 8 + n
    return out


def one(route, cmd, roms, out):
    name = os.path.basename(route)[:-6]; L = open(route).read().split("\n"); args = L[0][8:].split()
    frames = range(EVERY - 1, int(args[args.index("--frames") + 1]), EVERY)
    env = dict(os.environ, MM6_SELECT_PAGE="6", SDL_AUDIODRIVER="dummy")
    if cmd[0] != "wine": env["SDL_VIDEODRIVER"] = "dummy"
    if L[1].startswith("# env: "): env.update(v.split("=", 1) for v in L[1][7:].split() if "=" in v)
    d = tempfile.mkdtemp(prefix="state"); env["NESRECOMP_DIAGNOSTICS_DIR"] = d; shutil.copy(route, d + "/r")
    subprocess.run([*cmd, roms + "/Mega Man 6 (USA).nes", "--mm-rom-dir", roms, "--headless", "--input", "r",
                    *[x.replace("{save}", "save") for x in args], *[x for f in frames for x in ("--save-state", f"{f}:s{f}")]],
                   cwd=d, env=env, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    with open(f"{out}/{name}", "w") as o:
        for f in frames:
            p = f"{d}/s{f}"
            r = records(open(p, "rb").read()) if os.path.exists(p) else []
            o.write(" ".join([str(f)] + ([f"{k}:{hashlib.md5(v).hexdigest()[:8]}" for k, v in r] or ["none"])) + "\n")
    shutil.rmtree(d)


def main():
    a = sys.argv[1:]
    if a[:1] == ["run"] and "--" in a:
        o, cmd = a[1:a.index("--")], a[a.index("--") + 1:]; get = lambda k, d: o[o.index(k) + 1] if k in o else d
        k, n = map(int, get("--part", "0/1").split("/")); only = get("--only", "")
        rs = sorted(glob.glob(HERE + "/routes/x-*.route")); os.makedirs(o[0], exist_ok=True)
        if only: rs = [r for r in rs if os.path.basename(r)[2:-6] in only.split(",")]
        with ThreadPoolExecutor(int(get("-j", "3"))) as ex:
            list(ex.map(lambda r: one(r, cmd, get("--rom-dir", "."), o[0]), rs[k::n]))
        return 0
    if a[:1] != ["cmp"] or len(a) < 3: print(__doc__); return 2
    bad = 0
    for b in a[2:]:
        diff, first, same, states = collections.Counter(), {}, 0, 0
        names = sorted(set(os.listdir(a[1])) & set(os.listdir(b)))
        for r in names:
            wrong = set(); X, Y = open(f"{a[1]}/{r}").readlines(), open(f"{b}/{r}").readlines()
            if len(X) != len(Y): wrong.add("LENGTH")
            for x, y in zip(X, Y):
                f = x.split()[0]; x, y = (dict(p.rsplit(":", 1) for p in q.split()[1:] if ":" in p) for q in (x, y)); states += 1
                if not x or not y: wrong.add("NO STATE")
                for k in set(x) | set(y):
                    if x.get(k) != y.get(k): wrong.add(k); first.setdefault(k, f"{r} frame {f}")
            diff.update(wrong); same += all(k.startswith(LOCAL) for k in wrong)
        bad += same != len(names) or not names
        print(f"{a[1]} / {b}: {same} of {len(names)} routes the same, {states} states")
        for k, v in diff.most_common(): print(f"   {k}: {v} routes, first {first.get(k, '')}{'  (local, no fault)' if k.startswith(LOCAL) else ''}")
    return 1 if bad else 0


if __name__ == "__main__": sys.exit(main())
