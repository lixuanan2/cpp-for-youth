#include <iostream>
using namespace std;

int main() {
    int total = 0, count = 0;
    while (true) {
        int x = 0;
        cin >> x;
        total += x;
        count++;
        if (total >= 100) {
            break;
        }
    }
    cout << count << endl;
    return 0;
}
