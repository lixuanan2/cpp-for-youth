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
    Pet b("Qiuqiu");
    for (int i = 0; i < 3; i++) {
        int x, y;
        cin >> x >> y;
        a.eat(x);
        b.eat(y);
    }
    if (a.food > b.food) {
        cout << a.name << " is fuller" << endl;
    } else if (b.food > a.food) {
        cout << b.name << " is fuller" << endl;
    } else {
        cout << "Same" << endl;
    }
    return 0;
}
