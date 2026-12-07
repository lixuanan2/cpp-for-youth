// 仓库小帮手 —— 第 1 到 8 关的参考答案（老师用，不要发给学生）

#include <string>
#include <vector>
using namespace std;


// ===== 老师写好的，不用改 =====
#include <fstream>   // 第 6 关起读文件要用

const int MAXN = 20;   // 地图最多 20 行、20 列

// 第 7 关 toString 要拼的几段中文：直接用这几个名字，不用自己打中文
const string NOT_YET = "：还没过";
const string BEST_WORD = "：最好 ";
const string STEPS_WORD = " 步";

// 一盘游戏。函数都是“交进来一盘，改好了交回去”，用的时候写 g = move(g, 'U');
struct Game {
    int rows, cols;            // 几行、几列
    char ground[MAXN][MAXN];   // 地面：每格 '#'、'.' 或 ' '，开局以后不变
    bool boxes[MAXN][MAXN];    // 箱子：每格 true 或 false
    int pr, pc;                // 人在第几行、第几列
    int steps;                 // 走了几步
    string moves;              // 走成的方向连起来，比如 "RRU"
    vector<string> level;      // 开局的关卡（撤销、重来要用）
};


// ===== 参考答案 =====

int count_cols(vector<string> lines) {
    // 给它：关卡 lines（vector<string>，一个 string 是一行）
    // 还给你：关卡有几列，也就是最长的一行有几个字符
    // 例子：count_cols({"#####", "#@$.#", "#####"}) 还 5
    //       count_cols({"###", "#@ ##", "####"}) 还 5（最长的一行在中间）
    int cols = 0;
    int n = lines.size();
    for (int r = 0; r < n; r++) {
        int len = lines[r].size();
        if (len > cols) {
            cols = len;
        }
    }
    return cols;
}


Game blank_game(vector<string> lines) {
    // 给它：关卡 lines
    // 还给你：一盘空的游戏 Game：rows 是行数，cols 用 count_cols 算；ground 每格 ' '，boxes 每格 false（MAXN 行 MAXN 列都填上）
    // pr、pc 是 0，steps 是 0，moves 是 ""，level 就是 lines
    // 例子：blank_game({"#####", "#@$.#", "#####"}).cols 还 5
    Game g;
    g.rows = lines.size();
    g.cols = count_cols(lines);
    for (int r = 0; r < MAXN; r++) {
        for (int c = 0; c < MAXN; c++) {
            g.ground[r][c] = ' ';
            g.boxes[r][c] = false;
        }
    }
    g.pr = 0;
    g.pc = 0;
    g.steps = 0;
    g.moves = "";
    g.level = lines;
    return g;
}


Game read_cell(Game g, int r, int c, char ch) {
    // 给它：一盘游戏 g，关卡里第 r 行第 c 列的字符 ch
    // 还给你：记好这一格的 g：'#' 记墙，'.' 记目标，'$' 记箱子，'@' 记人
    // '*' 是箱子在目标上：地面记目标，箱子记 true；'+' 是人在目标上：地面记目标，人记到这里
    // 例子：g = read_cell(g, 2, 3, '$'); 以后，g.boxes[2][3] 是 true
    //       g = read_cell(g, 2, 1, '+'); 以后，g.pr 是 2、g.pc 是 1，g.ground[2][1] 是 '.'
    if (ch == '#') {
        g.ground[r][c] = '#';
    }
    if (ch == '.' || ch == '*' || ch == '+') {
        g.ground[r][c] = '.';
    }
    if (ch == '$' || ch == '*') {
        g.boxes[r][c] = true;
    }
    if (ch == '@' || ch == '+') {
        g.pr = r;
        g.pc = c;
    }
    return g;
}


Game new_game(vector<string> lines) {
    // 给它：关卡 lines
    // 还给你：开局的一盘游戏：先用 blank_game 造一盘空的，再把每一格交给 read_cell
    // 提示：两层循环，外层 r 走每一行，里层 c 走这一行的每个字符；每行长短可能不一样，里层用 lines[r].size()
    // 超出 MAXN 行、MAXN 列的格子不记（数组放不下）
    // 例子：new_game({"#####", "#@$.#", "#####"}).pc 还 1
    Game g = blank_game(lines);
    int n = lines.size();
    for (int r = 0; r < n && r < MAXN; r++) {
        int len = lines[r].size();
        for (int c = 0; c < len && c < MAXN; c++) {
            g = read_cell(g, r, c, lines[r][c]);
        }
    }
    return g;
}


char cell(Game g, int r, int c) {
    // 给它：一盘游戏 g，第 r 行第 c 列
    // 还给你：这一格画出来的字符：人 '@'、箱子 '$'，没有人和箱子就是地面 '#'、'.'、' '
    // 人站在目标上画 '+'，箱子在目标上画 '*'；地图外面（r、c 不在范围里）算空地 ' '
    // 例子：关卡 W 是 {"#####", "#@$.#", "#####"}（测试里也叫 W）。开局 cell(g, 1, 1) 还 '@'，cell(g, 1, 2) 还 '$'
    //       cell(g, -1, 0) 还 ' '（地图外面）
    if (r < 0 || r >= g.rows || c < 0 || c >= g.cols) {
        return ' ';
    }
    char gr = g.ground[r][c];
    if (r == g.pr && c == g.pc) {
        if (gr == '.') {
            return '+';
        }
        return '@';
    }
    if (g.boxes[r][c]) {
        if (gr == '.') {
            return '*';
        }
        return '$';
    }
    return gr;
}


vector<string> board_lines(Game g) {
    // 给它：一盘游戏 g
    // 还给你：整张地图画出来的样子：vector<string>，一行一个 string，每行都是 g.cols 个字符
    // 例子：开局画出来就是关卡本身；短的行后面补空格
    vector<string> lines;
    for (int r = 0; r < g.rows; r++) {
        string row = "";
        for (int c = 0; c < g.cols; c++) {
            row = row + cell(g, r, c);
        }
        lines.push_back(row);
    }
    return lines;
}


int step_row(char d) {
    // 给它：方向 d：'U' 上、'D' 下、'L' 左、'R' 右
    // 还给你：往这个方向走一步，行号变多少：'U' 是 -1，'D' 是 1，别的都是 0
    // 例子：step_row('U') 还 -1，step_row('L') 还 0
    if (d == 'U') {
        return -1;
    }
    if (d == 'D') {
        return 1;
    }
    return 0;
}


int step_col(char d) {
    // 给它：方向 d
    // 还给你：往这个方向走一步，列号变多少：'L' 是 -1，'R' 是 1，别的都是 0
    // 例子：step_col('R') 还 1，step_col('U') 还 0
    if (d == 'L') {
        return -1;
    }
    if (d == 'R') {
        return 1;
    }
    return 0;
}


bool is_free(Game g, int r, int c) {
    // 给它：一盘游戏 g，第 r 行第 c 列
    // 还给你：这一格能不能站人、放箱子：在地图里、不是墙、没有箱子，就是 true
    // 人自己站的格子也算能站；目标格也能站
    // 例子：关卡 A 开局，is_free(g, 1, 1) 还 true，is_free(g, 0, 0) 还 false（墙）
    if (r < 0 || r >= g.rows || c < 0 || c >= g.cols) {
        return false;
    }
    return g.ground[r][c] != '#' && !g.boxes[r][c];
}


Game move(Game g, char d) {
    // 给它：一盘游戏 g，方向 d
    // 还给你：走完这一步的 g；走不成就原样交回，什么都不变。按顺序查：
    // 第 1 步：不认识的方向，走不成
    // 第 2 步：前面是墙、或者在地图外面，走不成
    // 第 3 步：前面是箱子：箱子再往前一格能站，就把箱子推过去，人跟上；不能站（墙或箱子），走不成
    // 第 4 步：走成了：人挪过去，g.steps 加 1，g.moves 后面加上 d
    // 提示：用 step_row、step_col 算出要去的格子；用 cell 看那里是不是箱子（'$' 或 '*'），用 is_free 看能不能站
    // 例子：关卡 A 开局人在 (3, 3)，g = move(g, 'U'); 以后，人在 (2, 3)，箱子被推到 (1, 3)
    int dr = step_row(d);
    int dc = step_col(d);
    if (dr == 0 && dc == 0) {
        return g;
    }
    int r = g.pr + dr;
    int c = g.pc + dc;
    if (cell(g, r, c) == '$' || cell(g, r, c) == '*') {
        if (!is_free(g, r + dr, c + dc)) {
            return g;
        }
        g.boxes[r][c] = false;
        g.boxes[r + dr][c + dc] = true;
    } else if (!is_free(g, r, c)) {
        return g;
    }
    g.pr = r;
    g.pc = c;
    g.steps++;
    g.moves = g.moves + d;
    return g;
}


int boxes_left(Game g) {
    // 给它：一盘游戏 g
    // 还给你：还有几个目标上没有箱子
    // 例子：关卡 W 是 {"#####", "#@$.#", "#####"}（测试里也叫 W）。开局还 1；往右推一步以后还 0
    int n = 0;
    for (int r = 0; r < g.rows; r++) {
        for (int c = 0; c < g.cols; c++) {
            if (g.ground[r][c] == '.' && !g.boxes[r][c]) {
                n++;
            }
        }
    }
    return n;
}


bool is_won(Game g) {
    // 给它：一盘游戏 g
    // 还给你：过关了没有：每个目标上都有箱子就是 true
    // 例子：关卡 S 是 {"######", "#@*  #", "######"}（测试里也叫 S）。开局就是 true：箱子一开始就在目标上
    return boxes_left(g) == 0;
}


Game undo(Game g) {
    // 给它：一盘游戏 g
    // 还给你：撤销最后一步以后的一盘游戏；一步都没走过，就原样交回
    // 提示：用 new_game(g.level) 重新开局，再用 move 把 g.moves 里除了最后一个的方向走一遍
    // 例子：走了 "LD" 再 undo，交回的一盘只走了 "L"，步数是 1
    int n = g.moves.size();
    if (n == 0) {
        return g;
    }
    Game fresh = new_game(g.level);
    for (int i = 0; i < n - 1; i++) {
        fresh = move(fresh, g.moves[i]);
    }
    return fresh;
}


Game restart(Game g) {
    // 给它：一盘游戏 g
    // 还给你：这一关重新开局的一盘游戏
    // 例子：走了几步再 restart，画出来和开局一样，步数是 0
    return new_game(g.level);
}


vector<string> load_level(string name, int k) {
    // 给它：关卡文件的名字 name，第几关 k（从 1 数）
    // 还给你：第 k 关的地图，vector<string>；没有这个文件、没有第 k 关，都交回空的
    // 关和关之间是空行，空几行都只算隔开；分号开头的一行是名字，不收
    // 提示：用一个变量 n 数读到了第几关，一个变量 inside 记现在在不在一关里面
    // 例子：test_levels.txt 的第 1 关是 {"#####", "#@$.#", "#####"}
    ifstream in(name);
    string line;
    vector<string> lines;
    int n = 0;
    bool inside = false;
    while (getline(in, line)) {
        if (line == "") {
            inside = false;
        } else {
            if (!inside) {
                n++;
                inside = true;
            }
            if (n == k && line[0] != ';') {
                lines.push_back(line);
            }
        }
    }
    return lines;
}


int count_levels(string name) {
    // 给它：关卡文件的名字 name
    // 还给你：文件里一共几关；没有这个文件就是 0
    // 提示：自己读一遍文件数段数，不要一关一关调用 load_level
    // 例子：test_levels.txt 一共 3 关
    ifstream in(name);
    string line;
    int n = 0;
    bool inside = false;
    while (getline(in, line)) {
        if (line == "") {
            inside = false;
        } else if (!inside) {
            n++;
            inside = true;
        }
    }
    return n;
}


class Level {
    // 一关：名字、地图、最好成绩（最少几步，0 是还没过）。成绩要守规矩，放在 private 里，外面只用方法
private:
    string title;
    vector<string> lines;
    int best;
public:
    Level(string t, vector<string> m) {
        // 给它：这一关的名字 t，地图 m
        // 还给你：一个新的 Level 对象：记下名字和地图，最好成绩 best 从 0 开始
        // 例子：Level lv("小试身手", {"#####", "#@$.#", "#####"});
        title = t;
        lines = m;
        best = 0;
    }

    string getTitle() {
        // 给它：什么都不给
        // 还给你：这一关的名字
        // 例子：lv.getTitle() 还 "小试身手"
        return title;
    }

    vector<string> getMap() {
        // 给它：什么都不给
        // 还给你：这一关的地图（vector<string>）
        // 例子：造的时候给的是什么地图，就交回什么
        return lines;
    }

    int getBest() {
        // 给它：什么都不给
        // 还给你：最好成绩，最少几步；还没过是 0
        // 例子：刚造好的 Level，getBest() 还 0
        return best;
    }

    void setBest(int steps) {
        // 给它：这次过关用了几步 steps
        // 还给你：不交回东西；只记更好的成绩：steps 大于 0，而且还没过（best 是 0）或者比原来的少，才改 best
        // 例子：先 setBest(12)，再 setBest(15)，getBest() 还是 12；再 setBest(9)，变成 9
        //       setBest(0)、setBest(-3) 都不改
        if (steps > 0 && (best == 0 || steps < best)) {
            best = steps;
        }
    }

    string toString() {
        // 给它：什么都不给
        // 还给你：一句介绍：还没过是 名字 + NOT_YET；过了是 名字 + BEST_WORD + 步数 + STEPS_WORD，步数用 to_string(best) 变成 string 再拼
        // NOT_YET、BEST_WORD、STEPS_WORD 是文件上面老师给的，直接用
        // 例子：还没过时 lv.toString() 是 "小试身手：还没过"；最好 12 步时是 "小试身手：最好 12 步"
        if (best == 0) {
            return title + NOT_YET;
        }
        return title + BEST_WORD + to_string(best) + STEPS_WORD;
    }

    Game start() {
        // 给它：什么都不给
        // 还给你：用这一关的地图开局的一盘游戏（前段的 Game）：调用 new_game
        // 例子：lv.start() 每次都是新的一盘，步数是 0
        return new_game(lines);
    }
};


string load_title(string name, int k) {
    // 给它：关卡文件的名字 name，第几关 k
    // 还给你：第 k 关的名字：那一段里分号开头的一行，去掉分号（用 substr）；没有名字就交回 ""
    // 例子：test_levels.txt 第 1 关的名字是 "第一关"，第 2 关没有名字，交回 ""
    ifstream in(name);
    string line;
    string title = "";
    int n = 0;
    bool inside = false;
    while (getline(in, line)) {
        if (line == "") {
            inside = false;
        } else {
            if (!inside) {
                n++;
                inside = true;
            }
            if (n == k && line[0] == ';') {
                title = line.substr(1);
            }
        }
    }
    return title;
}


vector<Level> load_pack(string name) {
    // 给它：关卡文件的名字 name
    // 还给你：一排 Level（vector<Level>），第几个就是第几关
    // 提示：用 count_levels 知道一共几关，用 load_title、load_level 拿到每关的名字和地图
    // 例子：load_pack("test_levels.txt") 有 3 个，第 1 个的 getTitle() 是 "第一关"
    vector<Level> pack;
    int total = count_levels(name);
    for (int k = 1; k <= total; k++) {
        pack.push_back(Level(load_title(name, k), load_level(name, k)));
    }
    return pack;
}


void save_best(string name, vector<Level> pack) {
    // 给它：存档文件的名字 name，一排 Level
    // 还给你：不交回东西；把每关的最好成绩写进文件，一关一行（还没过就写 0）
    // 例子：三关成绩是 12、0、30，文件就是三行：12、0、30
    ofstream out(name);
    int n = pack.size();
    for (int k = 0; k < n; k++) {
        out << pack[k].getBest() << endl;
    }
    out.close();
}


void load_best(string name, vector<Level> &pack) {
    // 给它：存档文件的名字 name，一排 Level（引用：改的是外面那一排，第 25 课）
    // 还给你：不交回东西；把存着的成绩读回来，第 i 行交给第 i 个 Level 的 setBest；没有存档就什么都不变
    // 例子：存档是 12、0、30，读回来以后第 1 关 getBest() 是 12，第 2 关还是 0
    ifstream in(name);
    int n = pack.size();
    int x = 0;
    int i = 0;
    while (in >> x) {
        if (i < n) {
            pack[i].setBest(x);
        }
        i++;
    }
}
