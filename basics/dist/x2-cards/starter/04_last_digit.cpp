// 【按个位排】
// 先输入 n，再输入 n 个正整数。按个位从小到大排；个位一样，
//   小的在前。
// 排好以后在一行里输出，每个数后面空一格。
// 例如输入（每个一行）：5、23 41 15 31 9
// 应该输出：31 41 23 15 9
// ↓ 从这里开始写

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n = 0;
    cin >> n;
    vector<int> v;
    for (int i = 0; i < n; i++) {
        int x = 0;
        cin >> x;
        v.push_back(x);
    }
    sort(v.begin(), v.end());
    for (int i = 0; i < n; i++) {
        cout << v[i] << " ";
    }
    cout << endl;
    return 0;
}
