#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    vector<int> v;
    int x = 0;
    cin >> x;
    while (x != 0) {
        v.push_back(x);
        cin >> x;
    }
    sort(v.begin(), v.end());
    int n = v.size();
    int best = v[1] - v[0];
    for (int i = 2; i < n; i++) {
        if (v[i] - v[i - 1] < best) {
            best = v[i] - v[i - 1];
        }
    }
    cout << best << endl;
    return 0;
}
