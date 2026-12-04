// 第 1 关测试：这一格能下吗
// 老师提供，学生不用改。编译运行这个文件，怎么运行见 guide.md。
// 它会用同一个文件夹里你写的 tictactoe.h。

#include "tictactoe.h"
#include "check.h"

int main() {
    {
        Board b("X...O....");
        check_text(b.getCells(), "X...O....", "造的时候给的 9 格，getCells 原样交出来");
    }
    {
        Board b(".........");
        check_text(b.getCells(), ".........", "空棋盘的 getCells");
    }
    {
        Board b("X...O....");
        check_char(b.getCell(0), 'X', "getCell(0) 是 X");
    }
    {
        Board b("X...O....");
        check_char(b.getCell(4), 'O', "getCell(4) 是 O");
    }
    {
        Board b("X...O....");
        check_char(b.getCell(1), '.', "getCell(1) 是空格");
    }
    {
        Board b("X...O....");
        check_char(b.getCell(9), '?', "没有 9 号格，getCell 还 '?'");
    }
    {
        Board b("X...O....");
        check_char(b.getCell(-1), '?', "没有 -1 号格，getCell 还 '?'");
    }
    {
        Board b(".........");
        check_bool(b.canPut(4), true, "空棋盘的 4 号格可以下");
    }
    {
        Board b("X........");
        check_bool(b.canPut(0), false, "0 号格已经有 X，不能下");
    }
    {
        Board b("XOXOXOXO.");
        check_bool(b.canPut(8), true, "只剩 8 号格是空的，可以下");
    }
    {
        Board b(".........");
        check_bool(b.canPut(9), false, "没有 9 号格，不能下");
    }
    {
        Board b(".........");
        check_bool(b.canPut(-1), false, "没有 -1 号格，不能下");
    }
    return check_summary();
}
