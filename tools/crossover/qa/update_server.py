#!/usr/bin/env python3
"""A stand-in for GitHub, for trying "Update now" before a release is out (src/mm6_selfupdate.c).

    tools/crossover/qa/update_server.py VERSION DIR [PORT]

DIR holds the files as they will be uploaded, signed (tools/crossover/sign_release.sh). Start the older version with
MM6_UPDATE_TEST=http://127.0.0.1:PORT (8123). On an Android device or emulator: adb reverse tcp:8123 tcp:8123, and the variable goes to a debug build.
SLOW=KB limits the speed to so many KB a second. Every request is printed.
"""
import http.server, json, os, sys, time

version, folder = sys.argv[1], sys.argv[2]
port = int(sys.argv[3]) if len(sys.argv) > 3 else 8123
slow = int(os.environ.get("SLOW", "0"))


class Handler(http.server.BaseHTTPRequestHandler):
    def do_GET(self):
        name = os.path.basename(self.path)
        if self.path == "/latest":
            files = [{"name": f, "label": "", "size": os.path.getsize(os.path.join(folder, f))} for f in sorted(os.listdir(folder)) if os.path.isfile(os.path.join(folder, f))]
            data = json.dumps({"tag_name": "v" + version, "assets": files, "body": 'notes with "size": 5 and "SHA256SUMS.txt.sig"'}, indent=2).encode()
        elif self.path == f"/v{version}/{name}" and os.path.isfile(os.path.join(folder, name)):
            data = open(os.path.join(folder, name), "rb").read()
        else:
            self.send_error(404)
            return
        self.send_response(200)
        self.send_header("Content-Length", str(len(data)))
        self.end_headers()
        try:
            step = slow * 1024 // 10 or len(data) or 1
            for i in range(0, len(data), step):
                self.wfile.write(data[i:i + step])
                if slow:
                    time.sleep(0.1)
        except (BrokenPipeError, ConnectionResetError):
            print("  the other side hung up", flush=True)

    def log_message(self, form, *args):
        print(form % args, flush=True)


print(f"version {version} from {folder} on port {port}", flush=True)
http.server.ThreadingHTTPServer(("127.0.0.1", port), Handler).serve_forever()
