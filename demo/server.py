"""Local demo. Build in a temporary directory and serve this page only."""

import ctypes as c
import json
import subprocess
from http.server import BaseHTTPRequestHandler, HTTPServer
from pathlib import Path
from tempfile import TemporaryDirectory

HERE = Path(__file__).resolve().parent
SRC = HERE.parent / "src"

PORT = 8211


def build(folder):
    global lib
    target = folder / "native.so"
    subprocess.run(
        [
            "cc",
            "-std=c11",
            "-O2",
            "-shared",
            "-fPIC",
            *["s21_matrix.c"],
            "-lm",
            "-o",
            target,
        ],
        cwd=SRC,
        check=True,
    )
    lib = c.CDLL(str(target))


class Matrix(c.Structure):
    _fields_ = [
        ("matrix", c.POINTER(c.POINTER(c.c_double))),
        ("rows", c.c_int),
        ("columns", c.c_int),
    ]


def run(data):
    n = int(data["n"])
    op = data["op"]
    if not 2 <= n <= 4 or op not in (
        "inverse_matrix",
        "transpose",
        "mult_matrix",
        "determinant",
    ):
        raise ValueError
    source = Matrix()
    result = Matrix()
    if lib.s21_create_matrix(n, n, c.byref(source)):
        raise ValueError
    try:
        if not isinstance(data["values"], list) or len(data["values"]) != n * n:
            raise ValueError
        for i, x in enumerate(data["values"]):
            value = float(x)
            if not abs(value) <= 1e6:
                raise ValueError
            source.matrix[i // n][i % n] = value
        det = c.c_double()
        if lib.s21_determinant(c.byref(source), c.byref(det)):
            raise ValueError
        if op == "determinant":
            return {"det": det.value}
        args = [c.byref(source)] * (2 if op == "mult_matrix" else 1)
        if getattr(lib, "s21_" + op)(*args, c.byref(result)):
            return {"error": "Singular matrix. Change a value to compute an inverse."}
        return {
            "det": det.value,
            "values": [result.matrix[i][j] for i in range(n) for j in range(n)],
        }
    finally:
        lib.s21_remove_matrix(c.byref(result))
        lib.s21_remove_matrix(c.byref(source))


class Page(BaseHTTPRequestHandler):
    def reply(self, data, mime, status=200):
        self.send_response(status)
        self.send_header("Content-Type", mime + "; charset=utf-8")
        self.send_header("Content-Length", str(len(data)))
        self.send_header("Cache-Control", "no-store")
        self.send_header("X-Content-Type-Options", "nosniff")
        self.send_header(
            "Content-Security-Policy",
            "default-src 'self'; frame-ancestors 'none'; base-uri 'none'",
        )
        self.end_headers()
        self.wfile.write(data)

    def do_GET(self):
        routes = {
            "/": ("index.html", "text/html"),
            "/app.js": ("app.js", "text/javascript"),
            "/style.css": ("style.css", "text/css"),
        }
        if self.path not in routes:
            return self.send_error(404)
        filename, mime = routes[self.path]
        self.reply((HERE / filename).read_bytes(), mime)

    def do_POST(self):
        host = self.headers.get("Host")
        if (
            self.path != "/run"
            or host not in (f"127.0.0.1:{PORT}", f"localhost:{PORT}")
            or self.headers.get("Origin", "http://" + host) != "http://" + host
            or self.headers.get_content_type() != "application/json"
        ):
            return self.send_error(403)
        try:
            size = int(self.headers.get("Content-Length", 0))
            if not 0 < size <= 65536:
                raise ValueError
            request = json.loads(self.rfile.read(size))
            if not isinstance(request, dict) or any(
                not isinstance(request.get(key), str) for key in ("op",)
            ):
                raise ValueError
            data = json.dumps(run(request), allow_nan=False)
            self.reply(data.encode(), "application/json")
        except (
            KeyError,
            ValueError,
            OverflowError,
            TypeError,
            RecursionError,
            subprocess.TimeoutExpired,
        ):
            self.reply(
                b'{"error":"Check the input and try again."}', "application/json", 400
            )


if __name__ == "__main__":
    with TemporaryDirectory() as folder:
        build(Path(folder))
        with HTTPServer(("127.0.0.1", PORT), Page) as server:
            print(f"Open http://127.0.0.1:{PORT}/", flush=True)
            server.serve_forever()
