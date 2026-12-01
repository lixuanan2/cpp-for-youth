// 【离得最近的两个数】
// 一直读整数，读到 0 停，0 不算，至少有两个数。离得最近的两个数，
//   差是几？只输出这个差。
// 例如输入：9 2 14 6 0
// 应该输出：3
// 提示：排好以后，离得最近的两个数在哪里？
// ↓ 在下面这段程序上改

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    vector<int> v;
    int x = 0;
    cin >> x;
    while (x != 0) {
        v.push_back(x);
        cin >> x;
    }
    sort(v.begin(), v.end());
    int n = v.size();
    for (int i = 0; i < n; i++) {
        cout << v[i] << " ";
    }
    cout << endl;
    return 0;
}
