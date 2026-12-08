// 密码小队 —— 老师的文字版前端（第 @STAGE@ 关）。学生不用改，也不用看懂。
// 先运行 test_stage@STAGE@.cpp，全部通过以后再编译运行这个文件。关卡越往后，这里能玩的就越多：
//   第 1 关：看密码转盘（shift_letter）            第 2 关：加密、解密一句话（encrypt、decrypt）
//   第 3 关：破解老师的密信，列出 26 把钥匙的分数    第 4 关：破解时给出破解报告（crack）
//   第 5 关：用口令加密、解密，打开最后一封信
// 怎么用：看菜单输入数字再按回车，q 退出。

#define STAGE @STAGE@

#include <iostream>
#include <string>
#include "cipher.h"
#ifdef _WIN32
// 只用 Windows 的这一个函数，自己写一句声明，不 include <windows.h>：
// 新的 GCC 默认 C++17，windows.h 里的 byte 会和 std::byte 撞名，编译不过
extern "C" __declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int);
#endif

using namespace std;

#if STAGE >= 5
const string HINT = "先让 test_stage@STAGE@.cpp 全部通过。";
#endif

#if STAGE >= 3
// 老师的密信：前四封各用一把钥匙，钥匙不告诉学生；最后一封用了口令，口令藏在第 4 封里。
// 想换成自己的密信：用自己写好的 encrypt、encrypt_word 生成，再贴在这里
const int LETTER_COUNT = 5;
const string LETTERS[5] = {
    "kxdq blqj mld ux pl pd aldr gxl",
    "xtyr etly qlyr ifp klt nlz nslyr ut sp",
    "fc qo wuha tuc dcui mbc bio gcuh xy aoc tc fc",
    "gbp ovb fp mlun epu kl rvb spun zop epun epun",
    "dwam uq ao jma cxv pnbvt rb yhgk jh xbv ja"
};
#endif

bool ended = false;

string ask(string prompt) {
    cout << prompt;
    string s;
    if (!getline(cin, s)) {
        ended = true;
        return "q";
    }
    if (!s.empty() && s[s.size() - 1] == '\r') {
        s.erase(s.size() - 1);
    }
    return s;
}

// 把一串字读成整数；读不成交回 false
bool to_int(string s, int &out) {
    int i = 0, n = s.size(), sign = 1, v = 0;
    while (i < n && s[i] == ' ') i++;
    if (i < n && s[i] == '-') {
        sign = -1;
        i++;
    }
    int digits = 0;
    while (i < n && s[i] >= '0' && s[i] <= '9' && digits < 6) {
        v = v * 10 + (s[i] - '0');
        i++;
        digits++;
    }
    while (i < n && s[i] == ' ') i++;
    if (digits == 0 || i != n) return false;
    out = sign * v;
    return true;
}

bool ask_key(int &k) {
    while (true) {
        string s = ask("钥匙（一个整数，比如 3）：");
        if (s == "q" || ended) return false;
        if (to_int(s, k)) return true;
        cout << "要输入整数。" << endl;
    }
}

void wheel() {
    int k = 0;
    if (!ask_key(k)) return;
    string top = "", bottom = "";
    for (int p = 0; p < 26; p++) {
        top = top + letter_at(p) + " ";
        bottom = bottom + shift_letter(letter_at(p), k) + " ";
    }
    cout << "原来：" << top << endl;
    cout << "变成：" << bottom << endl;
}

#if STAGE >= 2
void lock(bool forward) {
    int k = 0;
    if (!ask_key(k)) return;
    string text = ask("一句话（小写拼音，比如 ni hao）：");
    if (forward) {
        cout << "加密以后：" << encrypt(text, k) << endl;
    } else {
        cout << "解密以后：" << decrypt(text, k) << endl;
    }
}
#endif

#if STAGE >= 3
void crack_one() {
    for (int i = 0; i < LETTER_COUNT; i++) {
        cout << "  第 " << i + 1 << " 封：" << LETTERS[i] << endl;
    }
    int i = 0;
    if (!to_int(ask("破解第几封："), i) || i < 1 || i > LETTER_COUNT) {
        cout << "没有这一封。" << endl;
        return;
    }
    string text = LETTERS[i - 1];
    if (i == LETTER_COUNT) {
#if STAGE >= 5
        cout << "这一封用的是口令，一把钥匙解不开。口令藏在第 4 封信里，用菜单 5 解。" << endl;
#else
        cout << "这一封用的是口令，一把钥匙解不开，到第 5 关再拆。" << endl;
#endif
        return;
    }
#if STAGE >= 4
    Report r = crack(text);
    cout << "破解报告：钥匙 " << r.key << "，" << r.score << " 分" << endl;
    cout << "  " << r.plain << endl;
#else
    int k = best_key(text);
    for (int t = 0; t < 26; t++) {
        string plain = decrypt(text, t);
        cout << "  钥匙 " << (t < 10 ? " " : "") << t << "  " << score(plain) << " 分  " << plain;
        if (t == k) cout << "  <- 分最高";
        cout << endl;
    }
    cout << "最像真话的：钥匙 " << k << endl;
#endif
}
#endif

#if STAGE >= 5
void word_lock() {
    string how = ask("1 用口令加密  2 用口令解密：");
    string typed = ask("口令（小写字母，比如 mima）：");
    // 只留字母，大写当小写：打成 "xing xing" 或 "XingXing"，用的都是 xingxing
    string word = "";
    for (int i = 0; i < (int)typed.size(); i++) {
        char ch = typed[i];
        if (ch >= 'A' && ch <= 'Z') {
            ch = char(ch - 'A' + 'a');
        }
        if ('a' <= ch && ch <= 'z') {
            word += ch;
        }
    }
    if (word != typed) {
        cout << "口令只算字母，用的是：" << word << endl;
    }
    string text = ask("一句话：");
    string got = "";
    if (how == "1") {
        got = encrypt_word(text, word);
        cout << "加密以后：" << got << endl;
    } else if (how == "2") {
        got = decrypt_word(text, word);
        cout << "解密以后：" << got << endl;
        if (text == LETTERS[LETTER_COUNT - 1] && got != text) {
            cout << "（这是老师的最后一封信，解出来像话吗？）" << endl;
        }
    } else {
        cout << "要输入 1 或 2。" << endl;
        return;
    }
    // 口令里有不是 a 的字母、句子里有字母，就该有字母变了
    bool moved = false;
    for (int i = 0; i < (int)word.size(); i++) {
        if (word[i] != 'a') {
            moved = true;
        }
    }
    bool letters = false;
    for (int i = 0; i < (int)text.size(); i++) {
        if (text[i] >= 'a' && text[i] <= 'z') {
            letters = true;
        }
    }
    if (moved && letters && got == text) {
        cout << "怎么一个字母都没变？" << HINT << endl;
    }
}
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);   // 让 Windows 控制台按 UTF-8 显示中文
#endif
    cout << "== 密码小队 ==（第 " << STAGE << " 关）" << endl;
    while (!ended) {
        cout << endl << "  1 看密码转盘" << endl;
#if STAGE >= 2
        cout << "  2 加密一句话" << endl << "  3 解密一句话" << endl;
#endif
#if STAGE >= 3
        cout << "  4 破解老师的密信" << endl;
#endif
#if STAGE >= 5
        cout << "  5 用口令加密、解密" << endl;
#endif
        cout << "  q 退出" << endl;
        string c = ask("选哪个：");
        if (c == "q" || ended) {
            cout << "再见！" << endl;
            return 0;
        }
        if (c == "1") {
            wheel();
#if STAGE >= 2
        } else if (c == "2") {
            lock(true);
        } else if (c == "3") {
            lock(false);
#endif
#if STAGE >= 3
        } else if (c == "4") {
            crack_one();
#endif
#if STAGE >= 5
        } else if (c == "5") {
            word_lock();
#endif
        } else {
            cout << "菜单里没有这一项。" << endl;
        }
    }
    return 0;
}
