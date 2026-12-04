// 第 4 关测试：下满没有、轮到谁、画出来
// 老师提供，学生不用改。编译运行这个文件，怎么运行见 guide.md。
// 它会用同一个文件夹里你写的 tictactoe.h。

#include "tictactoe.h"
#include "check.h"

int main() {
    {
        Board b(".........");
        check_bool(b.isFull(), false, "空棋盘没下满");
    }
    {
        Board b("XOXXOOOXX");
        check_bool(b.isFull(), true, "9 格都有子，下满了");
    }
    {
        Board b("XOXXOOOX.");
        check_bool(b.isFull(), false, "还剩 8 号格，没下满");
    }
    {
        Board b(".........");
        check_char(b.turn(), 'X', "开局 X 先下");
    }
    {
        Board b("X........");
        check_char(b.turn(), 'O', "X 下了一步，轮到 O");
    }
    {
        Board b("XO.......");
        check_char(b.turn(), 'X', "一人一步，轮到 X");
    }
    {
        Board b("XOXOXO...");
        check_char(b.turn(), 'X', "各三步，轮到 X");
    }
    {
        Board b("X.O.X...O");
        check_text(b.toString(), "X.O\n.X.\n..O", "toString 交回三行");
    }
    {
        Board b(".........");
        check_text(b.toString(), "...\n...\n...", "空棋盘也是三行");
    }
    {
        Board b("XOXXOOOXX");
        check_text(b.toString(), "XOX\nXOO\nOXX", "下满的棋盘");
    }
    return check_summary();
}
