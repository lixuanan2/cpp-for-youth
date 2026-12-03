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
    string best = "";
    int most = 0;
    for (auto p : m) {
        if (p.second > most) {
            most = p.second;
            best = p.first;
        }
    }
    cout << best << " " << most << endl;
    return 0;
}
