#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Book {
private:
    string title;
    bool out;
public:
    Book(string t) {
        title = t;
        out = false;
    }
    string getTitle() {
        return title;
    }
    bool borrow() {
        if (out) {
            return false;
        }
        out = true;
        return true;
    }
    bool giveBack() {
        if (!out) {
            return false;
        }
        out = false;
        return true;
    }
    string toString() {
        if (out) {
            return title + ": out";
        }
        return title + ": in";
    }
};

int main() {
    vector<Book> books;
    int n = 0;
    cin >> n;
    for (int i = 0; i < n; i++) {
        string t;
        cin >> t;
        books.push_back(Book(t));
    }
    int k = 0;
    cin >> k;
    for (int i = 0; i < k; i++) {
        string op, t;
        cin >> op >> t;
        for (int j = 0; j < n; j++) {
            if (books[j].getTitle() == t) {
                if (op == "borrow") {
                    if (!books[j].borrow()) {
                        cout << t << " is already out" << endl;
                    }
                } else {
                    if (!books[j].giveBack()) {
                        cout << t << " is already in" << endl;
                    }
                }
            }
        }
    }
    for (int j = 0; j < n; j++) {
        cout << books[j].toString() << endl;
    }
    return 0;
}
