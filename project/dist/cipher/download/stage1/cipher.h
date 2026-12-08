// 密码小队 —— 第 1 关：字母和数字
// 你只改最下面“第 1 关：你来写”里的函数。
// 函数名和参数不能改：老师的测试按这些名字检查。
// 写完保存，运行 test_stage1.cpp 检查；全部通过再运行 play.cpp 玩。
// 这个文件没有 main，不要单独编译它；要编译运行的是 test_stage1.cpp。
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


// ===== 第 1 关：你来写 =====
// 把下面函数里的 return 换成你的代码。现在的 return 只是占位，测试会不通过。

int letter_pos(char ch) {
    // 给它：一个字符 ch
    // 还给你：ch 是第几个小写字母（a 是 0，b 是 1，……，z 是 25）；不是小写字母，就还 -1
    // 提示：ch 在 'a' 到 'z' 之间，ch - 'a' 就是第几个（第 15 课）
    // 例子：letter_pos('c') 还 2
    //       letter_pos('z') 还 25
    //       letter_pos(' ') 还 -1（空格不是字母）
    //       letter_pos('A') 还 -1（只认小写字母）
    return -1;
}


char letter_at(int p) {
    // 给它：一个整数 p，可以比 25 大，也可以是负数
    // 还给你：第 p 个小写字母，转圈算：26 又是 a，27 是 b；-1 往回退一个，是 z
    // 提示：p % 26 在 -25 到 25 之间：小于 0 就再加 26。char('a' + 2) 是 'c'
    // 例子：letter_at(2) 还 'c'
    //       letter_at(27) 还 'b'（转了一圈）
    //       letter_at(-1) 还 'z'（往回退一个）
    return 'a';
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
    return ch;
}
