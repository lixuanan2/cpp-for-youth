// 井字棋（类版） —— 第 3 关：谁赢了
// 你只改最下面“第 3 关：你来写”里的方法。
// 类名、方法名和参数不能改：老师的测试按这些名字检查。
// 写完保存，运行 test_stage3.cpp 检查；全部通过再运行 play.cpp 玩。
// 这个文件没有 main，不要单独编译它；要编译运行的是 test_stage3.cpp。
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

    // ===== 老师写好的：前几关的参考答案，不用改 =====

    Board(string c) {
        // 造一盘棋：给它 9 个字符，放进 cells
        // 例子：Board b("X...O....");  以后 b.getCells() 还 "X...O...."
        cells = c;
    }

    string getCells() {
        // getter：把 9 格原样交出来
        // 例子：Board("X...O....") 的 getCells() 还 "X...O...."
        return cells;
    }

    char getCell(int i) {
        // getter：交出第 i 格
        // 不在 0 到 8 就交回 '?'
        // 例子：Board("X...O....") 的 getCell(0) 还 'X'，getCell(9) 还 '?'
        if (i < 0 || i > 8) {
            return '?';
        }
        return cells[i];
    }

    bool canPut(int i) {
        // 第 i 格能不能下：i 在 0 到 8，而且 cells[i] 是 '.'
        // 例子：Board(".........") 的 canPut(4) 还 true，canPut(9) 还 false
        if (i < 0 || i > 8) {
            return false;
        }
        return cells[i] == '.';
    }

    void setCell(int i, char who) {
        // setter：先检查，合理才改第 i 格
        // 合理：i 在 0 到 8，who 是 'X'、'O' 或 '.'；不合理就整个不改
        // 例子：setCell(4, 'X') 以后 getCells() 是 "....X...."；setCell(9, 'X') 不改
        if (i >= 0 && i <= 8 && (who == 'X' || who == 'O' || who == '.')) {
            cells[i] = who;
        }
    }

    bool put(int i, char who) {
        // 下一步棋：能下（canPut）就用 setCell 放上 who，交回 true；不能下就不改，交回 false
        // who 只会是 'X' 或 'O'
        // 例子：Board("X........") 的 put(0, 'O') 还 false，put(8, 'O') 还 true
        if (!canPut(i)) {
            return false;
        }
        setCell(i, who);
        return true;
    }

    // ===== 第 3 关：你来写 =====
    // 把下面方法里的 return 换成你的代码。现在的 return 只是占位，测试会不通过。

    char lineOwner(int a, int b, int c) {
        // 一条线上的三格 a、b、c：都是 'X' 还 'X'，都是 'O' 还 'O'，不然还 '.'
        // 例子：Board("XXX......") 的 lineOwner(0, 1, 2) 还 'X'
        return '.';
    }

    char winner() {
        // 赢的一方 'X' 或 'O'；没人赢就还 '.'
        // 一共 8 条线：横 0 1 2、3 4 5、6 7 8；竖 0 3 6、1 4 7、2 5 8；斜 0 4 8、2 4 6
        // 例子：Board("OOO.X.X..") 的 winner() 还 'O'
        return '.';
    }
};
