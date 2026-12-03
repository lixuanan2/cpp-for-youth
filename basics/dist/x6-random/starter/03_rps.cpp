// 【石头剪刀布】
// 0 是石头，1 是剪刀，2 是布。输入你出的和电脑出的两个数，
// 输出 You win、You lose 或 Draw。写对以后，
//   把电脑那个换成 rand() % 3。
// 例如输入：0 1
// 应该输出：You win
// 提示：石头赢剪刀、剪刀赢布、布赢石头。
// ↓ 在下面这段程序上改

#include <iostream>
using namespace std;

int main() {
    int me = 0, pc = 0;
    cin >> me >> pc;
    if (me == pc) {
        cout << "Draw" << endl;
    }
    return 0;
}
