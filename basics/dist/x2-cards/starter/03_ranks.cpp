// 【写出名次】
// 先输入 n，再输入 n 行编号和分数，都是整数。排好以后，
//   每行输出“名次 编号”。
// 分数一样名次一样，后面的名次跳过去：两个第 2，下一个是第 4。
// 例如输入（每个一行）：4、101 85、102 92、103 85、104 70
// 应该输出（每个一行）：1 102、2 101、2 103、4 104
// 提示：名次什么时候才变？变成几？
// ↓ 在下面这段程序上改

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Record {
    int id;
    int score;
};

bool higher(Record a, Record b) {
    if (a.score != b.score) {
        return a.score > b.score;
    }
    return a.id < b.id;
}

int main() {
    int n = 0;
    cin >> n;
    vector<Record> v;
    for (int i = 0; i < n; i++) {
        Record r;
        cin >> r.id >> r.score;
        v.push_back(r);
    }
    sort(v.begin(), v.end(), higher);
    for (int i = 0; i < n; i++) {
        cout << v[i].id << " " << v[i].score << endl;
    }
    return 0;
}
