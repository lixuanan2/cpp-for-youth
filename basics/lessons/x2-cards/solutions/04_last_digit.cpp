#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

bool smaller_digit(int a, int b) {
    if (a % 10 != b % 10) {
        return a % 10 < b % 10;
    }
    return a < b;
}

int main() {
    int n = 0;
    cin >> n;
    vector<int> v;
    for (int i = 0; i < n; i++) {
        int x = 0;
        cin >> x;
        v.push_back(x);
    }
    sort(v.begin(), v.end(), smaller_digit);
    for (int i = 0; i < n; i++) {
        cout << v[i] << " ";
    }
    cout << endl;
    return 0;
}
