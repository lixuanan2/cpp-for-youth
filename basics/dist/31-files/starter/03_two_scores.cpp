// 【两个人的分数】
// 输入两个整数分数，写进 score.txt。关上以后，再从文件里读出来，
//   一行输出，中间空一格。
// 例如输入：80 95
// 应该输出：80 95
// 提示：写两个数，中间要隔开。
// ↓ 在下面这段程序上改

#include <iostream>
#include <fstream>
using namespace std;

int main() {
    ofstream out("score.txt");
    out << 42 << endl;
    out.close();

    ifstream in("score.txt");
    int x = 0;
    in >> x;
    cout << x << endl;
    return 0;
}
