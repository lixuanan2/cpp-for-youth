// 井字棋（类版） —— 第 1 关：这一格能下吗
// 你只改最下面“第 1 关：你来写”里的方法。
// 类名、方法名和参数不能改：老师的测试按这些名字检查。
// 写完保存，运行 test_stage1.cpp 检查；全部通过再运行 play.cpp 玩。
// 这个文件没有 main，不要单独编译它；要编译运行的是 test_stage1.cpp。
//
// 棋盘还是 9 格，放在 Board 的 cells 里，格子编号 0 到 8：
//
//      0 | 1 | 2
//     ---+---+---
//      3 | 4 | 5
//     ---+---+---
//      6 | 7 | 8
//
// 'X' 和 'O' 是棋子，'.' 是空格。例如 Board b("X...O...."); 是 X 在 0 号格、O 在 4 号格。

#include <string>
using namespace std;


class Board {
private:
    string cells;
public:

    // ===== 第 1 关：你来写 =====
    // 把下面方法里的 return 换成你的代码。现在的 return 只是占位，测试会不通过。

    Board(string c) {
        // 造一盘棋：给它 9 个字符，放进 cells
        // 例子：Board b("X...O....");  以后 b.getCells() 还 "X...O...."
        cells = ".........";
    }

    string getCells() {
        // getter：把 9 格原样交出来
        // 例子：Board("X...O....") 的 getCells() 还 "X...O...."
        return "";
    }

    char getCell(int i) {
        // getter：交出第 i 格
        // 不在 0 到 8 就交回 '?'
        // 例子：Board("X...O....") 的 getCell(0) 还 'X'，getCell(9) 还 '?'
        return '.';
    }

    bool canPut(int i) {
        // 第 i 格能不能下：i 在 0 到 8，而且 cells[i] 是 '.'
        // 例子：Board(".........") 的 canPut(4) 还 true，canPut(9) 还 false
        return false;
    }
};
