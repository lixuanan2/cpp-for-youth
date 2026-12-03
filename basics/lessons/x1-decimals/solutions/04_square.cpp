#include <iostream>
#include <cmath>
using namespace std;

int main() {
    int n = 0;
    cin >> n;
    int side = sqrt(n);
    cout << side << endl;
    cout << n - side * side << endl;
    return 0;
}
