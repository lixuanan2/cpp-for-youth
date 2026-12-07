// 第 5 关测试：撤销和重来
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
        g = undo(g);
        check_text(lines_text(board_lines(g)), "#######|#     #|#  $  #|#  @  #|#  $. #|#  $# #|#######|", "一步没走就撤销：地图不变");
    }
    {
        Game g = new_game(LEVEL_A);
        g = move(g, 'L');
        g = undo(g);
        check_int(g.pr, 3, "往左走再撤销：人回到 (3, 3)（行）");
        check_int(g.pc, 3, "往左走再撤销：人回到 (3, 3)（列）");
    }
    {
        Game g = new_game(LEVEL_A);
        g = move(g, 'L');
        g = undo(g);
        check_int(g.steps, 0, "往左走再撤销：步数回到 0");
    }
    {
        Game g = new_game(LEVEL_A);
        g = move(g, 'L');
        g = undo(g);
        check_text(g.moves, "", "往左走再撤销：moves 又是空的");
    }
    {
        Game g = new_game(LEVEL_A);
        g = move(g, 'R');
        g = undo(g);
        check_int(g.pr, 3, "往右走再撤销：人回到 (3, 3)（行）");
        check_int(g.pc, 3, "往右走再撤销：人回到 (3, 3)（列）");
    }
    {
        Game g = new_game(LEVEL_A);
        g = move(g, 'L');
        g = move(g, 'D');
        g = undo(g);
        check_int(g.pr, 3, "往左再往下，撤销一步：人在 (3, 2)（行）");
        check_int(g.pc, 2, "往左再往下，撤销一步：人在 (3, 2)（列）");
    }
    {
        Game g = new_game(LEVEL_A);
        g = move(g, 'L');
        g = move(g, 'D');
        g = undo(g);
        check_text(g.moves, "L", "往左再往下，撤销一步：moves 是 \"L\"");
    }
    {
        Game g = new_game(LEVEL_A);
        g = move(g, 'U');
        g = undo(g);
        check_char(cell(g, 2, 3), '$', "往上推了箱子再撤销：箱子回到 (2, 3)");
    }
    {
        Game g = new_game(LEVEL_A);
        g = move(g, 'U');
        g = undo(g);
        check_char(cell(g, 1, 3), ' ', "往上推了箱子再撤销：(1, 3) 空出来");
    }
    {
        Game g = new_game(LEVEL_A);
        g = move(g, 'U');
        g = move(g, 'U');
        g = undo(g);
        check_int(g.pr, 3, "没走成的那次不算：推一下、撞墙、撤销，人回到 (3, 3)（行）");
        check_int(g.pc, 3, "没走成的那次不算：推一下、撞墙、撤销，人回到 (3, 3)（列）");
    }
    {
        Game g = new_game(LEVEL_A);
        g = move(g, 'L');
        g = move(g, 'L');
        g = move(g, 'U');
        g = move(g, 'U');
        g = undo(g);
        g = undo(g);
        check_int(g.pr, 3, "走四步撤两步：人在 (3, 1)（行）");
        check_int(g.pc, 1, "走四步撤两步：人在 (3, 1)（列）");
    }
    {
        Game g = new_game(LEVEL_A);
        g = move(g, 'L');
        g = move(g, 'L');
        g = move(g, 'U');
        g = move(g, 'U');
        g = undo(g);
        g = undo(g);
        check_int(g.steps, 2, "走四步撤两步：步数是 2");
    }
    {
        Game g = new_game(LEVEL_A);
        g = move(g, 'L');
        g = move(g, 'D');
        g = move(g, 'R');
        g = undo(g);
        check_char(cell(g, 4, 4), '.', "推上目标再撤销：目标又空出来 '.'");
    }
    {
        Game g = new_game(LEVEL_A);
        g = move(g, 'L');
        g = move(g, 'D');
        g = move(g, 'R');
        g = undo(g);
        check_bool(is_won(g), false, "推上目标再撤销：又没过关");
    }
    {
        Game g = new_game(LEVEL_A);
        g = move(g, 'U');
        g = move(g, 'L');
        g = move(g, 'L');
        g = move(g, 'D');
        g = move(g, 'R');
        g = restart(g);
        check_text(lines_text(board_lines(g)), "#######|#     #|#  $  #|#  @  #|#  $. #|#  $# #|#######|", "走了五步再重来：地图和开局一样");
    }
    {
        Game g = new_game(LEVEL_A);
        g = move(g, 'U');
        g = move(g, 'L');
        g = move(g, 'L');
        g = move(g, 'D');
        g = move(g, 'R');
        g = restart(g);
        check_int(g.steps, 0, "重来以后：步数是 0");
    }
    {
        Game g = new_game(LEVEL_A);
        g = move(g, 'U');
        g = move(g, 'L');
        g = move(g, 'L');
        g = move(g, 'D');
        g = move(g, 'R');
        g = restart(g);
        check_text(g.moves, "", "重来以后：moves 是空的");
    }
    return check_summary();
}
