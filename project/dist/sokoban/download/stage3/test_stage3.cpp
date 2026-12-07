// 第 3 关测试：走一步、推箱子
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
        check_int(step_row('U'), -1, "往 'U' 走一步，行号变 -1");
    }
    {
        check_int(step_row('D'), 1, "往 'D' 走一步，行号变 1");
    }
    {
        check_int(step_row('L'), 0, "往 'L' 走一步，行号变 0");
    }
    {
        check_int(step_row('R'), 0, "往 'R' 走一步，行号变 0");
    }
    {
        check_int(step_row('X'), 0, "往 'X' 走一步，行号变 0");
    }
    {
        check_int(step_col('U'), 0, "往 'U' 走一步，列号变 0");
    }
    {
        check_int(step_col('D'), 0, "往 'D' 走一步，列号变 0");
    }
    {
        check_int(step_col('L'), -1, "往 'L' 走一步，列号变 -1");
    }
    {
        check_int(step_col('R'), 1, "往 'R' 走一步，列号变 1");
    }
    {
        check_int(step_col('X'), 0, "往 'X' 走一步，列号变 0");
    }
    {
        Game g = new_game(LEVEL_A);
        check_bool(is_free(g, 1, 1), true, "(1, 1) 是空地，能站");
    }
    {
        Game g = new_game(LEVEL_A);
        check_bool(is_free(g, 0, 0), false, "(0, 0) 是墙，不能站");
    }
    {
        Game g = new_game(LEVEL_A);
        check_bool(is_free(g, 2, 3), false, "(2, 3) 有箱子，不能站");
    }
    {
        Game g = new_game(LEVEL_A);
        check_bool(is_free(g, 4, 4), true, "(4, 4) 是目标，能站");
    }
    {
        Game g = new_game(LEVEL_A);
        check_bool(is_free(g, -1, 3), false, "地图外头 (-1, 3) 不能站");
    }
    {
        Game g = new_game(LEVEL_A);
        check_bool(is_free(g, 3, 7), false, "地图外头 (3, 7) 不能站");
    }
    {
        Game g = new_game(LEVEL_A);
        g.pr = 3;
        g.pc = 4;
        g = move(g, 'U');
        check_int(g.pr, 2, "上面是空地：人往上走到 (2, 4)（行）");
        check_int(g.pc, 4, "上面是空地：人往上走到 (2, 4)（列）");
    }
    {
        Game g = new_game(LEVEL_A);
        g.pr = 3;
        g.pc = 4;
        g = move(g, 'U');
        check_int(g.steps, 1, "走成一步，步数是 1");
    }
    {
        Game g = new_game(LEVEL_A);
        g.pr = 3;
        g.pc = 4;
        g = move(g, 'U');
        check_text(g.moves, "U", "走成一步，moves 记下 \"U\"");
    }
    {
        Game g = new_game(LEVEL_A);
        g.pr = 1;
        g.pc = 2;
        g = move(g, 'L');
        check_int(g.pr, 1, "往左走：(1, 2) 走到 (1, 1)（行）");
        check_int(g.pc, 1, "往左走：(1, 2) 走到 (1, 1)（列）");
    }
    {
        Game g = new_game(LEVEL_A);
        g.pr = 1;
        g.pc = 1;
        g = move(g, 'R');
        check_int(g.pr, 1, "往右走：(1, 1) 走到 (1, 2)（行）");
        check_int(g.pc, 2, "往右走：(1, 1) 走到 (1, 2)（列）");
    }
    {
        Game g = new_game(LEVEL_A);
        g.pr = 1;
        g.pc = 1;
        g = move(g, 'D');
        check_int(g.pr, 2, "往下走：(1, 1) 走到 (2, 1)（行）");
        check_int(g.pc, 1, "往下走：(1, 1) 走到 (2, 1)（列）");
    }
    {
        Game g = new_game(LEVEL_A);
        g.pr = 1;
        g.pc = 1;
        g = move(g, 'U');
        check_int(g.pr, 1, "上面是墙：人不动（行）");
        check_int(g.pc, 1, "上面是墙：人不动（列）");
    }
    {
        Game g = new_game(LEVEL_A);
        g.pr = 1;
        g.pc = 1;
        g = move(g, 'U');
        check_int(g.steps, 0, "撞墙不算步数");
    }
    {
        Game g = new_game(LEVEL_A);
        g = move(g, 'X');
        check_int(g.steps, 0, "不认识的方向 'X'：不动，也不算步数");
    }
    {
        Game g = new_game(LEVEL_A);
        g = move(g, 'U');
        check_int(g.pr, 2, "往上推箱子：人走到箱子原来的 (2, 3)（行）");
        check_int(g.pc, 3, "往上推箱子：人走到箱子原来的 (2, 3)（列）");
    }
    {
        Game g = new_game(LEVEL_A);
        g = move(g, 'U');
        check_char(cell(g, 1, 3), '$', "往上推箱子：箱子到了 (1, 3)");
    }
    {
        Game g = new_game(LEVEL_A);
        g = move(g, 'U');
        check_text(lines_text(board_lines(g)), "#######|#  $  #|#  @  #|#     #|#  $. #|#  $# #|#######|", "往上推箱子：画出来的地图");
    }
    {
        Game g = new_game(LEVEL_A);
        g = move(g, 'U');
        g = move(g, 'U');
        check_int(g.pr, 2, "箱子顶到墙，再推：人还在 (2, 3)（行）");
        check_int(g.pc, 3, "箱子顶到墙，再推：人还在 (2, 3)（列）");
    }
    {
        Game g = new_game(LEVEL_A);
        g = move(g, 'U');
        g = move(g, 'U');
        check_int(g.steps, 1, "箱子顶到墙，再推：步数还是 1");
    }
    {
        Game g = new_game(LEVEL_A);
        g = move(g, 'D');
        check_int(g.pr, 3, "两个箱子挨着，推不动：人还在 (3, 3)（行）");
        check_int(g.pc, 3, "两个箱子挨着，推不动：人还在 (3, 3)（列）");
    }
    {
        Game g = new_game(LEVEL_A);
        g = move(g, 'D');
        check_char(cell(g, 4, 3), '$', "两个箱子挨着，推不动：下面的箱子还在 (4, 3)");
    }
    {
        Game g = new_game(LEVEL_A);
        g.pr = 1;
        g.pc = 3;
        g = move(g, 'D');
        check_char(cell(g, 3, 3), '$', "往下推箱子：箱子从 (2, 3) 到了 (3, 3)");
    }
    {
        Game g = new_game(LEVEL_A);
        g.pr = 2;
        g.pc = 4;
        g = move(g, 'L');
        check_char(cell(g, 2, 2), '$', "往左推箱子：箱子从 (2, 3) 到了 (2, 2)");
    }
    {
        Game g = new_game(LEVEL_A);
        g.pr = 4;
        g.pc = 2;
        g = move(g, 'R');
        check_char(cell(g, 4, 4), '*', "往右把箱子推上目标：那一格画 '*'");
    }
    {
        Game g = new_game(LEVEL_A);
        g.pr = 1;
        g.pc = 1;
        g = move(g, 'R');
        g = move(g, 'R');
        g = move(g, 'D');
        g = move(g, 'U');
        g = move(g, 'U');
        check_text(g.moves, "RRDU", "走成的方向连起来；撞墙那次不记");
    }
    return check_summary();
}
