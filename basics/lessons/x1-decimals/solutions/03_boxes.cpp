#include <iostream>
#include <cmath>
using namespace std;

int main() {
    int n = 0, k = 0;
    cin >> n >> k;
    int boxes = ceil(n * 1.0 / k);
    int left = boxes * k - n;
    cout << boxes << endl;
    cout << left << endl;
    return 0;
}
