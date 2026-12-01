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
    cout << load() << endl;
    save(42);
    cout << load() << endl;
    return 0;
}
