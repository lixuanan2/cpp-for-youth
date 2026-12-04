// 井字棋（类版） —— 第 1 到 2 关的参考答案（老师用，不要发给学生）

#include <string>
using namespace std;


class Board {
private:
    string cells;
public:
    // ===== 参考答案 =====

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
};
