// 【装蛋盒】
// 输入鸡蛋数 n 和每盒能装 k 个，都是整数，每盒至少装 1 个。
// 第一行输出要几个盒子，第二行输出最后一盒还空几格。
// 例如输入：25 6
// 应该输出（每个一行）：5、5
// 提示：盒子数有了，空格怎么从盒子数算出来？
// ↓ 在下面这段程序上改

#include <iostream>
#include <cmath>
using namespace std;

int main() {
    int n = 0, k = 0;
    cin >> n >> k;
    cout << ceil(n * 1.0 / k) << endl;
    return 0;
}
