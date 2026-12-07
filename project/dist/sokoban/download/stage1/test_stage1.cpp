// 第 1 关测试：开局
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

vector<string> LEVEL_E = {
    "#####",
    "#   #",
    "#@$.#",
    "#####",
};

int main() {
    {
        check_int(count_cols(LEVEL_A), 7, "关卡 A 每行 7 格，有 7 列");
    }
    {
        check_int(count_cols(LEVEL_C), 6, "关卡 C 最长的一行有 6 格，所以 6 列");
    }
    {
        check_int(count_cols(LEVEL_D), 5, "关卡 D 中间两行最长，有 5 格，所以 5 列");
    }
    {
        Game g = blank_game(LEVEL_A);
        check_int(g.rows, 7, "空的一盘：关卡 A 有 7 行");
    }
    {
        Game g = blank_game(LEVEL_A);
        check_int(g.cols, 7, "空的一盘：关卡 A 有 7 列");
    }
    {
        Game g = blank_game(LEVEL_C);
        check_int(g.rows, 4, "空的一盘：关卡 C 有 4 行");
    }
    {
        Game g = blank_game(LEVEL_C);
        check_int(g.cols, 6, "空的一盘：关卡 C 有 6 列（列数看最长的一行）");
    }
    {
        Game g = blank_game(LEVEL_A);
        check_int(g.steps, 0, "空的一盘：步数是 0");
    }
    {
        Game g = blank_game(LEVEL_A);
        check_text(g.moves, "", "空的一盘：还没走过，moves 是空的");
    }
    {
        Game g = blank_game(LEVEL_A);
        check_char(g.ground[0][0], ' ', "空的一盘：(0, 0) 先是空地");
    }
    {
        Game g = blank_game(LEVEL_A);
        check_bool(g.boxes[2][3], false, "空的一盘：(2, 3) 先没有箱子");
    }
    {
        Game g = blank_game(LEVEL_A);
        g = read_cell(g, 0, 0, '#');
        check_char(g.ground[0][0], '#', "read_cell 记一面墙 '#'");
    }
    {
        Game g = blank_game(LEVEL_A);
        g = read_cell(g, 4, 4, '.');
        check_char(g.ground[4][4], '.', "read_cell 记一个目标 '.'");
    }
    {
        Game g = blank_game(LEVEL_A);
        g = read_cell(g, 2, 3, '$');
        check_bool(g.boxes[2][3], true, "read_cell 记一个箱子 '$'");
    }
    {
        Game g = blank_game(LEVEL_A);
        g = read_cell(g, 2, 3, '$');
        check_char(g.ground[2][3], ' ', "read_cell 记箱子 '$'：地面还是空地");
    }
    {
        Game g = blank_game(LEVEL_A);
        g = read_cell(g, 1, 2, '*');
        check_char(g.ground[1][2], '.', "read_cell 记 '*'：地面是目标");
    }
    {
        Game g = blank_game(LEVEL_A);
        g = read_cell(g, 1, 2, '*');
        check_bool(g.boxes[1][2], true, "read_cell 记 '*'：上面有箱子");
    }
    {
        Game g = blank_game(LEVEL_A);
        g = read_cell(g, 3, 4, '@');
        check_int(g.pr, 3, "read_cell 记人 '@'：人到了 (3, 4)（行）");
        check_int(g.pc, 4, "read_cell 记人 '@'：人到了 (3, 4)（列）");
    }
    {
        Game g = blank_game(LEVEL_A);
        g = read_cell(g, 2, 1, '+');
        check_int(g.pr, 2, "read_cell 记 '+'：人到了 (2, 1)（行）");
        check_int(g.pc, 1, "read_cell 记 '+'：人到了 (2, 1)（列）");
    }
    {
        Game g = blank_game(LEVEL_A);
        g = read_cell(g, 2, 1, '+');
        check_char(g.ground[2][1], '.', "read_cell 记 '+'：地面是目标");
    }
    {
        Game g = blank_game(LEVEL_A);
        g = read_cell(g, 1, 1, ' ');
        check_char(g.ground[1][1], ' ', "read_cell 记空地 ' '：什么都不变");
    }
    {
        Game g = new_game(LEVEL_A);
        check_int(g.pr, 3, "开局：关卡 A 人在 (3, 3)（行）");
        check_int(g.pc, 3, "开局：关卡 A 人在 (3, 3)（列）");
    }
    {
        Game g = new_game(LEVEL_E);
        check_int(g.pr, 2, "开局：关卡 E 人在第 2 行第 1 列（行和列别弄反）（行）");
        check_int(g.pc, 1, "开局：关卡 E 人在第 2 行第 1 列（行和列别弄反）（列）");
    }
    {
        Game g = new_game(LEVEL_B);
        check_int(g.pr, 1, "开局：关卡 B 人站在目标上，在 (1, 1)（行）");
        check_int(g.pc, 1, "开局：关卡 B 人站在目标上，在 (1, 1)（列）");
    }
    {
        Game g = new_game(LEVEL_A);
        check_char(g.ground[0][0], '#', "开局：(0, 0) 是墙");
    }
    {
        Game g = new_game(LEVEL_A);
        check_bool(g.boxes[2][3], true, "开局：(2, 3) 有箱子");
    }
    {
        Game g = new_game(LEVEL_A);
        check_char(g.ground[4][4], '.', "开局：(4, 4) 是目标");
    }
    {
        Game g = new_game(LEVEL_A);
        check_char(g.ground[3][3], ' ', "开局：人站的 (3, 3) 地面是空地");
    }
    {
        Game g = new_game(LEVEL_C);
        check_char(g.ground[0][5], ' ', "开局：关卡 C 第 0 行只有 4 格，(0, 5) 是空地");
    }
    {
        Game g = new_game(LEVEL_A);
        check_int(g.steps, 0, "开局：步数是 0");
    }
    return check_summary();
}
