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
        string s = name + " ";
        for (int i = 0; i < food; i++) {
            s = s + "*";
        }
        return s;
    }
};

int main() {
    Pet a("Mimi");
    cout << a.toString() << endl;
    a.eat(3);
    cout << a.toString() << endl;
    return 0;
}
