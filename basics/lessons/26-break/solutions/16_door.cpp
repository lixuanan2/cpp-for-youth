#include <iostream>
using namespace std;

int main() {
    int p = 0;
    cin >> p;
    bool open = false;
    for (int i = 1; i <= 3; i++) {
        int x = 0;
        cin >> x;
        if (x == p) {
            open = true;
            break;
        }
    }
    if (open) {
        cout << "Open" << endl;
    } else {
        cout << "Locked" << endl;
    }
    return 0;
}
