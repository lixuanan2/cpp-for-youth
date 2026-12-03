// 【图书馆的书】
// 写图纸 Book，书名和借没借出都放进 private。
// borrow() 借出、giveBack() 还回来，做不成就交回 false，
//   外面再输出 书名 is already out 或 书名 is already in。
// getTitle() 交出书名，toString() 交回 Holes: out 或 Holes: in。
//   做完一本一本输出 toString。
// 例如输入（每个一行）：3、Holes、Wonder、Matilda、3、borrow Holes、borrow Holes、return Matilda
// 应该输出（一共 5 行，这里用 / 隔开）：
//   Holes is already out / Matilda is already in / Holes: out
//   Wonder: in / Matilda: in
// ↓ 从这里开始写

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
        return true;
    }
    bool giveBack() {
        return true;
    }
    string toString() {
        return title;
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
