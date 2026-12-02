#include <iostream>
#include <fstream>
using namespace std;

int main() {
    ofstream out("score.txt");
    out << 42 << endl;
    out.close();

    ifstream in("score.txt");
    int x = 0;
    in >> x;
    cout << x << endl;
    return 0;
}
