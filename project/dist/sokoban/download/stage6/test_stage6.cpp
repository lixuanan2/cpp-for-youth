// 第 6 关测试：从文件读关卡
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
        check_text(lines_text(load_level("test_levels.txt", 1)), "#####|#@$.#|#####|", "读第 1 关：分号开头那行是名字，不算地图");
    }
    {
        check_text(lines_text(load_level("test_levels.txt", 2)), "######|#@ $.#|#    #|######|", "读第 2 关（这一关没有名字）");
    }
    {
        check_text(lines_text(load_level("test_levels.txt", 3)), "  ###|###.#|#@$ #|#####|", "读第 3 关：前面空了两行也只算隔开；行开头的空格要留着");
    }
    {
        check_text(lines_text(load_level("test_levels.txt", 4)), "", "没有第 4 关：交回空的");
    }
    {
        check_text(lines_text(load_level("test_levels.txt", 0)), "", "第 0 关不存在：交回空的");
    }
    {
        check_text(lines_text(load_level("no_such_file.txt", 1)), "", "没有这个文件：交回空的");
    }
    {
        Game g = new_game(load_level("test_levels.txt", 1));
        g = move(g, 'R');
        check_bool(is_won(g), true, "读进来的第 1 关能玩：往右推一步就过关");
    }
    {
        check_int(count_levels("test_levels.txt"), 3, "test_levels.txt 里有 3 关");
    }
    {
        check_int(count_levels("no_such_file.txt"), 0, "没有这个文件：一共 0 关");
    }
    return check_summary();
}
