// 仓库小帮手 —— 老师的文字版前端（第 @STAGE@ 关）。学生不用改，也不用看懂。
// 先运行 test_stage@STAGE@.cpp，全部通过以后再编译运行这个文件。关卡越往后，这里能玩的就越多：
//   第 1 关：看你的 new_game 读出来的地图          第 2 关：地图由你的 cell 画，打出 board_lines
//   第 3 关：w a s d 走，推箱子（move）           第 4 关：过关由你的 is_won 说了算
//   第 5 关：u 撤销、r 重来，就是完整的游戏了      第 6 关：关卡从 levels.txt 读
//   第 7 关：每关的名字和最好成绩（Level）         第 8 关：成绩存进 best.txt，下次还在
// 怎么玩：输入一串字母再按回车，一个字母一步。n 下一关，p 上一关，q 退出。

#define STAGE @STAGE@

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <cctype>
#include "sokoban.h"
#ifdef _WIN32
// 只用 Windows 的这一个函数，自己写一句声明，不 include <windows.h>：
// 新的 GCC 默认 C++17，windows.h 里的 byte 会和 std::byte 撞名，编译不过
extern "C" __declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int);
#endif

using namespace std;

const string HINT = "先让 test_stage@STAGE@.cpp 全部通过。";
const string LEVEL_FILE = "levels.txt";
const string BEST_FILE = "best.txt";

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

#if STAGE >= 7
vector<Level> shelf;

// 第 7 关还没有 load_title：前端自己从 levels.txt 里找每关的名字
vector<string> file_titles() {
    vector<string> heads;
    ifstream in(LEVEL_FILE.c_str());
    string text;
    bool fresh = true;
    while (getline(in, text)) {
        if (text.size() > 0 && text[text.size() - 1] == '\r') {
            text = text.substr(0, text.size() - 1);
        }
        if (text.find_first_not_of(' ') == string::npos) {
            fresh = true;
        } else if (fresh) {
            if (text[0] == ';') {
                heads.push_back(text.substr(1));
            } else {
                heads.push_back("第 " + to_string(heads.size() + 1) + " 关");
            }
            fresh = false;
        }
    }
    return heads;
}
#endif

void load_levels() {
#if STAGE >= 8
    shelf = load_pack(LEVEL_FILE);
    load_best(BEST_FILE, shelf);
#elif STAGE == 7
    vector<string> names = file_titles();
    for (int k = 0; k < (int)names.size(); k++) {
        shelf.push_back(Level(names[k], load_level(LEVEL_FILE, k + 1)));
    }
#endif
}

int total_levels() {
#if STAGE >= 7
    return shelf.size();
#elif STAGE == 6
    return count_levels(LEVEL_FILE);
#else
    return 6;
#endif
}

string title_of(int k) {
#if STAGE >= 7
    return shelf[k - 1].toString();
#elif STAGE == 6
    return "第 " + to_string(k) + " 关";
#else
    return BUILT_IN_TITLE[k - 1];
#endif
}

Game start_level(int k) {
#if STAGE >= 7
    return shelf[k - 1].start();
#elif STAGE == 6
    return new_game(load_level(LEVEL_FILE, k));
#else
    return new_game(BUILT_IN_MAP[k - 1]);
#endif
}

#if STAGE >= 7
// 过关时记成绩
void record(int k, int steps) {
    shelf[k - 1].setBest(steps);
#if STAGE >= 8
    save_best(BEST_FILE, shelf);
    cout << "成绩记下了：" << shelf[k - 1].toString() << endl;
#else
    cout << "这次打开以后的最好成绩：" << shelf[k - 1].toString() << endl;
#endif
}
#endif

// 一格画成什么字符。第 2 关起用你的 cell；第 1 关还没有 cell，前端自己看结构体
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

// 还差几个箱子。第 4 关起用你的 boxes_left；以前前端自己数画出来的 '$'
int left_of(Game g) {
#if STAGE >= 4
    return boxes_left(g);
#else
    int count = 0;
    for (int y = 0; y < g.rows; y++) {
        for (int x = 0; x < g.cols; x++) {
            if (look(g, y, x) == '$') {
                count++;
            }
        }
    }
    return count;
#endif
}

bool won(Game g) {
#if STAGE >= 4
    return is_won(g);
#else
    return left_of(g) == 0;
#endif
}

// 一格画成两个字符，看着更像方块。老师换图形前端时，只换这里
string tile(char ch) {
    if (ch == '#') return "##";
    if (ch == ' ') return "  ";
    if (ch == '.') return "<>";
    if (ch == '$') return "[]";
    if (ch == '*') return "{}";
    if (ch == '@') return "@@";
    if (ch == '+') return "@>";
    return "??";
}

void show(Game g, int k) {
    cout << endl;
    for (int y = 0; y < g.rows; y++) {
        string drawn = "";
        for (int x = 0; x < g.cols; x++) {
            drawn += tile(look(g, y, x));
        }
        cout << "  " << drawn << endl;
    }
    cout << "第 " << k << "/" << total_levels() << " 关 " << title_of(k) << "   走了 " << g.steps
         << " 步   还差 " << left_of(g) << " 个箱子" << endl;
#if STAGE == 1
    cout << "你的 new_game 读出来：" << g.rows << " 行 " << g.cols << " 列，人在第 " << g.pr << " 行第 " << g.pc << " 列" << endl;
#endif
#if STAGE == 2
    cout << "你的 board_lines 交回：" << endl;
    vector<string> lines = board_lines(g);
    for (int i = 0; i < (int)lines.size(); i++) {
        cout << "  |" << lines[i] << "|" << endl;
    }
#endif
    cout << "## 墙  <> 目标  [] 箱子  {} 箱子在目标上  @@ 你" << endl;
}

// 自己画的关卡常见的毛病：太大放不下，或者没有目标（一开局就算过关）
bool level_ok(int k) {
    Game g = start_level(k);
    if (g.rows < 0 || g.rows > MAXN || g.cols < 0 || g.cols > MAXN) {
        cout << "第 " << k << " 关读出来是 " << g.rows << " 行 " << g.cols << " 列：最多 " << MAXN << " 行、" << MAXN << " 列。" << endl;
        return false;
    }
#if STAGE >= 4
    if (boxes_left(g) == 0) {
        cout << "第 " << k << " 关一开局就过关了：要有目标 '.'，目标上不能已经都有箱子。" << endl;
        return false;
    }
#endif
    return true;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);   // 让 Windows 控制台按 UTF-8 显示中文（要在教室电脑上确认）
#endif
    load_levels();
    if (total_levels() == 0) {
        ifstream file(LEVEL_FILE.c_str());
        if (STAGE >= 6 && file) {
            cout << "读不出关卡：你的函数交回的是空的。" << HINT << endl;
        } else {
            cout << "找不到关卡：" << LEVEL_FILE << "，要和 play.cpp 放在同一个文件夹，在这个文件夹里运行。" << endl;
        }
        return 0;
    }
    for (int i = 1; i <= total_levels(); i++) {
        if (!level_ok(i)) {
            cout << "先改好 " << LEVEL_FILE << " 里的这一关再玩。" << endl;
            return 0;
        }
    }
    int k = 1;
    Game g = start_level(k);
    show(g, k);
    string keys = "n、p 换关，q 退出";
    if (STAGE >= 5) {
        keys = "w a s d 走，u 撤销，r 重来，n/p 换关，q 退出";
    } else if (STAGE >= 3) {
        keys = "w a s d 走，n/p 换关，q 退出";
    }
    string typed;
    while (true) {
        cout << keys << "：";
        if (!getline(cin, typed)) {
            typed = "q";
        }
        for (int i = 0; i < (int)typed.size(); i++) {
            char ch = tolower((unsigned char)typed[i]);   // 输入法没关、打进中文也不出错
#if STAGE >= 3
            if (ch == 'w') g = move(g, 'U');
            if (ch == 's') g = move(g, 'D');
            if (ch == 'a') g = move(g, 'L');
            if (ch == 'd') g = move(g, 'R');
#endif
#if STAGE >= 5
            if (ch == 'u') g = undo(g);
            if (ch == 'r') g = restart(g);
#endif
            if (ch == 'q') {
                cout << "再见！" << endl;
                return 0;
            }
            if (ch == 'n' || ch == 'p') {
                if (ch == 'n' && k < total_levels()) k++;
                if (ch == 'p' && k > 1) k--;
                g = start_level(k);
            }
            if (STAGE >= 3 && won(g)) {
                show(g, k);
                cout << "第 " << k << " 关过关！一共走了 " << g.steps << " 步：" << g.moves << endl;
#if STAGE >= 7
                record(k, g.steps);
#endif
                if (k == total_levels()) {
                    cout << "全部 " << total_levels() << " 关都过了，太厉害了！" << endl;
                    return 0;
                }
                k++;
                g = start_level(k);
                break;
            }
        }
        show(g, k);
    }
}
