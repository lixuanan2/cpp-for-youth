// 第 4 关测试：破解报告
// 老师提供，学生不用改。编译运行这个文件，怎么运行见 guide.md。
// 它会用同一个文件夹里你写的 cipher.h。

#include "cipher.h"
#include "check.h"

int main() {
    {
        Report r = make_report("dbc", 1);
        check_int(r.key, 1, "make_report：钥匙记的是 1");
    }
    {
        Report r = make_report("dbc", 1);
        check_text(r.plain, "cab", "make_report：dbc 用钥匙 1 解出来是 cab");
    }
    {
        Report r = make_report("dbc", 1);
        check_int(r.score, 18, "make_report：cab 得 4 + 9 + 5 = 18 分");
    }
    {
        Report r = make_report("ni hao", 0);
        check_text(r.plain, "ni hao", "make_report：钥匙 0，解出来就是原来那句");
    }
    {
        Report r = better(make_report("bj", 0), make_report("bj", 1));
        check_int(r.key, 1, "better：后一份分高，交回后一份");
    }
    {
        Report r = better(make_report("bj", 1), make_report("bj", 0));
        check_int(r.key, 1, "better：前一份分高，交回前一份");
    }
    {
        Report r = better(make_report("ab", 0), make_report("ba", 0));
        check_text(r.plain, "ab", "better：一样高分，留前一份");
    }
    {
        Report r = crack(encrypt("wo men ming tian qu gong yuan wan", 5));
        check_int(r.key, 5, "crack：用 5 加密的整句，报告的钥匙是 5");
    }
    {
        Report r = crack(encrypt("wo men ming tian qu gong yuan wan", 5));
        check_text(r.plain, "wo men ming tian qu gong yuan wan", "crack：报告里解出来的就是原话");
    }
    {
        Report r = crack(encrypt("wo men ming tian qu gong yuan wan", 5));
        check_int(r.score, 184, "crack：报告的分数是原话的分数");
    }
    {
        Report r = crack(encrypt("fang xue hou zai cao chang jian", 25));
        check_int(r.key, 25, "crack：用 25 加密的整句，钥匙是 25（最后一把也要试）");
    }
    {
        Report r = crack("bao zang mai zai da shu xia mian");
        check_int(r.key, 0, "crack：没加密的话，钥匙是 0");
    }
    {
        Report r = crack("");
        check_text(r.plain, "", "crack：空的一句话，钥匙 0，解出来也是空的");
    }
    return check_summary();
}
