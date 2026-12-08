// 第 3 关测试：给一句话打分
// 老师提供，学生不用改。编译运行这个文件，怎么运行见 guide.md。
// 它会用同一个文件夹里你写的 cipher.h。

#include "cipher.h"
#include "check.h"

int main() {
    {
        check_int(count_letters("ni hao"), 5, "count_letters：ni hao 有 5 个字母（空格不算）");
    }
    {
        check_int(count_letters(""), 0, "count_letters：空的一句话，0 个字母");
    }
    {
        check_int(count_letters("a b c!"), 3, "count_letters：a b c! 有 3 个字母");
    }
    {
        check_int(count_letters("ABC"), 0, "count_letters：大写字母不算，ABC 是 0 个");
    }
    {
        check_int(count_letters("123 go"), 2, "count_letters：123 go 有 2 个字母");
    }
    {
        check_int(score("a"), 9, "score：a 得 9 分");
    }
    {
        check_int(score("v"), 0, "score：v 得 0 分");
    }
    {
        check_int(score("ai"), 18, "score：ai 是 9 + 9 = 18 分");
    }
    {
        check_int(score("a a"), 18, "score：空格不得分，a a 还是 18 分");
    }
    {
        check_int(score("ni hao"), 41, "score：ni hao 是 8 + 9 + 7 + 9 + 8 = 41 分");
    }
    {
        check_int(score("!? 12"), 0, "score：没有字母，0 分");
    }
    {
        check_int(score("Ab"), 5, "score：大写字母不得分，Ab 只算 b，5 分");
    }
    {
        check_int(best_key(encrypt("wo men ming tian qu gong yuan wan", 3)), 3, "best_key：用 3 加密的整句，猜出钥匙 3");
    }
    {
        check_int(best_key(encrypt("bao zang mai zai da shu xia mian", 7)), 7, "best_key：用 7 加密的整句，猜出钥匙 7");
    }
    {
        check_int(best_key(encrypt("fang xue hou zai cao chang jian", 25)), 25, "best_key：用 25 加密的整句，猜出钥匙 25（最后一把钥匙也要试）");
    }
    {
        check_int(best_key("wo men ming tian qu gong yuan wan"), 0, "best_key：没加密的话，钥匙是 0");
    }
    {
        check_int(best_key("123 !"), 0, "best_key：没有字母，每把钥匙一样高分，留最小的 0");
    }
    return check_summary();
}
