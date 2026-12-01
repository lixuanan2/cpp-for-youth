#include <iostream>
#include <fstream>
using namespace std;

int main() {
    ofstream out("nums.txt");
    out << 5 << endl << 4 << endl << 7 << endl;
    out.close();

    ifstream in("nums.txt");
    int x = 0, total = 0;
    while (in >> x) {
        total += x;
    }
    cout << total << endl;
    return 0;
}
