// 仓库小帮手 —— 老师给网页版用的小程序（第 @STAGE@ 关）。学生不用改，也不用看懂。
// play_web.py 会运行它：网页上按一下，play_web.py 就发一行命令过来，它调用你写的函数，回一行结果。
// 它记着网页上正在玩的这一盘。只用这一关和前几关的函数，后面几关的函数还没写也能编译。
//
// 先编译它（编译好的 api 或 api.exe 要和 play_web.py 在同一个文件夹）：
//   Dev-C++：打开 api.cpp，按 F9（编译）。
//   命令行：g++ api.cpp -o api
//
// 命令一行一条，回答一行 JSON：
//   levels          一共几关、每关的名字
//   start 1         开第几关，回这一盘的样子
//   move U          走一步（第 3 关起）
//   undo、restart   撤销、重来（第 5 关起）
//   lines           看 board_lines 交回什么（第 2 关起）
// 回答里 calls 是这一步调用了你的哪些函数、交回了什么；你的函数交回的东西不对时回 {"trouble": "…"}。

#define STAGE @STAGE@

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "sokoban.h"
using namespace std;

// 第 6 关以前，关卡写在这里（和 levels.txt 里的一样）
const string BUILT_IN_TITLE[6] = {"小试身手", "拐个弯", "三只箱子", "两头跑", "绕远路", "大仓库"};
const vector<string> BUILT_IN_MAP[6] = {
    {"########", "#@  $ .#", "########"},
    {"#######", "#@    #", "#  $  #", "### # #", "  #  .#", "  #####"},
    {"########", "# .  . #", "# $##$ #", "#  @   #", "## $ ###", " # .  #", " ######"},
    {"########", "#  .   #", "# $##$ #", "#@  .  #", "########"},
    {"  #####", "###   #", "#  $# ##", "# #  . #", "#  $ # #", "##.@   #", " #######"},
    {" #######", " #  .  #", "##$# $ ##", "#  @  . #", "# $##.# #", "#.   $  #", "#########"}
};

Game game;              // 网页上正在玩的这一盘
bool playing = false;   // 开过一关没有
int level = 1;          // 第几关
vector<string> calls;   // 这一步调用了你的哪些函数
string trouble;         // 你的函数交回的东西不对时，说哪里不对
#if STAGE >= 7
vector<Level> shelf;
bool pack_ready = false;
#endif

string number(int n) {
    if (n < 0) {
        return "-" + number(-n);
    }
    if (n < 10) {
        return string(1, char('0' + n));
    }
    return number(n / 10) + string(1, char('0' + n % 10));
}

// 放进 JSON 的一段字：引号和反斜杠前面加 \，看不见的控制字符换成 ?，中文照原样
string text(string s) {
    string out = "\"";
    for (int k = 0; k < (int) s.size(); k++) {
        char c = s[k];
        if (c == '"' || c == '\\') {
            out += '\\';
            out += c;
        } else if (c >= 0 && c < 32) {
            out += '?';
        } else {
            out += c;
        }
    }
    return out + "\"";
}

string list(vector<string> v) {
    string out = "[";
    for (int k = 0; k < (int) v.size(); k++) {
        out += (k ? ", " : "") + text(v[k]);
    }
    return out + "]";
}

string yes_no(bool b) {
    return b ? "true" : "false";
}

// 网页右边怎么写一个值（照开发文档的写法）
string shown(string s) {
    return "\"" + s + "\"";
}

string shown(char c) {
    return string("'") + c + "'";
}

string shown(vector<string> v) {
    string out = "{";
    for (int k = 0; k < (int) v.size() && k < 2; k++) {
        out += (k ? ", " : "") + shown(v[k]);
    }
    if (v.size() > 2) {
        out += ", …共 " + number(v.size()) + " 行";
    }
    return out + "}";
}

void told(string what) {
    calls.push_back(what);
}

bool fine(Game g, string name) {
    // 交回来的一盘游戏，行数列数要放得进地图
    if (g.rows < 0 || g.rows > MAXN || g.cols < 0 || g.cols > MAXN) {
        trouble = name + " 交回的一盘是 " + number(g.rows) + " 行 " + number(g.cols) + " 列，应该在 0 到 " + number(MAXN) + " 之间";
        return false;
    }
    return true;
}

#if STAGE >= 7
// 第 7 关还没有 load_title：前端自己从 levels.txt 里找每关的名字
vector<string> file_titles() {
    vector<string> heads;
    ifstream in("levels.txt");
    string text;
    bool fresh = true;
    while (getline(in, text)) {
        if (text.size() > 0 && text[text.size() - 1] == '\r') {
            text = text.substr(0, text.size() - 1);
        }
        if (text.find_first_not_of(' ') == string::npos) {
            fresh = true;
        } else if (fresh) {
            heads.push_back(text[0] == ';' ? text.substr(1) : "第 " + number(heads.size() + 1) + " 关");
            fresh = false;
        }
    }
    return heads;
}

void make_pack() {
    if (pack_ready) {
        return;
    }
#if STAGE >= 8
    shelf = load_pack("levels.txt");
    told("load_pack(\"levels.txt\") 交回 " + number(shelf.size()) + " 个 Level");
    load_best("best.txt", shelf);
    told("load_best(\"best.txt\", pack)");
#else
    vector<string> names = file_titles();
    for (int k = 0; k < (int) names.size(); k++) {
        shelf.push_back(Level(names[k], load_level("levels.txt", k + 1)));
    }
    told("Level(…) 造了 " + number(shelf.size()) + " 个");
#endif
    pack_ready = true;
}
#endif

int total() {
#if STAGE >= 7
    make_pack();
    return shelf.size();
#elif STAGE == 6
    int n = count_levels("levels.txt");
    told("count_levels(\"levels.txt\") 交回 " + number(n));
    return n;
#else
    return 6;
#endif
}

string title(int k) {
#if STAGE >= 7
    string t = shelf[k - 1].toString();
    told("toString() 交回 " + shown(t));
    return t;
#elif STAGE == 6
    return "第 " + number(k) + " 关";
#else
    return BUILT_IN_TITLE[k - 1];
#endif
}

Game start(int k) {
#if STAGE >= 7
    Game g = shelf[k - 1].start();
    told("start() 交回 game");
    return g;
#else
#if STAGE == 6
    vector<string> lines = load_level("levels.txt", k);
    told("load_level(\"levels.txt\", " + number(k) + ") 交回 " + shown(lines));
#else
    vector<string> lines = BUILT_IN_MAP[k - 1];
#endif
    Game g = new_game(lines);
    told("new_game(" + shown(lines) + ") 交回 game");
    return g;
#endif
}

// 一格画成什么。第 2 关起问你的 cell；第 1 关前端自己看结构体
char look(Game g, int y, int x) {
#if STAGE >= 2
    return cell(g, y, x);
#else
    if (g.pr == y && g.pc == x) {
        return g.ground[y][x] == '.' ? '+' : '@';
    }
    if (g.boxes[y][x]) {
        return g.ground[y][x] == '.' ? '*' : '$';
    }
    return g.ground[y][x];
#endif
}

string state() {
    vector<string> cells;
    for (int y = 0; y < game.rows; y++) {
        string drawn = "";
        for (int x = 0; x < game.cols; x++) {
            char ch = look(game, y, x);
            if (string("# .$*@+").find(ch) == string::npos) {
                trouble = (STAGE >= 2 ? "cell(g, " + number(y) + ", " + number(x) + ") 交回 " : "new_game 交回的一盘里有 ")
                          + shown(ch) + "，应该是地图上的一个字符";
                return "";
            }
            drawn += ch;
        }
        cells.push_back(drawn);
    }
#if STAGE >= 2
    told("cell(g, …) 画了 " + number(game.rows) + " 行 " + number(game.cols) + " 列");
#endif
#if STAGE >= 4
    int left = boxes_left(game);
    told("boxes_left(g) 交回 " + number(left));
    bool won = is_won(game);
    told(string("is_won(g) 交回 ") + yes_no(won));
#else
    int left = 0;   // 第 4 关以前前端自己数画出来的 '$'
    for (int y = 0; y < (int) cells.size(); y++) {
        for (int x = 0; x < (int) cells[y].size(); x++) {
            if (cells[y][x] == '$') {
                left++;
            }
        }
    }
    bool won = left == 0;
#endif
    int n = total();
#if STAGE >= 7
    if (won) {
        shelf[level - 1].setBest(game.steps);
        told("setBest(" + number(game.steps) + ")");
#if STAGE >= 8
        save_best("best.txt", shelf);
        told("save_best(\"best.txt\", pack)");
#endif
    }
#endif
    return "{\"level\": " + number(level) + ", \"total\": " + number(n) + ", \"title\": " + text(title(level))
           + ", \"cells\": " + list(cells) + ", \"steps\": " + number(game.steps) + ", \"moves\": " + text(game.moves)
           + ", \"left\": " + number(left) + ", \"won\": " + yes_no(won);
}

string answer(string command) {
    string rest;
    if (command == "levels") {
        int n = total();
        vector<string> heads;
        for (int k = 1; k <= n; k++) {
            heads.push_back(title(k));
        }
        return "{\"total\": " + number(n) + ", \"heads\": " + list(heads);
    }
    if (command == "start") {
        int k = 1;
        cin >> k;
        if (k < 1 || k > total()) {
            k = 1;
        }
        level = k;
        game = start(k);
        playing = true;
        return fine(game, STAGE >= 7 ? "start" : "new_game") ? state() : "";
    }
    if (!playing) {
        getline(cin, rest);
        return "{\"nogame\": true";
    }
#if STAGE >= 2
    if (command == "lines") {
        vector<string> lines = board_lines(game);
        told("board_lines(g) 交回 " + shown(lines));
        return "{\"lines\": " + list(lines);
    }
#endif
#if STAGE >= 3
    if (command == "move") {
        char d = '?';
        cin >> d;
        game = move(game, d);
        told("move(g, " + shown(d) + ") 交回 game");
        return fine(game, "move") ? state() : "";
    }
#endif
#if STAGE >= 5
    if (command == "undo") {
        game = undo(game);
        told("undo(g) 交回 game");
        return fine(game, "undo") ? state() : "";
    }
    if (command == "restart") {
        game = restart(game);
        told("restart(g) 交回 game");
        return fine(game, "restart") ? state() : "";
    }
#endif
    getline(cin, rest);
    return "{\"locked\": true";
}

int main() {
    string command;
    while (cin >> command) {
        calls.clear();
        trouble = "";
        string got = answer(command);
        if (trouble != "") {
            got = "{\"trouble\": " + text(trouble);
        }
        cout << got << ", \"calls\": " << list(calls) << "}" << endl;
    }
    return 0;
}
