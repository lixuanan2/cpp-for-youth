// 第 5 关测试：口令密码
// 老师提供，学生不用改。编译运行这个文件，怎么运行见 guide.md。
// 它会用同一个文件夹里你写的 cipher.h。

#include "cipher.h"
#include "check.h"

int main() {
    {
        check_int(word_shift("abc", 0), 0, "word_shift：口令 abc 的第 0 个字母 a，移 0 个");
    }
    {
        check_int(word_shift("abc", 1), 1, "word_shift：口令 abc 的第 1 个字母 b，移 1 个");
    }
    {
        check_int(word_shift("abc", 3), 0, "word_shift：口令用完了从头再来，第 3 个又是 a");
    }
    {
        check_int(word_shift("key", 4), 4, "word_shift：口令 key，第 4 个是 e，移 4 个");
    }
    {
        check_int(word_shift("b", 10), 1, "word_shift：口令只有一个字母 b，第几个都移 1 个");
    }
    {
        check_text(encrypt_word("aaa", "abc"), "abc", "encrypt_word：aaa 用口令 abc，分别移 0、1、2 个，是 abc");
    }
    {
        check_text(encrypt_word("xyz", "bcd"), "yac", "encrypt_word：xyz 用口令 bcd，分别移 1、2、3 个，是 yac");
    }
    {
        check_text(encrypt_word("ni hao", "b"), "oj ibp", "encrypt_word：口令只有一个字母 b，和移 1 个一样");
    }
    {
        check_text(encrypt_word("a a a", "abc"), "a b c", "encrypt_word：空格不用掉口令的字母，a a a 是 a b c");
    }
    {
        check_text(encrypt_word("Hi there", "ab"), "Hi uhfrf", "encrypt_word：大写字母、空格不移，也不用掉口令的字母");
    }
    {
        check_text(encrypt_word("bao zang mai zai da shu xia mian", "mima"), "nia zmvs mmq lau lm stc jim uuaz", "encrypt_word：整句用口令 mima");
    }
    {
        check_text(decrypt_word("abc", "abc"), "aaa", "decrypt_word：abc 用口令 abc 解回来，是 aaa");
    }
    {
        check_text(decrypt_word("yac", "bcd"), "xyz", "decrypt_word：yac 用口令 bcd 解回来，是 xyz");
    }
    {
        check_text(decrypt_word("a b c", "abc"), "a a a", "decrypt_word：空格不用掉口令的字母，a b c 解回 a a a");
    }
    {
        check_text(decrypt_word(encrypt_word("fang xue hou zai cao chang jian", "mima"), "mima"), "fang xue hou zai cao chang jian", "decrypt_word：先用口令加密再解密，变回原来那句");
    }
    cout << "[注意] 下面查口令是空的。程序在这里停了、没打出“通过 几 / 几”，就是 encrypt_word 或 decrypt_word 没先查口令是不是空的（空口令时 % 后面是 0）。" << endl;
    {
        check_text(encrypt_word("abc", ""), "abc", "encrypt_word：口令是空的，原样交回");
    }
    {
        check_text(decrypt_word("abc", ""), "abc", "decrypt_word：口令是空的，原样交回");
    }
    return check_summary();
}
