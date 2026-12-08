# 密码小队 —— 老师的网页版前端“密码转盘”（第 @STAGE@ 关）。学生不用改，也不用看懂。
# 先让 test_stage@STAGE@.cpp 全部通过，再编译 api.cpp，最后运行这个文件（要装 Python）：它会打开浏览器，在网页上用你写的函数。
# 每做完一关，网页上就多一样东西：
#   第 1 关：密码转盘，换钥匙就转（letter_at、shift_letter），点字母看它是第几个（letter_pos）
#   第 2 关：加密、解密一句话（encrypt、decrypt）
#   第 3 关：破解老师的密信，26 把钥匙的分数排出来（count_letters、score、best_key）
#   第 4 关：破解报告（make_report、better、crack）
#   第 5 关：口令加密、解密，打开最后一封信（word_shift、encrypt_word、decrypt_word）
# 后面几关的东西在网页上是灰的，写着“第 N 关解锁”。它和 play.cpp 用的是同一组函数，你写的 cipher.h 一行都不用改。
# 网页每要问一次你的函数，这个文件就发一行命令给 api（api.cpp 编译出来的程序），api 调用你的函数再回一行结果。
# 网页在 web 文件夹里，不用图片。
#
# 网页和这个文件怎么说话（和 Python 版一样）：
#   POST /api/wheel    发 {"k": 3}                                转盘：每个字母移 k 个变成什么
#   POST /api/pos      发 {"ch": "c"}                             这个字母是第几个
#   POST /api/letters  发 {}                                      老师的密信
#   POST /api/lock     发 {"how": "encrypt", "text": "…", "k": 3}  加密、解密一句话（第 2 关起）
#   POST /api/crack    发 {"i": 1}                                破解第几封密信（第 3 关起）
#   POST /api/word     发 {"how": "encrypt", "text": "…", "word": "mima"}   口令加密、解密（第 5 关起）
#   回的都是 JSON，calls 是这一步调用了你的哪些函数、交回了什么：
#     {"ok": true, "top": ["a", …], "bottom": ["d", …], "calls": [...]}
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
HINT = "先让 test_stage@STAGE@.cpp 全部通过。"
TYPES = {".html": "text/html; charset=utf-8", ".png": "image/png", ".svg": "image/svg+xml", ".css": "text/css", ".js": "text/javascript"}
API = os.path.join(HERE, "api.exe" if os.name == "nt" else "api")
BUILD = "先编译 api.cpp：Dev-C++ 打开 api.cpp 按 F9；或者在这个文件夹里输入 g++ api.cpp -o api"
WAIT = 3  # 秒：你的函数这么久还没回答，就当它停不下来了
ABC = "abcdefghijklmnopqrstuvwxyz"  # 前端自己检查用，和你的函数无关
# 老师的密信，和 play.cpp 里的一样：前四封各用一把钥匙，最后一封用了口令，口令藏在第 4 封里
LETTERS = [
    "kxdq blqj mld ux pl pd aldr gxl",
    "xtyr etly qlyr ifp klt nlz nslyr ut sp",
    "fc qo wuha tuc dcui mbc bio gcuh xy aoc tc fc",
    "gbp ovb fp mlun epu kl rvb spun zop epun epun",
    "dwam uq ao jma cxv pnbvt rb yhgk jh xbv ja",
]


class Api:
    # 编译好的 api 程序：发一行命令，读一行回答。它崩了（比如口令是空的、下标超出字符串）或停不下来，就换一个新的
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
        return {"ok": False, "error": HINT, "detail": "api 没有回答：你的函数可能让程序停了（比如 % 后面是 0、下标超出字符串），或者停不下来。改好再试。", "calls": []}
    if "trouble" in got:
        return {"ok": False, "error": HINT, "detail": got["trouble"], "calls": got.get("calls", [])}
    if got.get("locked"):
        return {"ok": False, "error": HINT, "detail": "api 不认识这个命令：api.cpp 是不是别的关的？", "calls": got.get("calls", [])}
    got["ok"] = True
    return got


def one_line(text):
    # 一句话里的换行换成空格：发给 api 的命令一行一条
    return str(text).replace("\r", " ").replace("\n", " ")


def number(value, default):
    try:
        return max(-100000, min(100000, int(value)))
    except (TypeError, ValueError):
        return default


def clean_word(typed):
    # 口令只留字母，大写当小写：打成 "xing xing" 或 "XingXing"，用的都是 xingxing（和 play.cpp 一样）
    word = ""
    for ch in typed.lower():
        if "a" <= ch <= "z":
            word = word + ch
    return word


def crack(i):
    text = LETTERS[i - 1]
    if i == len(LETTERS):
        if STAGE >= 5:
            return {"ok": True, "i": i, "text": text, "word": True, "calls": [],
                    "message": "这一封用的是口令，一把钥匙解不开。它已经放进上面的框了：口令藏在第 4 封信里，填好口令，点“用口令解密”。"}
        return {"ok": True, "i": i, "text": text, "word": True, "calls": [], "message": "这一封用的是口令，一把钥匙解不开，到第 5 关再拆。"}
    got = ask("crack " + text)
    if got.get("ok"):
        got["i"] = i
        got["text"] = text
    return got


def answer(path, asked):
    if path == "/api/wheel":
        return ask("wheel " + str(number(asked.get("k"), 3)))
    if path == "/api/pos":
        ch = str(asked.get("ch", "a"))[:1]
        return ask("pos " + (ch if ch in ABC and ch else "a"))
    if path == "/api/letters":
        return {"ok": True, "letters": LETTERS, "calls": []}
    if path == "/api/lock":
        if STAGE < 2:
            return {"ok": False, "message": "加密、解密要等第 2 关解锁。", "calls": []}
        how = "e" if asked.get("how") == "encrypt" else "d"
        return ask("lock %s %d %s" % (how, number(asked.get("k"), 3), one_line(asked.get("text", ""))))
    if path == "/api/crack":
        if STAGE < 3:
            return {"ok": False, "message": "破解要等第 3 关解锁。", "calls": []}
        i = number(asked.get("i"), 1)
        return crack(i if 1 <= i <= len(LETTERS) else 1)
    if path == "/api/word":
        if STAGE < 5:
            return {"ok": False, "message": "口令要等第 5 关解锁。", "calls": []}
        typed = str(asked.get("word", ""))
        word = clean_word(typed)
        how = "e" if asked.get("how") == "encrypt" else "d"
        got = ask("word %s .%s %s" % (how, word, one_line(asked.get("text", ""))))
        if got.get("ok"):
            got["word"] = word
            got["cleaned"] = word != typed
        return got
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
        if type(asked) != dict:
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
        got = json.loads(urllib.request.urlopen(request, timeout=10).read().decode("utf-8"))
        if not got.get("ok"):
            print("自检没通过（" + path + "）：" + got.get("error", got.get("message", "")) + " " + got.get("detail", ""))
            sys.exit(1)
        return got

    def need(name, ok, detail):
        if not ok:
            print("自检没通过（" + name + "）：" + HINT + " " + detail)
            sys.exit(1)

    page = urllib.request.urlopen(url + "/", timeout=10).read().decode("utf-8")
    if "密码小队" not in page:
        print("自检没通过：网页打不开")
        sys.exit(1)
    done = ["网页"]
    got = post("/api/wheel", {"k": 3})
    need("转盘", "".join(got["top"]) == ABC, "外圈应该是 a 到 z，网页收到的是 " + "".join(got["top"]))
    need("转盘", "".join(got["bottom"]) == ABC[3:] + ABC[:3], "钥匙 3 时里圈应该从 d 开始，网页收到的是 " + "".join(got["bottom"]))
    got = post("/api/pos", {"ch": "c"})
    need("第几个", got["pos"] == 2, "c 应该是第 2 个，网页收到的是 " + str(got["pos"]))
    done += ["转盘", "第几个"]
    if STAGE >= 2:
        got = post("/api/lock", {"how": "encrypt", "text": "ni hao", "k": 1})
        need("加密", got["result"] == "oj ibp", "ni hao 用钥匙 1 加密应该是 oj ibp，网页收到的是 " + got["result"])
        got = post("/api/lock", {"how": "decrypt", "text": "oj ibp", "k": 1})
        need("解密", got["result"] == "ni hao", "oj ibp 用钥匙 1 解密应该是 ni hao，网页收到的是 " + got["result"])
        done += ["加密", "解密"]
    if STAGE >= 3:
        got = post("/api/crack", {"i": 1})
        need("破解", got["best"] == 3 and got["rows"][3]["plain"] == "huan ying jia ru mi ma xiao dui",
             "第 1 封应该是钥匙 3，网页收到的是钥匙 " + str(got["best"]))
        letters = len([ch for ch in LETTERS[0] if ch in ABC])
        need("数字母", got["count"] == letters, "第 1 封有 %d 个字母，网页收到的是 %s" % (letters, got["count"]))
        done += ["破解前 4 封"]
    if STAGE >= 4:
        report = post("/api/crack", {"i": 4})["report"]
        need("破解报告", report["key"] == 7 and report["plain"].startswith("zui hou"), "第 4 封的报告应该是钥匙 7，网页收到的是 " + str(report))
        done.append("破解报告")
    if STAGE >= 5:
        got = post("/api/word", {"how": "decrypt", "text": LETTERS[-1], "word": "xing xing"})
        need("口令", got["word"] == "xingxing" and got["result"] == "gong xi ni men wan cheng le quan bu ren wu",
             "最后一封用口令 xingxing 解开，网页收到的是 " + got["result"])
        done.append("口令打开最后一封")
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
    print("密码小队网页版（第 " + str(STAGE) + " 关）：" + url + "/")
    print("浏览器没有自己打开的话，把上面的网址复制到浏览器里。按 Ctrl+C 结束。")
    webbrowser.open(url + "/")
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print("再见！")
    finally:
        api.stop()


main()
