// 第 3 关测试：谁赢了
// 老师提供，学生不用改。编译运行这个文件，怎么运行见 guide.md。
// 它会用同一个文件夹里你写的 tictactoe.h。

#include "tictactoe.h"
#include "check.h"

int main() {
    {
        Board b("XXX......");
        check_char(b.lineOwner(0, 1, 2), 'X', "0 1 2 三格都是 X");
    }
    {
        Board b("XXO......");
        check_char(b.lineOwner(0, 1, 2), '.', "0 1 2 不一样，没人占");
    }
    {
        Board b(".........");
        check_char(b.lineOwner(0, 1, 2), '.', "三格都是空的，不算谁占");
    }
    {
        Board b("O..O..O..");
        check_char(b.lineOwner(0, 3, 6), 'O', "0 3 6 三格都是 O");
    }
    {
        Board b("OOO.X.X..");
        check_char(b.winner(), 'O', "第一横排 O 赢");
    }
    {
        Board b("...XXX.O.");
        check_char(b.winner(), 'X', "第二横排 X 赢");
    }
    {
        Board b("O.XO.XX..");
        check_char(b.winner(), '.', "差一点但没人赢");
    }
    {
        Board b("......XXX");
        check_char(b.winner(), 'X', "最下面一横排 X 赢");
    }
    {
        Board b("O..O..O..");
        check_char(b.winner(), 'O', "左边一竖 0 3 6 O 赢");
    }
    {
        Board b(".X..X..X.");
        check_char(b.winner(), 'X', "中间一竖 1 4 7 X 赢");
    }
    {
        Board b("..O..O..O");
        check_char(b.winner(), 'O', "右边一竖 2 5 8 O 赢");
    }
    {
        Board b("X...X...X");
        check_char(b.winner(), 'X', "斜线 0 4 8 X 赢");
    }
    {
        Board b("..O.O.O..");
        check_char(b.winner(), 'O', "斜线 2 4 6 O 赢");
    }
    {
        Board b("XOXXOOOXX");
        check_char(b.winner(), '.', "下满了也没人赢，是平局");
    }
    return check_summary();
}
