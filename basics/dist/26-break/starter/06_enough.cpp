// 【走够 100 步】
// 一直输入走的步数，都是正整数。加起来到 100 步就停，
//   输出一共输入了几次。
// 例如输入：30 50 40 10
// 应该输出：3
// 提示：先加，再问够没够。
// ↓ 在下面这段程序上改

#include <iostream>
using namespace std;

int main() {
    int total = 0;
    while (true) {
        int x = 0;
        cin >> x;
        if (x == 0) {
            break;
        }
        total += x;
    }
    cout << total << endl;
    return 0;
}
