#include <iostream>
#include <fstream>
using namespace std;

int main() {
    ofstream out("score.txt");
    out << 42 << endl;
    out.close();
    return 0;
}
