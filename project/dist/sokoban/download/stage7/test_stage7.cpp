// 第 7 关测试：一关是一个对象
// 老师提供，学生不用改。编译运行这个文件，怎么运行见 guide.md。
// 它会用同一个文件夹里你写的 sokoban.h。

#include "sokoban.h"
#include "check.h"

vector<string> LEVEL_W = {
    "#####",
    "#@$.#",
    "#####",
};

// 把几行连成一段字，方便比较：每行后面一个 '|'
string lines_text(vector<string> v) {
    string s = "";
    int n = v.size();
    for (int i = 0; i < n; i++) {
        s = s + v[i] + "|";
    }
    return s;
}

int main() {
    {
        Level lv = Level("小试身手", LEVEL_W);
        check_text(lv.getTitle(), "小试身手", "Level 记住名字");
    }
    {
        Level lv = Level("小试身手", LEVEL_W);
        check_text(lines_text(lv.getMap()), "#####|#@$.#|#####|", "Level 记住地图");
    }
    {
        Level lv = Level("小试身手", LEVEL_W);
        check_int(lv.getBest(), 0, "刚造好：最好成绩是 0（还没过）");
    }
    {
        Level lv = Level("小试身手", LEVEL_W);
        check_text(lv.toString(), "小试身手：还没过", "刚造好：介绍自己是“还没过”");
    }
    {
        Level lv = Level("小试身手", LEVEL_W);
        lv.setBest(12);
        check_int(lv.getBest(), 12, "setBest(12)：记下 12");
    }
    {
        Level lv = Level("小试身手", LEVEL_W);
        lv.setBest(12);
        check_text(lv.toString(), "小试身手：最好 12 步", "setBest(12) 以后介绍自己");
    }
    {
        Level lv = Level("小试身手", LEVEL_W);
        lv.setBest(12);
        lv.setBest(15);
        check_int(lv.getBest(), 12, "先 12 再 15：15 不如 12，不改");
    }
    {
        Level lv = Level("小试身手", LEVEL_W);
        lv.setBest(12);
        lv.setBest(9);
        check_int(lv.getBest(), 9, "先 12 再 9：9 更好，改成 9");
    }
    {
        Level lv = Level("小试身手", LEVEL_W);
        lv.setBest(0);
        check_int(lv.getBest(), 0, "setBest(0)：0 步不算成绩，不改");
    }
    {
        Level lv = Level("小试身手", LEVEL_W);
        lv.setBest(-3);
        check_int(lv.getBest(), 0, "setBest(-3)：负数不合理，不改");
    }
    {
        Level lv = Level("小试身手", LEVEL_W);
        Game g = lv.start();
        g = move(g, 'R');
        check_bool(is_won(g), true, "start() 开一盘，往右推一步就过关");
    }
    {
        Level lv = Level("小试身手", LEVEL_W);
        Game g = lv.start();
        g = move(g, 'R');
        g = lv.start();
        check_int(g.steps, 0, "start() 每次开的都是新的一盘");
    }
    return check_summary();
}
