#include <iostream>
using namespace std;

int main() {
    int total = 0;
    while (true) {
        int x = 0;
        cin >> x;
        if (x == 0) {
            break;
        }
        total += x;
    }
    cout << total << endl;
    return 0;
}
