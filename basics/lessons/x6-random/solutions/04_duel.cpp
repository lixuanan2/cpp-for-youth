#include <iostream>
using namespace std;

int main() {
    int n = 0;
    cin >> n;
    int a = 0, b = 0;
    for (int i = 0; i < n; i++) {
        int x = 0, y = 0;
        cin >> x >> y;
        if (x > y) {
            a++;
        } else if (y > x) {
            b++;
        }
    }
    cout << "A " << a << ", B " << b << endl;
    return 0;
}
