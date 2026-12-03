// 【存钱罐】
// 写一张存钱罐的图纸 Piggy：造的时候里面 0 元；put(n) 存 n 元；
// take(n) 取 n 元，钱够才取，交回 true；不够就不取，交回 false。
// 第一行输入几条命令，下面每行一条：put 10 或 take 3。
// 取不到就输出 Not enough, only 几，做完输出 Left 几。
// 例如输入（每个一行）：4、put 10、take 3、take 20、put 5
// 应该输出：
//   Not enough, only 7
//   Left 12
// ↓ 从这里开始写

#include <iostream>
#include <string>
using namespace std;

class Piggy {
public:
    int money;
    Piggy() {
        money = 0;
    }
    void put(int n) {
        money += n;
    }
    bool take(int n) {
        money -= n;
        return true;
    }
};

int main() {
    Piggy p;
    int k = 0;
    cin >> k;
    for (int i = 0; i < k; i++) {
        string op;
        int n = 0;
        cin >> op >> n;
        if (op == "put") {
            p.put(n);
        } else {
            if (!p.take(n)) {
                cout << "Not enough, only " << p.money << endl;
            }
        }
    }
    cout << "Left " << p.money << endl;
    return 0;
}
