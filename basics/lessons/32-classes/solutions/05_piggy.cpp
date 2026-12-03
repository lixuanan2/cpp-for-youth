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
        if (n <= money) {
            money -= n;
            return true;
        }
        return false;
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
