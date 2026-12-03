// 【toString 换成星星】
// 把 toString 改成：名字、一个空格，再加 food 个星。
// food 是 3 就交回 Mimi ***。
// 运行后应该输出（每个一行）：Mimi 、Mimi ***
// 提示：和加数一样，每转一圈多一颗星。
// ↓ 在下面这段程序上改

#include <iostream>
#include <string>
using namespace std;

class Pet {
private:
    string name;
    int food;
public:
    Pet(string n) {
        name = n;
        food = 0;
    }
    string getName() {
        return name;
    }
    int getFood() {
        return food;
    }
    void setFood(int n) {
        if (n >= 0 && n <= 10) {
            food = n;
        }
    }
    void eat(int n) {
        setFood(food + n);
    }
    string toString() {
        if (food == 0) {
            return name + " (hungry)";
        }
        if (food == 10) {
            return name + " (full)";
        }
        return name + " (fed)";
    }
};

int main() {
    Pet a("Mimi");
    cout << a.toString() << endl;
    a.eat(3);
    cout << a.toString() << endl;
    a.eat(7);
    cout << a.toString() << endl;
    return 0;
}
