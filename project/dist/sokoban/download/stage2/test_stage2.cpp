// 第 2 关测试：画出来
// 老师提供，学生不用改。编译运行这个文件，怎么运行见 guide.md。
// 它会用同一个文件夹里你写的 sokoban.h。

#include "sokoban.h"
#include "check.h"

vector<string> LEVEL_A = {
    "#######",
    "#     #",
    "#  $  #",
    "#  @  #",
    "#  $. #",
    "#  $# #",
    "#######",
};

vector<string> LEVEL_B = {
    "######",
    "#+*. #",
    "# $  #",
    "######",
};

vector<string> LEVEL_C = {
    "####",
    "#@ ###",
    "#  $.#",
    "######",
};

vector<string> LEVEL_D = {
    "###",
    "#@ ##",
    "# $.#",
    "####",
};

// 把几行连成一段字，方便比较：每行后面一个 '|'
string lines_text(vector<string> v) {
    string s = "";
    int n = v.size();
    for (int i = 0; i < n; i++) {
        s = s + v[i] + "|";
    }
    return s;
}

int main() {
    {
        Game g = new_game(LEVEL_A);
        check_char(cell(g, 0, 0), '#', "(0, 0) 画墙 '#'");
    }
    {
        Game g = new_game(LEVEL_A);
        check_char(cell(g, 1, 1), ' ', "(1, 1) 画空地 ' '");
    }
    {
        Game g = new_game(LEVEL_A);
        check_char(cell(g, 2, 3), '$', "(2, 3) 画箱子 '$'");
    }
    {
        Game g = new_game(LEVEL_A);
        check_char(cell(g, 3, 3), '@', "(3, 3) 画人 '@'");
    }
    {
        Game g = new_game(LEVEL_A);
        check_char(cell(g, 4, 4), '.', "(4, 4) 画目标 '.'");
    }
    {
        Game g = new_game(LEVEL_B);
        check_char(cell(g, 1, 1), '+', "人站在目标上画 '+'");
    }
    {
        Game g = new_game(LEVEL_B);
        check_char(cell(g, 1, 2), '*', "箱子在目标上画 '*'");
    }
    {
        Game g = new_game(LEVEL_A);
        check_char(cell(g, -1, 0), ' ', "地图上面外头 (-1, 0) 算空地 ' '");
    }
    {
        Game g = new_game(LEVEL_A);
        check_char(cell(g, 7, 0), ' ', "地图下面外头 (7, 0) 算空地 ' '");
    }
    {
        Game g = new_game(LEVEL_A);
        check_char(cell(g, 0, 7), ' ', "地图右边外头 (0, 7) 算空地 ' '");
    }
    {
        Game g = new_game(LEVEL_A);
        g.pr = 1;
        g.pc = 1;
        check_char(cell(g, 1, 1), '@', "人挪到 (1, 1) 以后，(1, 1) 画 '@'");
    }
    {
        Game g = new_game(LEVEL_A);
        g.pr = 1;
        g.pc = 1;
        check_char(cell(g, 3, 3), ' ', "人挪走以后，(3, 3) 画空地 ' '");
    }
    {
        Game g = new_game(LEVEL_A);
        check_text(lines_text(board_lines(g)), "#######|#     #|#  $  #|#  @  #|#  $. #|#  $# #|#######|", "关卡 A 画出来和关卡一样");
    }
    {
        Game g = new_game(LEVEL_B);
        check_text(lines_text(board_lines(g)), "######|#+*. #|# $  #|######|", "关卡 B 画出来和关卡一样（有 '+' 和 '*'）");
    }
    {
        Game g = new_game(LEVEL_C);
        check_text(lines_text(board_lines(g)), "####  |#@ ###|#  $.#|######|", "关卡 C 短的那行补上空格，每行都是 6 格");
    }
    {
        Game g = new_game(LEVEL_D);
        check_text(lines_text(board_lines(g)), "###  |#@ ##|# $.#|#### |", "关卡 D 第一行和最后一行补上空格");
    }
    return check_summary();
}
