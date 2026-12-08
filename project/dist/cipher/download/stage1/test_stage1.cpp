// 第 1 关测试：字母和数字
// 老师提供，学生不用改。编译运行这个文件，怎么运行见 guide.md。
// 它会用同一个文件夹里你写的 cipher.h。

#include "cipher.h"
#include "check.h"

int main() {
    {
        check_int(letter_pos('a'), 0, "letter_pos：a 是第 0 个字母");
    }
    {
        check_int(letter_pos('c'), 2, "letter_pos：c 是第 2 个字母");
    }
    {
        check_int(letter_pos('z'), 25, "letter_pos：z 是第 25 个字母");
    }
    {
        check_int(letter_pos(' '), -1, "letter_pos：空格不是字母，交回 -1");
    }
    {
        check_int(letter_pos('A'), -1, "letter_pos：只认小写字母：大写的 A 交回 -1");
    }
    {
        check_int(letter_pos('3'), -1, "letter_pos：数字 3 不是字母，交回 -1");
    }
    {
        check_int(letter_pos('!'), -1, "letter_pos：感叹号不是字母，交回 -1");
    }
    {
        check_char(letter_at(0), 'a', "letter_at：第 0 个是 a");
    }
    {
        check_char(letter_at(25), 'z', "letter_at：第 25 个是 z");
    }
    {
        check_char(letter_at(26), 'a', "letter_at：26 转了一圈，回到 a");
    }
    {
        check_char(letter_at(27), 'b', "letter_at：27 转了一圈，是 b");
    }
    {
        check_char(letter_at(52), 'a', "letter_at：52 转了两圈，回到 a");
    }
    {
        check_char(letter_at(100), 'w', "letter_at：100 转了三圈还多 22，是 w");
    }
    {
        check_char(letter_at(-1), 'z', "letter_at：-1 往回退一个，是 z");
    }
    {
        check_char(letter_at(-26), 'a', "letter_at：-26 往回退一圈，回到 a");
    }
    {
        check_char(letter_at(-27), 'z', "letter_at：-27 往回退一圈多一个，是 z");
    }
    {
        check_char(shift_letter('a', 3), 'd', "shift_letter：a 往后移 3 个是 d");
    }
    {
        check_char(shift_letter('x', 3), 'a', "shift_letter：x 往后移 3 个，过了 z 从 a 接着数，是 a");
    }
    {
        check_char(shift_letter('z', 1), 'a', "shift_letter：z 往后移 1 个是 a");
    }
    {
        check_char(shift_letter('d', -3), 'a', "shift_letter：d 往前移 3 个是 a");
    }
    {
        check_char(shift_letter('a', -1), 'z', "shift_letter：a 往前移 1 个是 z");
    }
    {
        check_char(shift_letter('c', 26), 'c', "shift_letter：移 26 个正好一圈，还是 c");
    }
    {
        check_char(shift_letter('c', 29), 'f', "shift_letter：移 29 个等于移 3 个，c 变 f");
    }
    {
        check_char(shift_letter('b', -28), 'z', "shift_letter：往前移 28 个等于往前移 2 个，b 变 z");
    }
    {
        check_char(shift_letter(' ', 3), ' ', "shift_letter：空格不移，还是空格");
    }
    {
        check_char(shift_letter('A', 3), 'A', "shift_letter：大写字母不移，还是 A");
    }
    {
        check_char(shift_letter('!', 5), '!', "shift_letter：标点不移，还是 !");
    }
    return check_summary();
}
