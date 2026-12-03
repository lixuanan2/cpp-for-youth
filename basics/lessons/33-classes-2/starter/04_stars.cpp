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
