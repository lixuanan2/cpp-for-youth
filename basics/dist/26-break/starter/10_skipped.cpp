// 【跳过了几个】
// 一直输入价格，0 是读完了，负数是输错的，跳过。
// 第一行照样输出总价，第二行输出跳过了几个负数。
// 例如输入：5 -8 3 -1 0
// 应该输出（每个一行）：8、2
// 提示：数一下写在 continue 前面还是后面？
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
        if (x < 0) {
            continue;
        }
        total += x;
    }
    cout << total << endl;
    return 0;
}
