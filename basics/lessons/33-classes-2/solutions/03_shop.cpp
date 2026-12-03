#include <iostream>
#include <string>
#include <vector>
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
    vector<Pet> pets;
    pets.push_back(Pet("Mimi"));
    pets.push_back(Pet("Qiuqiu"));
    pets.push_back(Pet("Doudou"));
    int m = pets.size();
    int k = 0;
    cin >> k;
    for (int i = 0; i < k; i++) {
        string name;
        int n = 0;
        cin >> name >> n;
        for (int j = 0; j < m; j++) {
            if (pets[j].getName() == name) {
                pets[j].eat(n);
            }
        }
    }
    for (int j = 0; j < m; j++) {
        cout << pets[j].toString() << endl;
    }
    return 0;
}
