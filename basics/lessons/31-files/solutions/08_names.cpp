#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main() {
    ofstream out("names.txt");
    out << "Tom Lee" << endl << "Ann" << endl;
    out.close();

    ifstream in("names.txt");
    string line;
    while (getline(in, line)) {
        cout << line << endl;
    }
    return 0;
}
