// 【数字出现几次】
// 先输入 n，再输入 n 个整数。
// 按数从小到大，每行输出“数 次数”。
// 例如输入（每个一行）：7、5 3 5 9 3 5 1
// 应该输出（每个一行）：1 1、3 2、5 3、9 1
// 提示：键也可以是 int。
// ↓ 在下面这段程序上改

#include <iostream>
#include <string>
#include <map>
using namespace std;

int main() {
    int n = 0;
    cin >> n;
    map<string, int> m;
    for (int i = 0; i < n; i++) {
        string w;
        cin >> w;
        m[w]++;
    }
    for (auto p : m) {
        cout << p.first << " " << p.second << endl;
    }
    return 0;
}
