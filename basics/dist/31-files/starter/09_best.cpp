// 【最高分】
// 先输入局数 n，再输入每局的分数，分数都不小于 0，
//   每局调用一次 play。
// 你只写 void play(int score)：比记着的最高分高，就存起来，
//   输出 New record；不然输出 Best 和最高分。
// 一样高不算新纪录。
// 例如输入（每个一行）：5、0 30 30 20 45
// 应该输出（一共 5 行，这里用 / 隔开）：
//   New record / New record / Best 30 / Best 30 / New record
// ↓ 从这里开始写

#include <iostream>
#include <fstream>
using namespace std;

void save(int x) {
    ofstream out("score.txt");
    out << x << endl;
    out.close();
}

int load() {
    ifstream in("score.txt");
    int x = 0;
    if (in >> x) {
        return x;
    }
    return -1;
}

void play(int score) {
    cout << score << endl;
}

int main() {
    int n = 0;
    cin >> n;
    for (int i = 0; i < n; i++) {
        int score = 0;
        cin >> score;
        play(score);
    }
    return 0;
}
