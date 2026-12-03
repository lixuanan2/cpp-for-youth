#include <iostream>
using namespace std;

int main() {
    int me = 0, pc = 0;
    cin >> me >> pc;
    if (me == pc) {
        cout << "Draw" << endl;
    } else if ((me + 1) % 3 == pc) {
        cout << "You win" << endl;
    } else {
        cout << "You lose" << endl;
    }
    return 0;
}
