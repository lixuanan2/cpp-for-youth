// 第 2 关测试：整句加密、解密
// 老师提供，学生不用改。编译运行这个文件，怎么运行见 guide.md。
// 它会用同一个文件夹里你写的 cipher.h。

#include "cipher.h"
#include "check.h"

int main() {
    {
        check_text(encrypt("abc", 1), "bcd", "encrypt：abc 每个字母移 1 个，是 bcd");
    }
    {
        check_text(encrypt("xyz", 3), "abc", "encrypt：xyz 移 3 个，过了 z 从头数，是 abc");
    }
    {
        check_text(encrypt("ni hao", 1), "oj ibp", "encrypt：空格留着，ni hao 移 1 个是 oj ibp");
    }
    {
        check_text(encrypt("go, 3 ren!", 2), "iq, 3 tgp!", "encrypt：标点和数字留着");
    }
    {
        check_text(encrypt("Hi", 1), "Hj", "encrypt：大写字母留着，Hi 移 1 个是 Hj");
    }
    {
        check_text(encrypt("abc", 0), "abc", "encrypt：钥匙是 0，一个字都不变");
    }
    {
        check_text(encrypt("abc", 26), "abc", "encrypt：钥匙是 26，转一圈，一个字都不变");
    }
    {
        check_text(encrypt("", 5), "", "encrypt：空的一句话，交回空的");
    }
    {
        check_text(encrypt("wo men ming tian qu gong yuan wan", 3), "zr phq plqj wldq tx jrqj bxdq zdq", "encrypt：整句移 3 个");
    }
    {
        check_text(decrypt("bcd", 1), "abc", "decrypt：bcd 往回移 1 个，是 abc");
    }
    {
        check_text(decrypt("abc", 3), "xyz", "decrypt：abc 往回移 3 个，是 xyz");
    }
    {
        check_text(decrypt("oj ibp", 1), "ni hao", "decrypt：oj ibp 往回移 1 个，是 ni hao");
    }
    {
        check_text(decrypt(encrypt("bao zang mai zai da shu xia mian", 7), 7), "bao zang mai zai da shu xia mian", "decrypt：先加密再解密，变回原来那句");
    }
    {
        check_text(decrypt("abc", -1), "bcd", "decrypt：钥匙是 -1，等于往后移 1 个");
    }
    return check_summary();
}
