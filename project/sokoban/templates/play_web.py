# 仓库小帮手 —— 老师的网页版前端（第 @STAGE@ 关）。学生不用改，也不用看懂。
# 先让 test_stage@STAGE@.cpp 全部通过，再编译 api.cpp，最后运行这个文件（要装 Python）：它会打开浏览器，在网页上玩你写的游戏。
# 每做完一关，网页上就多一样东西：
#   第 1 关：画出你的 new_game 读出来的地图          第 2 关：每一格由你的 cell 画；看 board_lines
#   第 3 关：方向键走、推箱子（move）               第 4 关：还差几个、过关（boxes_left、is_won）
#   第 5 关：撤销、重来（undo、restart）            第 6 关：关卡从 levels.txt 读（load_level、count_levels）
#   第 7 关：关卡名字和最好成绩（Level）            第 8 关：成绩存进 best.txt（load_pack、save_best、load_best）
# 后面几关的东西在网页上是灰的，写着“第 N 关解锁”。它和 play.cpp 用的是同一组函数，你写的 sokoban.h 一行都不用改。
# 网页每要问一次你的函数，这个文件就发一行命令给 api（api.cpp 编译出来的程序），api 调用你的函数再回一行结果。
# 网页在 web 文件夹里，图片在 web/assets：wall、floor、target、box、box_on、player。换成自己画的也行，文件名不变就好。
#
# 网页和这个文件怎么说话（和 Python 版一样）：
#   POST /api/levels   发 {}              回一共几关、每关的名字
#   POST /api/start    发 {"level": 1}    开第几关
#   POST /api/move     发 {"dir": "U"}    走一步（第 3 关起）
#   POST /api/undo、/api/restart  发 {}   撤销、重来（第 5 关起）
#   POST /api/lines    发 {}              看 board_lines 交回什么（第 2 关起）
#   回的都是 JSON，calls 是这一步调用了你的哪些函数、交回了什么：
#     {"ok": true, "level": 1, "total": 6, "title": "小试身手", "cells": ["########", …], "steps": 0, "moves": "",
#      "left": 1, "won": false, "calls": [...]}
#     {"ok": false, "error": "先让 test_stage3.cpp 全部通过。", "detail": "..."}   你的函数出错了，或者交回的东西不对
# 只在这台电脑上打开（127.0.0.1），别的电脑连不进来。按 Ctrl+C 结束。

import json
import os
import queue
import subprocess
import sys
import threading
import webbrowser
from http.server import BaseHTTPRequestHandler, HTTPServer

for stream in (sys.stdout, sys.stderr):  # 有的电脑的控制台显示不了中文，换成 UTF-8；学生不用管
    try:
        "中文".encode(stream.encoding or "ascii")
    except (LookupError, UnicodeEncodeError):
        stream.reconfigure(encoding="utf-8")

STAGE = @STAGE@
HERE = os.path.dirname(os.path.abspath(__file__))
WEB = os.path.join(HERE, "web")
BEST_FILE = os.path.join(HERE, "best.txt")
HINT = "先让 test_stage@STAGE@.cpp 全部通过。"
TYPES = {".html": "text/html; charset=utf-8", ".png": "image/png", ".svg": "image/svg+xml", ".css": "text/css", ".js": "text/javascript"}
API = os.path.join(HERE, "api.exe" if os.name == "nt" else "api")
BUILD = "先编译 api.cpp：Dev-C++ 打开 api.cpp 按 F9；或者在这个文件夹里输入 g++ api.cpp -o api"
FIRST = ["########", "#@  $ .#", "########"]  # 第 1 关的地图，自检用
WAIT = 3  # 秒：你的函数这么久还没回答，就当它停不下来了


class Api:
    # 编译好的 api 程序：发一行命令，读一行回答。它崩了（比如下标超出地图）或停不下来，就换一个新的
    def __init__(self):
        self.process = None
        self.lines = None
        self.lock = threading.Lock()

    def start(self):
        self.process = subprocess.Popen([API], cwd=HERE, stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL)
        self.lines = queue.Queue()
        threading.Thread(target=self.read, args=(self.process, self.lines), daemon=True).start()

    def read(self, process, lines):
        for line in iter(process.stdout.readline, b""):
            lines.put(line.decode("utf-8", "replace"))
        lines.put("")

    def ask(self, command):
        with self.lock:
            if self.process is None or self.process.poll() is not None:
                self.start()
            try:
                self.process.stdin.write((command + "\n").encode("utf-8"))
                self.process.stdin.flush()
                line = self.lines.get(timeout=WAIT)
            except (OSError, queue.Empty):
                line = ""
            if not line.strip():
                self.stop()
                self.process = None
                return None
            try:
                return json.loads(line)
            except ValueError:
                return {"trouble": "api 回的不是一行 JSON：" + line.strip()[:200], "calls": []}

    def stop(self):
        if self.process is not None and self.process.poll() is None:
            self.process.kill()


api = Api()


def ask(command):
    # 让 api 做一件事，把它的回答换成网页要的样子
    got = api.ask(command)
    if got is None:
        return {"ok": False, "error": HINT, "detail": "api 没有回答：你的函数可能让程序停了（比如下标超出地图），或者停不下来。点“上一关”“下一关”重新开一关。", "calls": []}
    if "trouble" in got:
        return {"ok": False, "error": HINT, "detail": got["trouble"], "calls": got.get("calls", [])}
    if got.get("nogame"):
        return {"ok": False, "message": "先开一关：点“上一关”或“下一关”。", "calls": got.get("calls", [])}
    if got.get("locked"):
        return {"ok": False, "error": HINT, "detail": "api 不认识这个命令：api.cpp 是不是别的关的？", "calls": got.get("calls", [])}
    got["ok"] = True
    return got


def answer(path, asked):
    if path == "/api/levels":
        got = ask("levels")
        if got.get("ok") and got["total"] == 0:
            got = {"ok": False, "error": HINT, "detail": "读不出关卡：一共 0 关", "calls": got["calls"]}
        return got
    if path == "/api/start":
        try:
            k = int(asked.get("level", 1))
        except (TypeError, ValueError):
            k = 1
        return ask("start " + str(k))
    if path == "/api/move":
        if STAGE < 3:
            return {"ok": False, "message": "走路要等第 3 关解锁。", "calls": []}
        d = str(asked.get("dir", ""))
        return ask("move " + (d if d in ("U", "D", "L", "R") else "?"))
    if path in ("/api/undo", "/api/restart"):
        if STAGE < 5:
            return {"ok": False, "message": "撤销、重来要等第 5 关解锁。", "calls": []}
        return ask(path[5:])
    if path == "/api/lines":
        if STAGE < 2:
            return {"ok": False, "message": "board_lines 要等第 2 关解锁。", "calls": []}
        return ask("lines")
    return {"ok": False, "message": "没有这个接口：" + path, "calls": []}


class Handler(BaseHTTPRequestHandler):
    # http.server 要求这样写一个类；里面只有两件事：送网页文件、回答网页的问题
    def do_GET(self):
        path = self.path.split("?")[0]  # 网址后面的 ?… 不管
        name = "index.html" if path in ("/", "/index.html") else path.lstrip("/")
        file = os.path.normpath(os.path.join(WEB, name))
        if not file.startswith(WEB) or not os.path.isfile(file):
            self.send_error(404)
            return
        with open(file, "rb") as f:
            self.send(f.read(), TYPES.get(os.path.splitext(file)[1], "application/octet-stream"))

    def do_POST(self):
        size = int(self.headers.get("Content-Length", 0))
        try:
            asked = json.loads(self.rfile.read(size) or b"{}")
        except ValueError:
            asked = {}
        self.send(json.dumps(answer(self.path, asked), ensure_ascii=False).encode("utf-8"), "application/json; charset=utf-8")

    def send(self, data, kind):
        self.send_response(200)
        self.send_header("Content-Type", kind)
        self.send_header("Content-Length", str(len(data)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(data)

    def log_message(self, *args):
        pass  # 不在终端里刷屏


def self_test(url):
    # 老师检查用：python play_web.py --selftest。不开浏览器，像网页一样按接口试这一关有的东西
    import urllib.request

    def post(path, asked=None):
        request = urllib.request.Request(url + path, json.dumps(asked or {}).encode("utf-8"), {"Content-Type": "application/json"})
        return json.loads(urllib.request.urlopen(request, timeout=10).read().decode("utf-8"))

    def fail(name, got):
        print("自检没通过（" + name + "）：" + got.get("error", got.get("message", "")) + " " + got.get("detail", ""))
        sys.exit(1)

    def need(name, ok, detail):
        if not ok:
            fail(name, {"error": HINT, "detail": detail})

    page = urllib.request.urlopen(url + "/", timeout=10).read().decode("utf-8")
    names = ("wall", "floor", "target", "box", "box_on", "player")
    pictures = [urllib.request.urlopen(url + "/assets/" + n + ".png", timeout=10).read() for n in names]
    if "仓库小帮手" not in page or any(not p.startswith(b"\x89PNG") for p in pictures):
        print("自检没通过：网页或图片打不开")
        sys.exit(1)
    done = ["网页", "6 张图片"]
    got = post("/api/levels")
    if not got.get("ok"):
        fail("关卡", got)
    need("关卡", got["total"] == 6, "一共应该是 6 关，网页收到的是 " + str(got["total"]))
    if STAGE >= 7:
        need("关卡名字", got["heads"][0].startswith("小试身手"), "第 1 关的名字应该是“小试身手”，网页收到的是 " + got["heads"][0])
    got = post("/api/start", {"level": 1})
    if not got.get("ok"):
        fail("开局", got)
    need("开局", got["cells"] == FIRST, "第 1 关画出来应该是 " + str(FIRST) + "，网页收到的是 " + str(got["cells"]))
    done += ["开局"]
    if STAGE >= 2:
        lines = post("/api/lines")
        if not lines.get("ok"):
            fail("board_lines", lines)
        need("board_lines", lines["lines"] == FIRST, "board_lines 交回 " + str(lines["lines"]))
        done.append("画出来")
    if STAGE >= 3:
        for d in "RRRR":
            got = post("/api/move", {"dir": d})
            if not got.get("ok"):
                fail("走路", got)
        need("推箱子", got["moves"] == "RRRR" and got["won"], "第 1 关往右走 4 步就过关，网页收到 moves=" + got["moves"] + "，过关=" + str(got["won"]))
        done += ["走路", "推箱子", "过关"]
    if STAGE >= 5:
        post("/api/start", {"level": 1})
        post("/api/move", {"dir": "R"})
        post("/api/move", {"dir": "R"})
        got = post("/api/undo")
        if not got.get("ok"):
            fail("撤销", got)
        need("撤销", got["steps"] == 1 and got["moves"] == "R", "走两步撤销一步，应该剩 1 步，网页收到 " + str(got["steps"]) + " 步")
        got = post("/api/restart")
        need("重来", got.get("ok") and got["steps"] == 0, "重来以后应该是 0 步")
        done += ["撤销", "重来"]
    if STAGE >= 6:
        done.append("从 levels.txt 读关卡")
    if STAGE >= 7:
        post("/api/start", {"level": 1})
        for d in "RRRR":
            got = post("/api/move", {"dir": d})
        need("最好成绩", got.get("ok") and "最好 4 步" in got["title"], "过关以后名字后面应该写“最好 4 步”，网页收到的是 " + str(got.get("title")))
        done.append("最好成绩")
    if STAGE >= 8:
        need("存档", os.path.isfile(BEST_FILE), "过关以后应该存进 best.txt")
        done.append("存进 best.txt")
    print("自检通过（第 " + str(STAGE) + " 关）：" + "、".join(done) + "都对。")


def main():
    if not os.path.isfile(API):
        print("还没有编译好的 api。" + BUILD)
        sys.exit(1)
    server = HTTPServer(("127.0.0.1", 0), Handler)  # 端口写 0：让电脑自己挑一个空着的
    url = "http://127.0.0.1:" + str(server.server_address[1])
    if "--selftest" in sys.argv:
        threading.Thread(target=server.serve_forever, daemon=True).start()
        try:
            self_test(url)
        finally:
            server.shutdown()
            api.stop()
        return
    print("仓库小帮手网页版（第 " + str(STAGE) + " 关）：" + url + "/")
    print("浏览器没有自己打开的话，把上面的网址复制到浏览器里。按 Ctrl+C 结束。")
    webbrowser.open(url + "/")
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print("再见！")
    finally:
        api.stop()


main()
