#include <iostream>
#include <fstream>
using namespace std;

void save(int x) {
    ofstream out("score.txt");
    out << x << endl;
    out.close();
}

int load() {
    ifstream in("score.txt");
    int x = 0;
    if (in >> x) {
        return x;
    }
    return -1;
}

int main() {
    cout << "run 1: " << load() << endl;
    save(42);
    cout << "run 2: " << load() << endl;
    save(50);
    cout << "run 3: " << load() << endl;
    return 0;
}
