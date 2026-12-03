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
};

int main() {
    Pet a("Mimi");
    cout << a.name << " " << a.food << endl;
    return 0;
}
