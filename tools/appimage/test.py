#!/usr/bin/env python3
"""Starts the AppImage as a player does, and presses "Update now" in it. Before every release, like tools/crossover/qa/selfupdate_test.py,
whose server and options it shares.

    xvfb-run -a tools/appimage/test.py OLD.AppImage NEW_DIR WORK [CASE...]

OLD: an earlier AppImage. NEW_DIR: the new version's files, signed (tools/crossover/sign_release.sh). WORK: a new folder, not in memory.
Needs no games, and opens no browser. JOBS=6 cases at once.
"""
import concurrent.futures, glob, hashlib, os, shutil, signal, subprocess, sys, time

sys.path.insert(0, os.path.join(os.path.dirname(os.path.realpath(__file__)), "../crossover/qa"))
import selfupdate_test as base
from selfupdate_test import ARCHIVE, CLICK, LINK, NEW, OLD, PRESS, REST, WORK, Server

PAGE = "https://github.com/visions85/MegaManNESRemix/releases/latest\n"
MINE = {"saves/one.sav": b"a save", "roms/my game.nes": b"NES", "mods/state.toml": b"# mine\n", "mods/packages/my own/mod.toml": b"a mod of the player's",
        "assets/shaders/Mine.glsl": b"a filter of the player's"}


def digest(path):
    return hashlib.sha256(open(path, "rb").read()).hexdigest()


class Case:
    def __init__(self, name):
        self.name, self.dir, self.wrong, self.n = name, f"{WORK}/{name}", [], 0
        self.apps, self.cwd, self.share = f"{self.dir}/my apps", f"{self.dir}/cwd", f"{self.dir}/share"
        self.data = f"{self.share}/mega-man-nes-remix"
        self.tmp = f"{self.dir}/tmp"
        for d in (self.apps, self.cwd, self.share, self.tmp, f"{self.dir}/bin"):
            os.makedirs(d)
        self.image = f"{self.apps}/Mega Man.AppImage"      # (players rename it)
        shutil.copy(OLD, self.image)
        os.chmod(self.image, 0o750)
        self.browser = f"{self.dir}/browser"
        open(f"{self.dir}/bin/xdg-open", "w").write(f'#!/bin/sh\necho "$1" >> "{self.browser}"\n')
        os.chmod(f"{self.dir}/bin/xdg-open", 0o755)

    def mine(self):
        for f, d in MINE.items():
            os.makedirs(os.path.dirname(f"{self.data}/{f}"), exist_ok=True)
            open(f"{self.data}/{f}", "wb").write(d)

    def check(self, ok, what):
        if not ok:
            self.wrong.append(what)

    def start(self, url, script, *args, **env):
        self.n += 1
        e = dict(os.environ, SDL_AUDIODRIVER="dummy", SDL_VIDEODRIVER="x11", LIBGL_ALWAYS_SOFTWARE="1", LP_NUM_THREADS="1", LNG_TEST_HIDDEN="1", LNG_SCRIPT=script,
                 MM6_UPDATE_TEST=url, XDG_DATA_HOME=self.share, TMPDIR=self.tmp, PATH=f"{self.dir}/bin:{os.environ['PATH']}", **env)
        for k in ("WAYLAND_DISPLAY", "APPIMAGE", "APPDIR"):
            e.pop(k, None)
        log = open(f"{self.dir}/log{self.n}", "wb")
        self.p = subprocess.Popen([self.image, *args], cwd=self.cwd, env=e, stdout=log, stderr=log, start_new_session=True)
        return self.p

    def wait(self, test, seconds=60):
        end = time.time() + seconds
        while time.time() < end:
            if test():
                return True
            time.sleep(0.1)
        return False

    def shot(self, name):
        p = f"{self.cwd}/{name}"
        return os.path.exists(p) and os.path.getsize(p) > 5000

    def take(self, name, to):
        time.sleep(0.5)
        shutil.move(f"{self.cwd}/{name}", f"{self.dir}/{to}")

    def run(self, url, script, *args, seconds=90, **env):
        """Until it has ended by itself (its script's quit)."""
        p = self.start(url, script, *args, **env)
        try:
            p.wait(seconds)
        except subprocess.TimeoutExpired:
            os.killpg(p.pid, signal.SIGKILL)
            self.check(False, "the program did not end")
        return p.returncode

    def end(self):
        try:
            os.killpg(self.p.pid, signal.SIGTERM)
        except ProcessLookupError:
            pass
        self.p.wait(20)

    def left(self):
        """What still runs, or is still there as a folder, when it should have ended."""
        out = [f for f in os.listdir(self.tmp) if f.startswith(".mount_")]
        for p in glob.glob("/proc/[0-9]*/cmdline"):
            try:
                line = open(p, "rb").read().decode(errors="replace").replace("\0", " ")
            except OSError:
                continue
            if f"{self.dir}/" in line:
                out.append(line[:200])
        return out

    def look(self, new):
        """The one or the other version, whole; everything of the player's; and nothing left anywhere."""
        want = ARCHIVE if new else OLD
        self.check(digest(self.image) == digest(want), "it is not the " + ("new" if new else "old") + " version")
        self.check(os.stat(self.image).st_mode & 0o777 == 0o750, "its permissions changed")
        self.check(os.listdir(self.apps) == [os.path.basename(self.image)], f"beside it: {os.listdir(self.apps)}")
        self.check(not [f for f in os.listdir(self.cwd) if not f.endswith(".png")], f"where it was started: {os.listdir(self.cwd)}")
        self.check(all(open(f"{self.data}/{f}", "rb").read() == d for f, d in MINE.items()), "a file of the player's changed")
        bad = subprocess.run(["sha256sum", "--quiet", "-c", "appimage-files.txt"], cwd=self.data, capture_output=True, text=True)
        self.check(bad.returncode == 0, f"the data files are not whole: {bad.stdout[:200]}")


def update(c, server, script="wait:3000;quit", **env):
    """Presses the button and waits for the second start, which runs the same script."""
    c.start(server.url, PRESS + script, "--mm-rom-dir", "/some where", **env)
    if not c.wait(lambda: c.shot("1.png"), 90):
        c.check(False, "no launcher")
        return False
    c.take("1.png", "1.png")
    again = c.wait(lambda: c.shot("1.png"), 90)
    if again:
        c.take("1.png", "new.png")
    return again


def refused(c, server, script=REST, **env):
    """The button is pressed and nothing comes of it."""
    c.run(server.url, PRESS + script, **env)
    c.check(c.shot("1.png") and "SHA256SUMS.txt.sig" in server.asked, f"the button was not pressed: {server.asked}")
    c.check(digest(c.image) == digest(OLD), "something changed")
    c.run("", REST)      # and it starts again, which clears up
    c.check(c.shot("end.png"), "it does not start again")
    c.mine()
    c.look(False)


def case_first(c):
    """The first start makes the player's folder; later ones leave what is in it, and nothing is written anywhere else."""
    c.check(c.run("", REST) == 0 and c.shot("end.png"), "it does not start")
    c.check(sorted(os.listdir(c.share)) == ["mega-man-nes-remix"] and os.path.exists(f"{c.data}/config.ini"), f"its folder: {os.listdir(c.data)}")
    c.mine()
    os.makedirs(f"{c.apps}/roms")
    c.run("", REST)
    os.rmdir(f"{c.apps}/roms")
    c.look(False)


def case_together(c):
    """Several first starts at the same moment, as from an impatient double-click: every one of them comes up."""
    all_ = [c.start("", "wait:30;quit") for _ in range(5)]
    codes = [p.wait(90) for p in all_]
    c.check(codes == [0] * 5, f"they ended with {codes}: " + open(f"{c.dir}/log2", errors="replace").read()[:200])
    c.mine()
    c.look(False)


def case_beside(c):
    """Folders with games beside the file, unless the player's own folder has some."""
    os.makedirs(f"{c.apps}/mm9")
    os.makedirs(f"{c.apps}/roms")
    os.makedirs(f"{c.data}/roms")
    open(f"{c.data}/roms/x.nes", "w").write("x")
    c.start("", "wait:3000;quit", "--mm7-dir", "/seven")
    line = []

    def there():
        line[:] = open(f"/proc/{c.p.pid}/cmdline").read().split("\0")[1:-1]
        return "--mm9-dir" in line
    c.check(c.wait(there, 20) and line == ["--mm9-dir", f"{c.apps}/mm9", "--mm7-dir", "/seven"], f"started with {line}")
    c.end()


def case_ok(c):
    """The new version runs from the same file, with the same options, in the same place."""
    c.run("", REST)
    c.mine()
    s = Server()
    c.check(update(c, s), "the new version did not start")
    exe, line = os.readlink(f"/proc/{c.p.pid}/exe"), open(f"/proc/{c.p.pid}/cmdline").read().split("\0")
    c.check(exe.endswith("/usr/bin/MegaManNESRemix") and line[1:3] == ["--mm-rom-dir", "/some where"], f"started as {exe} {line[:4]}")
    c.check(os.readlink(f"/proc/{c.p.pid}/cwd") == c.cwd, "started in another folder")
    c.end()
    c.look(True)
    c.check(s.asked.count(os.path.basename(ARCHIVE)) == 1 and s.asked.count("latest") == 2, f"asked: {s.asked}")


def case_forged(c):
    refused(c, Server(lambda n, d: d.replace(b"0", b"1", 1) if n == "SHA256SUMS.txt" else d))


def case_unsigned(c):
    refused(c, Server(lambda n, d: bytes(64) if n.endswith(".sig") else d))


def case_damaged(c):
    refused(c, Server(lambda n, d: d[:-9] + b"X" + d[-8:] if n.startswith("Mega") else d))


def case_cutline(c):
    refused(c, Server(hangup=True, slow=40 << 20))


def case_closed(c):
    """The window is closed during the download."""
    refused(c, Server(slow=1 << 20), "wait:60;shot:end.png;quit")


def shim():
    return dict(LD_PRELOAD=f"{WORK}/shim.so")


def case_dead(c):
    """The new version does not start on this computer."""
    refused(c, Server(), SHIM_DEAD="1", **shim())


def case_fail(c):
    """The file cannot be replaced."""
    refused(c, Server(), SHIM_FAIL="1", **shim())


def case_kill(c):
    """No power, just before the new file takes the old one's place."""
    c.check(c.run(Server().url, PRESS + "wait:3000;quit", SHIM_KILL="1", **shim()) in (-9, 137), "not killed")
    c.run("", REST)
    c.mine()
    c.look(False)


def case_readonly(c):
    """A folder the player may not write in: a link to the page, no button."""
    os.chmod(c.apps, 0o555)
    try:
        s = Server()
        c.run(s.url, f"wait:70;click:{CLICK};click:{LINK};wait:50;quit")
        c.check(s.asked == ["latest"], f"asked: {s.asked}")
        c.check(os.path.exists(c.browser) and set(open(c.browser)) == {PAGE}, "no link to the page")
    finally:
        os.chmod(c.apps, 0o755)


def case_unpacked(c):
    """Unpacked, and started out of another program's AppImage: that one must not be updated."""
    subprocess.run([c.image, "--appimage-extract"], cwd=c.dir, stdout=subprocess.DEVNULL, check=True)
    other = f"{c.dir}/Other.AppImage"
    open(other, "w").write("another program")
    old, c.image = c.image, f"{c.dir}/run.sh"
    open(c.image, "w").write(f'#!/bin/sh\nexport APPIMAGE="{other}" APPDIR="{c.dir}/other"\nexec "{c.dir}/squashfs-root/AppRun" "$@"\n')
    os.chmod(c.image, 0o755)
    s = Server()
    c.run(s.url, f"wait:70;click:{CLICK};click:{LINK};wait:50;quit")
    c.check(s.asked == ["latest"] and os.path.exists(c.browser), f"asked: {s.asked}")
    c.check(open(other).read() == "another program" and digest(old) == digest(OLD), "another file was changed")


def case_nofuse(c):
    """A system without FUSE: --appimage-extract-and-run."""
    c.check(c.run("", REST, APPIMAGE_EXTRACT_AND_RUN="1") == 0 and c.shot("end.png"), "it does not start")


def main():
    os.makedirs(WORK)
    subprocess.run(["cc", "-shared", "-fPIC", "-o", f"{WORK}/shim.so", f"{base.HERE}/selfupdate_shim.c", "-ldl"], check=True)
    cases = {k[5:]: v for k, v in globals().items() if k.startswith("case_")}

    def run(name):
        c = Case(name)
        try:
            cases[name](c)
        except Exception as e:
            c.check(False, f"{type(e).__name__}: {e}")
        c.check(c.wait(lambda: not c.left(), 10), f"still there: {c.left()}")
        print(f"{name:10} {'all right' if not c.wrong else 'WRONG: ' + '; '.join(c.wrong)}", flush=True)
        return not c.wrong

    print(f"{os.path.basename(OLD)} -> {base.VERSION}", flush=True)
    with concurrent.futures.ThreadPoolExecutor(int(os.environ.get("JOBS", "6"))) as pool:
        good = list(pool.map(run, sys.argv[4:] or list(cases)))
    print(f"{sum(good)} of {len(good)} all right")
    sys.exit(not all(good))


main()
