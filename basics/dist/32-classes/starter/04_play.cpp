// 【加一个 play】
// 在图纸里加成员函数 string play()：
//   吃过东西（food 大于 0）就少一份，交回 Mimi had fun；
// 没吃过就交回 Mimi is too hungry to play。main 里吃 1 份，
//   再输出两次 play 交回的话。
// 运行后应该输出：
//   Mimi had fun
//   Mimi is too hungry to play
// 提示：成员函数交回一句话，外面 cout。
// ↓ 在下面这段程序上改

#include <iostream>
#include <string>
using namespace std;

class Pet {
public:
    string name;
    int food;
    Pet(string n) {
        name = n;
        food = 0;
    }
    void eat(int n) {
        food += n;
    }
};

int main() {
    Pet a("Mimi");
    a.eat(1);
    cout << a.food << endl;
    return 0;
}
