// 第 5 关测试：和电脑下
// 老师提供，学生不用改。编译运行这个文件，怎么运行见 guide.md。
// 它会用同一个文件夹里你写的 tictactoe.h。

#include "tictactoe.h"
#include "check.h"

int main() {
    {
        Board b("XX.OO....");
        check_bool(b.winsWith(2, 'X'), true, "X 下 2 就连成一线");
    }
    {
        Board b("XX.OO....");
        check_bool(b.winsWith(5, 'X'), false, "X 下 5 不会赢");
    }
    {
        Board b("XX.OO....");
        b.winsWith(2, 'X');
        check_text(b.getCells(), "XX.OO....", "winsWith 只试，不改自己的棋盘");
    }
    {
        Board b("XX.OO....");
        check_int(b.computerMove(), 2, "轮到 X：下 2 号格就赢");
    }
    {
        Board b("OO.XX.X..");
        check_int(b.computerMove(), 2, "轮到 O：下 2 号格就赢");
    }
    {
        Board b("XX..O....");
        check_int(b.computerMove(), 2, "轮到 O：要堵住 2");
    }
    {
        Board b("X...X..O.");
        check_int(b.computerMove(), 8, "轮到 O：要堵住斜线的 8 号格");
    }
    {
        Board b("XX.OO.X..");
        check_int(b.computerMove(), 5, "轮到 O：自己能赢比堵对方更要紧");
    }
    {
        Board b("X........");
        check_int(b.computerMove(), 1, "没有要赢、要堵的：下第一个空格");
    }
    {
        Board b("XOXOX....");
        check_int(b.computerMove(), 6, "轮到 O：先堵编号小的 6");
    }
    {
        Board b("XX.OO....");
        b.computerMove();
        check_text(b.getCells(), "XX.OO....", "computerMove 只试，不改自己的棋盘");
    }
    return check_summary();
}
