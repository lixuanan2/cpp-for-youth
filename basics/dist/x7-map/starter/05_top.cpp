// 【出现最多的水果】
// 先输入 n，再输入 n 个水果名。
// 输出出现最多的那个和次数；一样多，就输出名字排在前面的。
// 例如输入（每个一行）：6、pear fig pear kiwi fig pear
// 应该输出：pear 3
// ↓ 从这里开始写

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
    cout << m.size() << endl;
    return 0;
}
