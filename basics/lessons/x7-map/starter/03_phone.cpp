#include <iostream>
#include <string>
#include <map>
using namespace std;

int main() {
    int n = 0;
    cin >> n;
    map<string, string> book;
    for (int i = 0; i < n; i++) {
        string name, phone;
        cin >> name >> phone;
        book[name] = phone;
    }
    int k = 0;
    cin >> k;
    for (int i = 0; i < k; i++) {
        string name;
        cin >> name;
        if (book.count(name) == 1) {
            cout << book[name] << endl;
        } else {
            cout << "Not found" << endl;
        }
    }
    return 0;
}
