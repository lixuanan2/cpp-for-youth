// 第 2 关测试：下一步棋
// 老师提供，学生不用改。编译运行这个文件，怎么运行见 guide.md。
// 它会用同一个文件夹里你写的 tictactoe.h。

#include "tictactoe.h"
#include "check.h"

int main() {
    {
        Board b(".........");
        b.setCell(4, 'X');
        check_text(b.getCells(), "....X....", "setCell(4, 'X') 改了 4 号格");
    }
    {
        Board b(".........");
        b.setCell(0, 'O');
        check_text(b.getCells(), "O........", "setCell(0, 'O') 改了 0 号格");
    }
    {
        Board b(".........");
        b.setCell(9, 'X');
        check_text(b.getCells(), ".........", "setCell(9, …)：没有 9 号格，整个不改");
    }
    {
        Board b(".........");
        b.setCell(-1, 'X');
        check_text(b.getCells(), ".........", "setCell(-1, …)：整个不改");
    }
    {
        Board b(".........");
        b.setCell(0, 'A');
        check_text(b.getCells(), ".........", "只能放 X、O 或 '.'，A 整个不改");
    }
    {
        Board b("X........");
        b.setCell(0, '.');
        check_text(b.getCells(), ".........", "setCell 放 '.' 能清掉一格");
    }
    {
        Board b("X........");
        check_bool(b.put(0, 'O'), false, "0 号格有子，put 交回 false");
    }
    {
        Board b("X........");
        b.put(0, 'O');
        check_text(b.getCells(), "X........", "put 不成，棋盘不变");
    }
    {
        Board b("X........");
        check_bool(b.put(8, 'O'), true, "8 号格空着，put 交回 true");
    }
    {
        Board b("X........");
        b.put(8, 'O');
        check_text(b.getCells(), "X.......O", "put 成了，8 号格是 O");
    }
    {
        Board b("XO.XO....");
        b.put(6, 'X');
        check_text(b.getCells(), "XO.XO.X..", "下完以后其他格子都不变");
    }
    return check_summary();
}
