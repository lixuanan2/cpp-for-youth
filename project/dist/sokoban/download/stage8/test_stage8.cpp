// 第 8 关测试：关卡包和最好成绩
// 老师提供，学生不用改。编译运行这个文件，怎么运行见 guide.md。
// 它会用同一个文件夹里你写的 sokoban.h。

#include "sokoban.h"
#include "check.h"
#include <iostream>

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
    ifstream file("test_levels.txt");
    if (!file) {
        cout << "找不到 test_levels.txt：要在这个文件夹里运行测试。" << endl;
    }
    {
        check_text(load_title("test_levels.txt", 1), "第一关", "第 1 关的名字是“第一关”");
    }
    {
        check_text(load_title("test_levels.txt", 2), "", "第 2 关没有名字：交回空的");
    }
    {
        check_text(load_title("test_levels.txt", 3), "第三关", "第 3 关的名字是“第三关”");
    }
    {
        vector<Level> pack = load_pack("test_levels.txt");
        check_int((int)pack.size(), 3, "关卡包里有 3 关");
    }
    {
        vector<Level> pack = load_pack("test_levels.txt");
        if ((int)pack.size() > 0) {
            check_text(pack[0].getTitle(), "第一关", "关卡包第 1 个的名字");
        } else {
            check_int((int)pack.size(), 1, "关卡包第 1 个的名字（pack 里的个数不够）");
        }
    }
    {
        vector<Level> pack = load_pack("test_levels.txt");
        if ((int)pack.size() > 2) {
            check_text(lines_text(pack[2].getMap()), "  ###|###.#|#@$ #|#####|", "关卡包第 3 个的地图");
        } else {
            check_int((int)pack.size(), 3, "关卡包第 3 个的地图（pack 里的个数不够）");
        }
    }
    {
        vector<Level> pack = load_pack("test_levels.txt");
        if ((int)pack.size() > 1) {
            check_int(pack[1].getBest(), 0, "关卡包刚读进来：成绩都是 0");
        } else {
            check_int((int)pack.size(), 2, "关卡包刚读进来：成绩都是 0（pack 里的个数不够）");
        }
    }
    {
        vector<Level> pack = load_pack("test_levels.txt");
        if ((int)pack.size() > 2) {
            pack[0].setBest(12);
            pack[2].setBest(30);
            save_best("test_best.txt", pack);
            vector<Level> again = load_pack("test_levels.txt");
            if ((int)again.size() > 0) {
                load_best("test_best.txt", again);
                check_int(again[0].getBest(), 12, "存了再读回来：第 1 关最好 12 步");
            } else {
                check_int((int)again.size(), 1, "存了再读回来：第 1 关最好 12 步（again 里的个数不够）");
            }
        } else {
            check_int((int)pack.size(), 3, "存了再读回来：第 1 关最好 12 步（pack 里的个数不够）");
        }
    }
    {
        vector<Level> pack = load_pack("test_levels.txt");
        if ((int)pack.size() > 2) {
            pack[0].setBest(12);
            pack[2].setBest(30);
            save_best("test_best.txt", pack);
            vector<Level> again = load_pack("test_levels.txt");
            if ((int)again.size() > 1) {
                load_best("test_best.txt", again);
                check_int(again[1].getBest(), 0, "存了再读回来：第 2 关还是 0");
            } else {
                check_int((int)again.size(), 2, "存了再读回来：第 2 关还是 0（again 里的个数不够）");
            }
        } else {
            check_int((int)pack.size(), 3, "存了再读回来：第 2 关还是 0（pack 里的个数不够）");
        }
    }
    {
        vector<Level> pack = load_pack("test_levels.txt");
        if ((int)pack.size() > 2) {
            pack[0].setBest(12);
            pack[2].setBest(30);
            save_best("test_best.txt", pack);
            vector<Level> again = load_pack("test_levels.txt");
            if ((int)again.size() > 2) {
                load_best("test_best.txt", again);
                check_int(again[2].getBest(), 30, "存了再读回来：第 3 关最好 30 步");
            } else {
                check_int((int)again.size(), 3, "存了再读回来：第 3 关最好 30 步（again 里的个数不够）");
            }
        } else {
            check_int((int)pack.size(), 3, "存了再读回来：第 3 关最好 30 步（pack 里的个数不够）");
        }
    }
    {
        vector<Level> pack = load_pack("test_levels.txt");
        if ((int)pack.size() > 2) {
            pack[0].setBest(12);
            pack[2].setBest(30);
            save_best("test_best.txt", pack);
            vector<Level> again = load_pack("test_levels.txt");
            if ((int)again.size() > 0) {
                again[0].setBest(10);
                load_best("test_best.txt", again);
                check_int(again[0].getBest(), 10, "读回来的成绩不如现在的：不改（setter 管着）");
            } else {
                check_int((int)again.size(), 1, "读回来的成绩不如现在的：不改（setter 管着）（again 里的个数不够）");
            }
        } else {
            check_int((int)pack.size(), 3, "读回来的成绩不如现在的：不改（setter 管着）（pack 里的个数不够）");
        }
    }
    {
        vector<Level> pack = load_pack("test_levels.txt");
        if ((int)pack.size() > 0) {
            load_best("no_such_best.txt", pack);
            check_int(pack[0].getBest(), 0, "没有存档：成绩不变");
        } else {
            check_int((int)pack.size(), 1, "没有存档：成绩不变（pack 里的个数不够）");
        }
    }
    return check_summary();
}
