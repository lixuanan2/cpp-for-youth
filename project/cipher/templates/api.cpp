// 密码小队 —— 老师给网页版用的小程序（第 @STAGE@ 关）。学生不用改，也不用看懂。
// play_web.py 会运行它：网页上按一下，play_web.py 就发一行命令过来，它调用你写的函数，回一行结果。
// 只用这一关和前几关的函数，后面几关的函数还没写也能编译。
//
// 先编译它（编译好的 api 或 api.exe 要和 play_web.py 在同一个文件夹）：
//   Dev-C++：打开 api.cpp，按 F9（编译）。
//   命令行：g++ api.cpp -o api
//
// 命令一行一条，回答一行 JSON：
//   wheel 3                  转盘：每个字母移 3 个变成什么（letter_at、shift_letter）
//   pos c                    c 是第几个字母（letter_pos）
//   lock e 3 一句话           用钥匙 3 加密（e）或解密（d）一句话（第 2 关起）
//   crack 一句话              26 把钥匙都试，打分，挑最好的（第 3 关起），第 4 关起还有破解报告
//   word e .口令 一句话        用口令加密（e）或解密（d）（第 5 关起）；口令前面加一个点，口令是空的也不会认错
// 回答里 calls 是这一步调用了你的哪些函数、交回了什么。

#define STAGE @STAGE@

#include <iostream>
#include <string>
#include <vector>
#include "cipher.h"
using namespace std;

vector<string> calls;   // 这一步调用了你的哪些函数

string number(int n) {
    if (n < 0) {
        return "-" + number(-n);
    }
    if (n < 10) {
        return string(1, char('0' + n));
    }
    return number(n / 10) + string(1, char('0' + n % 10));
}

// 放进 JSON 的一段字：引号和反斜杠前面加 \，看不见的控制字符换成 ?，中文照原样
string text(string s) {
    string out = "\"";
    for (int k = 0; k < (int) s.size(); k++) {
        char c = s[k];
        if (c == '"' || c == '\\') {
            out += '\\';
            out += c;
        } else if (c >= 0 && c < 32) {
            out += '?';
        } else {
            out += c;
        }
    }
    return out + "\"";
}

string list(vector<string> v) {
    string out = "[";
    for (int k = 0; k < (int) v.size(); k++) {
        out += (k ? ", " : "") + v[k];
    }
    return out + "]";
}

// 网页右边怎么写一个值（照开发文档的写法）
string shown(string s) {
    return "\"" + s + "\"";
}

string shown(char c) {
    return string("'") + c + "'";
}

#if STAGE >= 4
string shown(Report r) {
    return "{key: " + number(r.key) + ", plain: " + shown(r.plain) + ", score: " + number(r.score) + "}";
}

string report(Report r) {
    return "{\"key\": " + number(r.key) + ", \"plain\": " + text(r.plain) + ", \"score\": " + number(r.score) + "}";
}
#endif

void told(string what) {
    calls.push_back(text(what));
}

// 一行里剩下的字：命令后面的那一个空格不算
string rest_of_line() {
    string rest;
    getline(cin, rest);
    if (rest.size() > 0 && rest[rest.size() - 1] == '\r') {
        rest = rest.substr(0, rest.size() - 1);
    }
    if (rest.size() > 0 && rest[0] == ' ') {
        rest = rest.substr(1);
    }
    return rest;
}

string wheel(int k) {
    vector<string> top, bottom;
    for (int p = 0; p < 26; p++) {
        char ch = letter_at(p);
        told("letter_at(" + number(p) + ") 交回 " + shown(ch));
        char to = shift_letter(ch, k);
        told("shift_letter(" + shown(ch) + ", " + number(k) + ") 交回 " + shown(to));
        top.push_back(text(string(1, ch)));
        bottom.push_back(text(string(1, to)));
    }
    return "{\"k\": " + number(k) + ", \"top\": " + list(top) + ", \"bottom\": " + list(bottom);
}

#if STAGE >= 3
string crack_text(string s) {
    vector<string> rows;
    for (int k = 0; k < 26; k++) {
        string plain = decrypt(s, k);
        told("decrypt(" + shown(s) + ", " + number(k) + ") 交回 " + shown(plain));
        int got = score(plain);
        told("score(" + shown(plain) + ") 交回 " + number(got));
        rows.push_back("{\"key\": " + number(k) + ", \"plain\": " + text(plain) + ", \"score\": " + number(got) + "}");
    }
    int count = count_letters(s);
    told("count_letters(" + shown(s) + ") 交回 " + number(count));
    int best = best_key(s);
    told("best_key(" + shown(s) + ") 交回 " + number(best));
    string out = "{\"rows\": " + list(rows) + ", \"count\": " + number(count) + ", \"best\": " + number(best);
#if STAGE >= 4
    Report r = crack(s);
    told("crack(" + shown(s) + ") 交回 " + shown(r));
    out += ", \"report\": " + report(r);
#endif
    return out;
}
#endif

string answer(string command) {
    if (command == "wheel") {
        int k = 3;
        cin >> k;
        rest_of_line();
        return wheel(k);
    }
    if (command == "pos") {
        string rest = rest_of_line();
        char ch = rest.size() > 0 ? rest[0] : 'a';
        int got = letter_pos(ch);
        told("letter_pos(" + shown(ch) + ") 交回 " + number(got));
        return "{\"ch\": " + text(string(1, ch)) + ", \"pos\": " + number(got);
    }
#if STAGE >= 2
    if (command == "lock") {
        string how;
        int k = 3;
        cin >> how >> k;
        string s = rest_of_line();
        string got;
        if (how == "e") {
            got = encrypt(s, k);
            told("encrypt(" + shown(s) + ", " + number(k) + ") 交回 " + shown(got));
        } else {
            got = decrypt(s, k);
            told("decrypt(" + shown(s) + ", " + number(k) + ") 交回 " + shown(got));
        }
        return "{\"result\": " + text(got);
    }
#endif
#if STAGE >= 3
    if (command == "crack") {
        return crack_text(rest_of_line());
    }
#endif
#if STAGE >= 5
    if (command == "word") {
        string how, word;
        cin >> how >> word;
        word = word.size() > 0 ? word.substr(1) : "";   // 去掉前面的点
        string s = rest_of_line();
        string got;
        if (how == "e") {
            got = encrypt_word(s, word);
            told("encrypt_word(" + shown(s) + ", " + shown(word) + ") 交回 " + shown(got));
        } else {
            got = decrypt_word(s, word);
            told("decrypt_word(" + shown(s) + ", " + shown(word) + ") 交回 " + shown(got));
        }
        return "{\"result\": " + text(got);
    }
#endif
    rest_of_line();
    return "{\"locked\": true";
}

int main() {
    string command;
    while (cin >> command) {
        calls.clear();
        string got = answer(command);
        cout << got << ", \"calls\": " << list(calls) << "}" << endl;
    }
    return 0;
}
