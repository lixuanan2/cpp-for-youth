#include <iostream>
#include <string>
#include <map>
using namespace std;

int main() {
    int n = 0;
    cin >> n;
    map<string, int> m;
    for (int i = 0; i < n; i++) {
        string w;
        cin >> w;
        m[w]++;
    }
    for (auto p : m) {
        cout << p.first << " " << p.second << endl;
    }
    return 0;
}
