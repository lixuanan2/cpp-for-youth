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
    a.eat(3);
    a.eat(2);
    cout << a.food << endl;
    return 0;
}
