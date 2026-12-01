#include <iostream>
#include <fstream>
using namespace std;

int main() {
    int a = 0, b = 0;
    cin >> a >> b;

    ofstream out("score.txt");
    out << a << " " << b << endl;
    out.close();

    ifstream in("score.txt");
    int x = 0, y = 0;
    in >> x >> y;
    cout << x << " " << y << endl;
    return 0;
}
