#include <iostream>
using namespace std;

int main() {
    int n = 0;
    cin >> n;
    int a[100] = {};
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    int x = 0;
    cin >> x;
    int pos = -1;
    int looked = 0;
    for (int i = 0; i < n; i++) {
        looked++;
        if (a[i] == x) {
            pos = i;
            break;
        }
    }
    cout << pos << endl;
    cout << looked << endl;
    return 0;
}
