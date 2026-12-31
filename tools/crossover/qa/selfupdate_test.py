#!/usr/bin/env python3
"""Presses "Update now" in a packed release and looks at what became of its folder (src/mm6_selfupdate.c). Before every release: a broken
updater cannot repair itself.

    xvfb-run -a tools/crossover/qa/selfupdate_test.py OLD NEW_DIR WORK [CASE...]

OLD: the version players have, MegaManNESRemix-...-linux-x64.tar.gz, or ...-windows-x64.zip, which runs in Wine (WINEPREFIX, its system32 with a
curl.exe: Wine has none). NEW_DIR: the new version's files, signed (tools/crossover/sign_release.sh). WORK: an empty folder, not in memory.
Needs no games, and opens no browser. JOBS=6 cases at once. CLICK=X,Y: where the button is, if the launcher's window changed (WORK/ok/1.png).
"""
import concurrent.futures, glob, hashlib, http.server, json, os, re, shutil, signal, subprocess, sys, tarfile, threading, time, zipfile

OLD, NEW, WORK = (os.path.realpath(p) for p in sys.argv[1:4])
HERE = os.path.dirname(os.path.realpath(__file__))
WINE = OLD.endswith(".zip")
EXE = "MegaManNESRemix.exe" if WINE else "MegaManNESRemix"
KIND = "windows-x64.zip" if WINE else "linux-x64.AppImage" if OLD.endswith(".AppImage") else "linux-x64.tar.gz"      # (tools/appimage/test.py)
ARCHIVE = glob.glob(f"{NEW}/MegaManNESRemix-*-{KIND}")[0]
VERSION = re.search(r"Remix-([0-9.]+)-", os.path.basename(ARCHIVE)).group(1)
CLICK = os.environ.get("CLICK", "700,169")
LINK = os.environ.get("LINK", "830,169")      # "Download page", where there is no "Update now"
LIST = "program-files.txt"
MINE = {"saves/one.sav": b"a save", "config.ini": b"[Game]\nUpdateCheck = on\n", "roms/my game.nes": b"NES", "mods/state.toml": b"# mine\n",
        "mods/packages/my own/mod.toml": b"a mod of the player's", "mm9/x/y.bin": b"9"}


def unpack(archive, to):
    os.makedirs(to)
    if archive.endswith(".zip"):
        zipfile.ZipFile(archive).extractall(to)
    else:
        tarfile.open(archive).extractall(to, filter="tar")
    return os.path.join(to, os.listdir(to)[0])


def tree(folder):
    out = {}
    for top, dirs, files in os.walk(folder):
        for f in files:
            p = os.path.join(top, f)
            out[os.path.relpath(p, folder)] = (hashlib.sha256(open(p, "rb").read()).hexdigest(), WINE or bool(os.stat(p).st_mode & 0o100))
    return out


def own(files, listed):
    return {k: v for k, v in files.items() if k in listed or k == LIST}


def names(folder):
    return {line[66:].rstrip("\r\n") for line in open(f"{folder}/{LIST}")}


class Server:
    """GitHub's place. change(name, data) alters what is sent."""

    def __init__(self, change=lambda n, d: d, slow=0, hangup=False):
        outer = self
        self.asked = []

        class H(http.server.BaseHTTPRequestHandler):
            def do_GET(self):
                name = os.path.basename(self.path)
                outer.asked.append(name)
                if name == "latest":
                    data = json.dumps({"tag_name": "v" + VERSION, "assets": [{"name": f, "size": os.path.getsize(f"{NEW}/{f}")} for f in os.listdir(NEW)], "body": ""}).encode()
                else:
                    data = change(name, open(f"{NEW}/{name}", "rb").read())
                self.send_response(200)
                self.send_header("Content-Length", str(len(data)))
                self.end_headers()
                big = name.startswith("Mega")
                step = slow // 20 if slow and big else len(data)
                try:
                    for i in range(0, len(data), step):
                        self.wfile.write(data[i:i + step])
                        if slow and big:
                            time.sleep(0.05)
                        if hangup and big and i > len(data) // 3:
                            self.close_connection = True
                            self.connection.shutdown(2)
                            return
                except OSError:
                    pass

            def log_message(self, *a):
                pass

        self.http = http.server.ThreadingHTTPServer(("127.0.0.1", 0), H)
        threading.Thread(target=self.http.serve_forever, daemon=True).start()
        self.url = f"http://127.0.0.1:{self.http.server_address[1]}"


class Case:
    def __init__(self, name):
        self.name, self.dir = name, f"{WORK}/{name}"
        self.home = unpack(OLD, f"{self.dir}/the game")
        for f, d in MINE.items():
            os.makedirs(os.path.dirname(f"{self.home}/{f}"), exist_ok=True)
            open(f"{self.home}/{f}", "wb").write(d)
        self.old, self.wrong = tree(self.home), []
        self.listed = names(self.home)
        self.n = 0
        self.browser = f"{self.dir}/browser"          # what a browser was asked for
        os.makedirs(f"{self.dir}/bin")
        open(f"{self.dir}/bin/xdg-open", "w").write(f'#!/bin/sh\necho "$1" >> "{self.browser}"\n')
        os.chmod(f"{self.dir}/bin/xdg-open", 0o755)

    def check(self, ok, what):
        if not ok:
            self.wrong.append(what)

    def start(self, url, script, **env):
        """The packed starter with a script for the launcher; ends when the script does."""
        self.n += 1
        e = dict(os.environ, SDL_AUDIODRIVER="dummy", LIBGL_ALWAYS_SOFTWARE="1", LP_NUM_THREADS="1", LNG_TEST_HIDDEN="1", LNG_SCRIPT=script, MM6_UPDATE_TEST=url,
                 PATH=f"{self.dir}/bin:{os.environ['PATH']}", **env)
        e.pop("WAYLAND_DISPLAY", None)
        if WINE:
            e.update(WINEDEBUG="-all")
        else:
            e.update(SDL_VIDEODRIVER="x11")
        log = open(f"{self.dir}/log{self.n}", "wb")
        return subprocess.Popen(["wine", "cmd", "/c", "Play.bat"] if WINE else ["./play.sh"], cwd=self.home, env=e, stdout=log, stderr=log, start_new_session=True)

    def wait(self, test, seconds=60):
        end = time.time() + seconds
        while time.time() < end:
            if test():
                return True
            time.sleep(0.1)
        return False

    def shot(self, name):
        p = f"{self.home}/{name}"
        return os.path.exists(p) and os.path.getsize(p) > 5000

    def finish(self, p, seconds=60):
        """Until the program has ended by itself (its script's quit)."""
        if WINE:      # Play.bat is over long before; the script leaves end.png
            self.check(self.wait(lambda: self.shot("end.png"), seconds), "the launcher did not come to its end")
            time.sleep(1)
        else:
            try:
                p.wait(seconds)
            except subprocess.TimeoutExpired:
                os.killpg(p.pid, signal.SIGKILL)
                self.check(False, "the program did not end")

    def linked(self):
        return os.path.exists(self.browser) and set(open(self.browser)) == {"https://github.com/visions85/MegaManNESRemix/releases/latest\n"}

    def look(self, new):
        """The folder holds the one or the other version whole, and everything of the player's."""
        now = tree(self.home)
        for f in ("1.png", "2.png", "end.png"):
            now.pop(f, None)
        want = tree(self.fresh) if new else own(self.old, self.listed)
        listed = names(self.fresh) if new else self.listed
        self.check(own(now, listed) == own(want, listed), ("the new" if new else "the old") + " version is not whole: " + str([k for k in own(want, listed) if now.get(k) != want[k]][:4]))
        self.check(not any(k.startswith("update/") for k in now), "something is left in update/")
        self.check(all(open(f"{self.home}/{f}", "rb").read() == d for f, d in MINE.items() if f != "config.ini"), "a file of the player's changed")
        gone = [k for k in self.listed - names(self.fresh) if k in now] if new else []
        self.check(not gone, f"still there: {gone}")
        return now

    fresh = None


PRESS = f"wait:70;shot:1.png;click:{CLICK};"
REST = "wait:100;shot:end.png;quit"


def update(c, server, script="wait:3000;quit", **env):
    """Presses the button and waits for the second start. True: there was one."""
    p = c.start(server.url, PRESS + script, **env)
    if not c.wait(lambda: c.shot("1.png"), 90):
        c.check(False, "no launcher")
        return False
    time.sleep(0.5)
    shutil.copy(f"{c.home}/1.png", f"{c.dir}/1.png")
    os.remove(f"{c.home}/1.png")
    again = c.wait(lambda: c.shot("1.png"), 120)       # the new version runs the same script
    time.sleep(0.5)
    if again:
        shutil.copy(f"{c.home}/1.png", f"{c.dir}/new.png")
    c.pid = p.pid
    return again


def end(c):
    if WINE:      # what runs in this case's folder
        for p in glob.glob("/proc/[0-9]*"):
            try:
                if os.readlink(f"{p}/cwd").startswith(c.dir + "/"):
                    os.kill(int(p[6:]), signal.SIGKILL)
            except OSError:
                pass
    else:
        try:
            os.killpg(c.pid, signal.SIGTERM)
        except ProcessLookupError:
            pass
    time.sleep(1)


def case_ok(c):
    """A player with a changed starter updates; the new version runs with the same options, in the same place."""
    starter = "Play.bat" if WINE else "play.sh"
    open(f"{c.home}/{starter}", "a").write("\nrem mine\n" if WINE else "\n# mine\n")
    mine = open(f"{c.home}/{starter}", "rb").read()
    s = Server()
    c.check(update(c, s), "the new version did not start")
    if not WINE:
        line = open(f"/proc/{c.pid}/cmdline").read().split("\0")
        c.check(line[1:3] == ["--mm-rom-dir", f"{c.home}/roms"] and os.readlink(f"/proc/{c.pid}/exe") == f"{c.home}/{EXE}", f"started as {line[:3]}")
        c.check(os.readlink(f"/proc/{c.pid}/cwd") == c.home, "started in another folder")
    end(c)
    now = c.look(True)
    c.check(open(f"{c.home}/{starter}.old", "rb").read() == mine, "the changed starter is not kept")
    c.check(s.asked.count(os.path.basename(ARCHIVE)) == 1 and s.asked.count("latest") == 2, f"asked: {s.asked}")


def refused(c, server, script=REST, **env):
    """The button is pressed and nothing comes of it."""
    p = c.start(server.url, PRESS + script, **env)
    c.finish(p, 90)
    for f in ("1.png", "2.png", "end.png"):
        if c.shot(f):
            shutil.copy(f"{c.home}/{f}", f"{c.dir}/{f}")
    now = tree(c.home)
    c.check(all(now.get(k) == v for k, v in c.old.items() if k != "config.ini"), "something changed")
    c.check(not os.path.exists(f"{c.home}/update/journal"), "a journal is left")


def case_forged(c):
    """The list was changed after it was signed."""
    refused(c, Server(lambda n, d: d.replace(b"0", b"1", 1) if n == "SHA256SUMS.txt" else d))


def case_unsigned(c):
    refused(c, Server(lambda n, d: bytes(64) if n.endswith(".sig") else d))


def case_damaged(c):
    """Another file under the right name."""
    refused(c, Server(lambda n, d: d[:-9] + b"X" + d[-8:] if n.startswith("Mega") else d))


def case_cutline(c):
    """The network goes away in the middle."""
    refused(c, Server(hangup=True, slow=40 << 20))


def case_stop(c):
    s = Server(slow=1 << 19)
    x = os.environ.get("STOP", "1040,169")
    refused(c, s, f"wait:50;shot:2.png;click:{x};wait:60;shot:end.png;quit")
    c.check(os.path.basename(ARCHIVE) in s.asked, "no download")


def case_closed(c):
    """The window is closed during the download."""
    refused(c, Server(slow=1 << 20), "wait:60;shot:end.png;quit")


def case_ownbuild(c):
    """Without the list of its files: a build of somebody's own. The link to the page, no button."""
    os.remove(f"{c.home}/{LIST}")
    del c.old[LIST]
    s = Server()
    refused(c, s, f"click:{LINK};" + REST)
    c.check(s.asked == ["latest"], f"asked: {s.asked}")
    c.check(c.linked(), "no link to the page")


def case_readonly(c):
    """A folder the player may not write in: the link too."""
    os.chmod(c.home, 0o555)
    s = Server()
    try:
        p = c.start(s.url, f"wait:70;click:{CLICK};click:{LINK};wait:50;quit")
        c.finish(p)
        c.check(c.linked(), "no link to the page")
        os.chmod(c.home, 0o755)
        p = c.start(s.url, PRESS + REST)      # and with it writable the button is there: the case tests what it should
        c.wait(lambda: len(s.asked) > 2, 60)
        c.check(len(s.asked) > 2 and s.asked[:2] == ["latest", "latest"], f"asked: {s.asked}")
    finally:
        os.chmod(c.home, 0o755)
    c.wait(lambda: c.shot("end.png"), 30)
    time.sleep(1)


def case_dead(c):
    """The new version does not start here (a library is missing)."""
    refused(c, Server(), LD_PRELOAD=f"{WORK}/shim.so", SHIM_DEAD="1")


def recovered(c, server):
    """Started again after a cut: the launcher opens, and the folder is one version, whole."""
    for f in ("1.png", "end.png"):
        if os.path.exists(f"{c.home}/{f}"):
            os.remove(f"{c.home}/{f}")
    p = c.start(server.url, REST)
    c.finish(p, 90)
    c.check(c.shot("end.png"), "it does not start again")
    if c.shot("end.png"):
        shutil.copy(f"{c.home}/end.png", f"{c.dir}/end.png")
    new = open(f"{c.home}/{LIST}").read() == open(f"{c.fresh}/{LIST}").read()
    c.look(new)
    c.result = "new" if new else "old"


def kill_at(c, n):
    s = Server()
    p = c.start(s.url, PRESS + "wait:3000;quit", LD_PRELOAD=f"{WORK}/shim.so", SHIM_KILL=str(n))
    p.wait(90)
    c.check(p.returncode in (-9, 137), f"not killed: {p.returncode}")
    recovered(c, s)


def fail_at(c, n):
    """A move that does not work: all of it is taken back. A second name that does not work: a copy does it, and the update goes on."""
    done = ["move"] + [w for op, _ in steps(c.home, c.fresh)[0] for w in (["name", "move"] if op == "R" else ["move"])] + ["move"]
    s, shim = Server(), dict(LD_PRELOAD=f"{WORK}/shim.so", SHIM_FAIL=str(n))
    if done[n - 1] == "name":
        c.check(update(c, s, **shim), "the new version did not start")
        end(c)
    else:
        refused(c, s, **shim)
    recovered(c, s)
    c.check(c.result == ("new" if done[n - 1] == "name" else "old"), f"a {done[n - 1]} failed")


def steps(old, new):
    """What an update does, in its order, as Windows does it: two moves for a file that is replaced."""
    a, b = tree(old), tree(new)
    la, lb = names(old), names(new)
    plan = [("R" if n in a else "N", n) for n in [line[66:].rstrip("\r\n") for line in open(f"{new}/{LIST}")] if n != EXE and a.get(n) != b[n]]
    plan += [("D", n) for n in [line[66:].rstrip("\r\n") for line in open(f"{old}/{LIST}")] if n not in lb and n in a] + [("R", LIST), ("R", EXE)]
    moves = []
    for op, n in plan:
        if op in "RD":
            moves.append((n, f"update/old/{n}"))
        if op in "RN":
            moves.append((f"update/new/{n}", n))
    return plan, moves


def cut_after(c, n):
    """The folder as a cut after N moves leaves it (Wine cannot be cut off so exactly)."""
    plan, moves = steps(c.home, c.fresh)
    shutil.copytree(c.fresh, f"{c.home}/update/new")
    os.makedirs(f"{c.home}/update/old")
    open(f"{c.home}/update/journal", "w", newline="\n").write(f"version {VERSION}\n" + "".join(f"{op} {f}\n" for op, f in plan))
    for a, b in moves[:n]:
        os.makedirs(os.path.dirname(f"{c.home}/{b}"), exist_ok=True)
        os.rename(f"{c.home}/{a}", f"{c.home}/{b}")
    recovered(c, Server())
    c.check(c.result == ("new" if n == len(moves) else "old"), f"after {n} of {len(moves)}: {c.result}")


def main():
    os.makedirs(WORK, exist_ok=True)
    fresh = unpack(ARCHIVE, f"{WORK}/fresh")
    Case.fresh = fresh
    before = unpack(OLD, f"{WORK}/before")
    plan, moves = steps(before, fresh)
    print(f"{os.path.basename(OLD)} -> {VERSION}: {len(plan)} files change: {' '.join(op for op, _ in plan)}", flush=True)
    cases = {k[5:]: v for k, v in globals().items() if k.startswith("case_")}
    if WINE:
        del cases["readonly"], cases["dead"]
        cases.update({f"cut{n}": (lambda c, n=n: cut_after(c, n)) for n in range(len(moves) + 1)})
    else:
        subprocess.run(["cc", "-shared", "-fPIC", "-o", f"{WORK}/shim.so", f"{HERE}/selfupdate_shim.c", "-ldl"], check=True)
        cuts = sum({"R": 2}.get(op, 1) for op, _ in plan) + 2      # the journal's two moves too
        cases.update({f"kill{n}": (lambda c, n=n: kill_at(c, n)) for n in range(1, cuts + 1)})
        cases.update({f"fail{n}": (lambda c, n=n: fail_at(c, n)) for n in range(1, cuts + 1)})
        cases.update({f"cut{n}": (lambda c, n=n: cut_after(c, n)) for n in range(1, len(moves) + 1) if n != len(moves) - 1})      # (never without a program here: do_step)
    wanted = sys.argv[4:] or list(cases)

    def run(name):
        c = Case(name)
        try:
            cases[name](c)
        except Exception as e:
            c.check(False, f"{type(e).__name__}: {e}")
        if not c.wrong and name not in ("ok", "stop"):
            shutil.rmtree(f"{c.dir}/the game", ignore_errors=True)
        print(f"{name:10} {'all right' if not c.wrong else 'WRONG: ' + '; '.join(c.wrong)}{' -> ' + c.result if hasattr(c, 'result') else ''}", flush=True)
        return not c.wrong

    with concurrent.futures.ThreadPoolExecutor(int(os.environ.get("JOBS", "6"))) as pool:
        good = list(pool.map(run, wanted))
    print(f"{sum(good)} of {len(good)} all right")
    sys.exit(not all(good))


if __name__ == "__main__":
    main()
