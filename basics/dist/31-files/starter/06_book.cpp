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
    int x = load();
    if (x == -1) {
        cout << "No score yet" << endl;
    } else {
        cout << "Last time: " << x << endl;
    }
    cout << "New score?" << endl;
    cin >> x;
    save(x);
    return 0;
}
