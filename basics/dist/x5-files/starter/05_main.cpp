// 【把闰年搬进自己的文件】
// 第 17 课的程序：输入两个年份，输出这两年之间有几个闰年。
// 把它拆成 leap.h、leap.cpp、main.cpp 三个文件，
//   在 Wandbox 上一起编译。
// 例如输入：2000 2024
// 应该输出：7
// ↓ 从这里开始写

#include <iostream>
using namespace std;

bool leap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
}

int main() {
    int a = 0, b = 0;
    cin >> a >> b;
    int count = 0;
    for (int y = a; y <= b; y++) {
        if (leap(y)) {
            count++;
        }
    }
    cout << count << endl;
    return 0;
}
