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
    void setFood(int n) {
        if (n >= 0 && n <= 10) {
            food = n;
        }
    }
    int getFood() {
        return food;
    }
};

int main() {
    Pet a("Mimi");
    a.setFood(5);
    a.setFood(-3);
    a.setFood(12);
    cout << a.getFood() << endl;
    return 0;
}
