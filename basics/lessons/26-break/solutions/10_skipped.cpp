#include <iostream>
using namespace std;

int main() {
    int total = 0, skipped = 0;
    while (true) {
        int x = 0;
        cin >> x;
        if (x == 0) {
            break;
        }
        if (x < 0) {
            skipped++;
            continue;
        }
        total += x;
    }
    cout << total << endl;
    cout << skipped << endl;
    return 0;
}
