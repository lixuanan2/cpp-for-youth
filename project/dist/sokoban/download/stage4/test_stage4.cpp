// 第 4 关测试：过关了吗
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

vector<string> LEVEL_S = {
    "######",
    "#@*  #",
    "######",
};

vector<string> LEVEL_W = {
    "#####",
    "#@$.#",
    "#####",
};

int main() {
    {
        Game g = new_game(LEVEL_W);
        check_int(boxes_left(g), 1, "关卡 W 开局：还差 1 个目标");
    }
    {
        Game g = new_game(LEVEL_W);
        check_bool(is_won(g), false, "关卡 W 开局：还没过关");
    }
    {
        Game g = new_game(LEVEL_W);
        g = move(g, 'R');
        check_int(boxes_left(g), 0, "关卡 W 往右推一步：一个都不差了");
    }
    {
        Game g = new_game(LEVEL_W);
        g = move(g, 'R');
        check_bool(is_won(g), true, "关卡 W 往右推一步：过关");
    }
    {
        Game g = new_game(LEVEL_B);
        check_int(boxes_left(g), 2, "关卡 B 三个目标，一个上面有箱子：还差 2 个");
    }
    {
        Game g = new_game(LEVEL_B);
        check_bool(is_won(g), false, "关卡 B 还没过关");
    }
    {
        Game g = new_game(LEVEL_S);
        check_bool(is_won(g), true, "关卡 S 箱子一开始就在目标上：算过关");
    }
    {
        Game g = new_game(LEVEL_S);
        g = move(g, 'R');
        check_int(boxes_left(g), 1, "关卡 S 把箱子推下目标：还差 1 个");
    }
    {
        Game g = new_game(LEVEL_S);
        g = move(g, 'R');
        check_bool(is_won(g), false, "关卡 S 把箱子推下目标：不算过关了");
    }
    {
        Game g = new_game(LEVEL_A);
        g = move(g, 'L');
        g = move(g, 'D');
        g = move(g, 'R');
        check_bool(is_won(g), true, "关卡 A 走三步把箱子推上目标：过关");
    }
    return check_summary();
}
