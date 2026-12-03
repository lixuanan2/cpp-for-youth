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
    string play() {
        if (food > 0) {
            food -= 1;
            return name + " had fun";
        }
        return name + " is too hungry to play";
    }
};

int main() {
    Pet a("Mimi");
    a.eat(1);
    cout << a.play() << endl;
    cout << a.play() << endl;
    return 0;
}
