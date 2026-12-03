// 【两人掷骰子比大小】
// 输入轮数 n，每轮 A、B 各掷一个骰子，点数大的赢一轮，
//   一样就都不算。
// 最后输出 A 几, B 几。先用固定的数：每轮从输入读两个点数，
//   写对了再换成两个 rand() % 6 + 1。
// 例如输入（每个一行）：3、6 2、3 5、4 4
// 应该输出：A 1, B 1
// ↓ 从这里开始写

#include <iostream>
using namespace std;

int main() {
    int n = 0;
    cin >> n;
    int a = 0, b = 0;
    for (int i = 0; i < n; i++) {
        int x = 0, y = 0;
        cin >> x >> y;
    }
    cout << "A " << a << ", B " << b << endl;
    return 0;
}
