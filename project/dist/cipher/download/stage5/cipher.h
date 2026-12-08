// 密码小队 —— 第 5 关：口令密码
// 你只改最下面“第 5 关：你来写”里的函数。
// 函数名和参数不能改：老师的测试按这些名字检查。
// 写完保存，运行 test_stage5.cpp 检查；全部通过再运行 play.cpp 玩。
// 这个文件没有 main，不要单独编译它；要编译运行的是 test_stage5.cpp。
//
// 字母从 0 数，一共 26 个：
//
//      a  b  c  d  e  f  g  h  i  j  k  l  m
//      0  1  2  3  4  5  6  7  8  9 10 11 12
//      n  o  p  q  r  s  t  u  v  w  x  y  z
//     13 14 15 16 17 18 19 20 21 22 23 24 25
//
// 钥匙 k = 3：每个字母往后移 3 个，过了 z 从 a 接着数。
//
//     原来：a b c d e … w x y z
//     变成：d e f g h … z a b c
//
// 只移小写字母 a 到 z；空格、标点、数字、大写字母原样不动。例如 "ni hao" 用钥匙 1 加密，是 "oj ibp"。

#include <string>
using namespace std;


// ===== 老师写好的，不用改 =====
// 每个字母的分数（第 3 关用）：拼音里越常见，分越高。WEIGHTS[p] 是第 p 个字母的分数
// const：这张表老师写好了，不会变，你不用改
const int WEIGHTS[26] = {9, 5, 4, 6, 8, 3, 6, 7, 9, 4, 3, 5, 6, 8, 8, 3, 3, 5, 6, 6, 7, 0, 4, 5, 6, 5};

// 破解报告（第 4 关用）：一张卡片装三样
struct Report {
    int key;        // 猜的钥匙
    string plain;   // 用这把钥匙解出来的话
    int score;      // 这句话得几分
};


// ===== 老师写好的：前几关的参考答案，不用改 =====

int letter_pos(char ch) {
    // 给它：一个字符 ch
    // 还给你：ch 是第几个小写字母（a 是 0，b 是 1，……，z 是 25）；不是小写字母，就还 -1
    // 提示：ch 在 'a' 到 'z' 之间，ch - 'a' 就是第几个（第 15 课）
    // 例子：letter_pos('c') 还 2
    //       letter_pos('z') 还 25
    //       letter_pos(' ') 还 -1（空格不是字母）
    //       letter_pos('A') 还 -1（只认小写字母）
    if (ch >= 'a' && ch <= 'z') {
        return ch - 'a';
    }
    return -1;
}


char letter_at(int p) {
    // 给它：一个整数 p，可以比 25 大，也可以是负数
    // 还给你：第 p 个小写字母，转圈算：26 又是 a，27 是 b；-1 往回退一个，是 z
    // 提示：p % 26 在 -25 到 25 之间：小于 0 就再加 26。char('a' + 2) 是 'c'
    // 例子：letter_at(2) 还 'c'
    //       letter_at(27) 还 'b'（转了一圈）
    //       letter_at(-1) 还 'z'（往回退一个）
    int q = p % 26;
    if (q < 0) {
        q = q + 26;
    }
    return char('a' + q);
}


char shift_letter(char ch, int k) {
    // 给它：一个字符 ch，钥匙 k（整数，可以是负数）
    // 还给你：ch 往后移 k 个以后的字母（k 是负数就往前移），过了 z 从 a 接着数
    // ch 不是小写字母（空格、标点、数字、大写字母），原样交回
    // 提示：用上面写好的 letter_pos 和 letter_at
    // 例子：shift_letter('a', 3) 还 'd'
    //       shift_letter('x', 3) 还 'a'（过了 z 从 a 接着数）
    //       shift_letter('d', -3) 还 'a'（往前移）
    //       shift_letter('!', 5) 还 '!'（不是字母，不移）
    int p = letter_pos(ch);
    if (p == -1) {
        return ch;
    }
    return letter_at(p + k);
}


string encrypt(string text, int k) {
    // 给它：一句话 text，钥匙 k
    // 还给你：text 里每个小写字母都往后移 k 个以后的新句子；空格、标点、数字、大写字母都留着
    // 提示：交进来的 text 是一份副本。用 for 把每一格换成 shift_letter 移好的字母：text[i] = shift_letter(text[i], k)，最后交回 text
    // 例子：encrypt("abc", 1) 还 "bcd"
    //       encrypt("ni hao", 1) 还 "oj ibp"（空格留着）
    //       encrypt("xyz", 3) 还 "abc"
    int n = text.size();
    for (int i = 0; i < n; i++) {
        text[i] = shift_letter(text[i], k);
    }
    return text;
}


string decrypt(string text, int k) {
    // 给它：加密过的一句话 text，钥匙 k
    // 还给你：每个小写字母往回移 k 个，变回原来的话
    // 提示：往回移 k 个，就是往后移 -k 个。想一想，能不能直接用你的 encrypt
    // 例子：decrypt("bcd", 1) 还 "abc"
    //       decrypt("oj ibp", 1) 还 "ni hao"
    //       decrypt("abc", 3) 还 "xyz"
    return encrypt(text, -k);
}


int count_letters(string text) {
    // 给它：一句话 text
    // 还给你：里面有几个小写字母（空格、标点、数字、大写字母都不算）
    // 例子：count_letters("ni hao") 还 5
    //       count_letters("123 go") 还 2
    //       count_letters("") 还 0
    int n = 0;
    int len = text.size();
    for (int i = 0; i < len; i++) {
        if (letter_pos(text[i]) != -1) {
            n++;
        }
    }
    return n;
}


int score(string text) {
    // 给它：一句话 text
    // 还给你：每个小写字母的分数加起来。第 p 个字母的分数是 WEIGHTS[p]；不是小写字母，不得分
    // 例子：score("a") 还 9
    //       score("ai") 还 18（9 + 9）
    //       score("ni hao") 还 41（8 + 9 + 7 + 9 + 8）
    int total = 0;
    int len = text.size();
    for (int i = 0; i < len; i++) {
        int p = letter_pos(text[i]);
        if (p != -1) {
            total = total + WEIGHTS[p];
        }
    }
    return total;
}


int best_key(string text) {
    // 给它：加密过的一句话 text（不知道钥匙）
    // 还给你：最可能的钥匙（0 到 25）：用哪把钥匙 decrypt 出来，score 最高，就是哪把
    // 一样高分的，留最小的那把
    // 提示：像第 10 课找最大值：先让 best 是 0，钥匙 1 到 25 都试，解出来的分比 best 解出来的高，就换成这把
    // 例子：best_key("zr phq plqj wldq tx jrqj bxdq zdq") 还 3
    //       best_key("ni hao") 还 0（没加密，钥匙 0 解出来分最高）
    //       best_key("123 !") 还 0（没有字母，每把钥匙一样高分，留最小的）
    int best = 0;
    for (int k = 1; k < 26; k++) {
        if (score(decrypt(text, k)) > score(decrypt(text, best))) {
            best = k;
        }
    }
    return best;
}


Report make_report(string text, int k) {
    // 给它：加密过的一句话 text，钥匙 k
    // 还给你：用钥匙 k 解开的破解报告，一张 Report：key 是 k，plain 是解出来的话，score 是这句话的分数
    // 提示：Report r; 造一张空的，r.key = k; 这样一样一样填好，最后 return r;（补页第 2 节）
    // 例子：make_report("dbc", 1) 还一张 Report：key 是 1，plain 是 "cab"，score 是 18
    //       make_report("ni hao", 0) 还一张 Report：key 是 0，plain 是 "ni hao"，score 是 41
    Report r;
    r.key = k;
    r.plain = decrypt(text, k);
    r.score = score(r.plain);
    return r;
}


Report better(Report a, Report b) {
    // 给它：两张破解报告 a、b
    // 还给你：分数高的那一张（整张 Report）；一样高，交回前一张 a
    // 例子：better(make_report("bj", 0), make_report("bj", 1)) 还后一张（它解出 "ai"，18 分；前一张 "bj" 只有 9 分）
    if (b.score > a.score) {
        return b;
    }
    return a;
}


Report crack(string text) {
    // 给它：加密过的一句话 text
    // 还给你：最好的那张破解报告：26 把钥匙里，解出来分最高的那一张；一样高分，留钥匙小的
    // 提示：先拿钥匙 0 的报告当最好的，再把钥匙 1 到 25 的报告一张一张交给 better 和它比，交回来的用 = 接住（补页第 3 节）
    // 例子：crack("zr phq plqj wldq tx jrqj bxdq zdq") 还一张 Report：key 是 3，plain 是 "wo men ming tian qu gong yuan wan"，score 是 184
    Report best = make_report(text, 0);
    for (int k = 1; k < 26; k++) {
        best = better(best, make_report(text, k));
    }
    return best;
}


// ===== 第 5 关：你来写 =====
// 把下面函数里的 return 换成你的代码。现在的 return 只是占位，测试会不通过。

int word_shift(string word, int n) {
    // 给它：口令 word（小写字母，至少一个），一句话里的第几个字母 n（从 0 数）
    // 还给你：第 n 个字母要移几个：用口令的哪个字母，就移它的 letter_pos 个（a 移 0，b 移 1……）
    // 口令用完了从头再来：口令 "abc"，第 3 个字母又用 a，第 4 个用 b
    // 例子：word_shift("abc", 1) 还 1
    //       word_shift("abc", 3) 还 0（口令用完了，又是 a）
    //       word_shift("key", 4) 还 4（第 4 个用 e）
    return 0;
}


string encrypt_word(string text, string word) {
    // 给它：一句话 text，口令 word
    // 还给你：用口令加密以后的话：第 1 个字母按 word_shift(word, 0) 移，第 2 个字母按 word_shift(word, 1) 移……
    // 空格、标点、数字、大写字母不移，也不用掉口令的字母
    // 口令是空的（""），原样交回：不然 % 后面是 0，程序会当场停下
    // 提示：另用一个变量 j 记“用到口令的第几个了”，每移一个字母，j 加 1
    // 例子：encrypt_word("aaa", "abc") 还 "abc"
    //       encrypt_word("xyz", "bcd") 还 "yac"
    //       encrypt_word("Hi there", "ab") 还 "Hi uhfrf"（H 和空格不移，也不用掉口令的字母）
    return text;
}


string decrypt_word(string text, string word) {
    // 给它：用口令加密过的话 text，口令 word
    // 还给你：解开以后的话：每个字母按口令往回移
    // 空格这些照样不移、不用掉口令的字母；口令是空的，原样交回
    // 例子：decrypt_word("abc", "abc") 还 "aaa"
    //       decrypt_word("yac", "bcd") 还 "xyz"
    return text;
}
