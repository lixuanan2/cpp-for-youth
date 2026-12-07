# 仓库小帮手：开发文档（C++）

## 我们要做什么

在仓库里推箱子，把每个箱子推到目标格上就过关。分 8 关：前 5 关用结构体、二维数组和 vector 做出能玩的游戏，第 6 关从文件读关卡，最后两关用类给每关记名字和最好成绩。

**开始之前**：先学完基础课件的第 24 课 string 进阶（`24-string-plus`），才能做第 1 关。每关还要先学完哪几课，见下面的表。

```
地图是一张字符画，一个字符一格。下面这张叫“关卡 A”，测试里也用它：

    #######      '#' 墙     ' ' 空地    '.' 目标
    #     #      '$' 箱子   '*' 箱子在目标上
    #  $  #      '@' 人     '+' 人站在目标上
    #  @  #
    #  $. #      方向：'U' 上  'D' 下  'L' 左  'R' 右
    #  $# #
    #######

关卡 A 有 7 行、7 列。第几行第几列都从 0 数：人在第 3 行第 3 列。把每个箱子都推到目标上，就过关。
```

## 一关一关来

| 关 | 做什么 | 要写的函数 | 要先学完 |
| --- | --- | --- | --- |
| 1 | 开局 | `count_cols`、`blank_game`、`read_cell`、`new_game` | 24-string-plus、19-struct、18-scope、23-vector、14-2d-array |
| 2 | 画出来 | `cell`、`board_lines` | 24-string-plus、23-vector |
| 3 | 走一步、推箱子 | `step_row`、`step_col`、`is_free`、`move` | 24-string-plus、19-struct、05-logic |
| 4 | 过关了吗 | `boxes_left`、`is_won` | 24-string-plus、09-tally |
| 5 | 撤销和重来 | `undo`、`restart` | 24-string-plus、06-for-loop |
| 6 | 从文件读关卡 | `load_level`、`count_levels` | 31-files、24-string-plus |
| 7 | 一关是一个对象 | `Level(t, m)`、`Level.getTitle`、`Level.getMap`、`Level.getBest`、`Level.setBest`、`Level.toString`、`Level.start` | 32-classes、33-classes-2 |
| 8 | 关卡包和最好成绩 | `load_title`、`load_pack`、`save_best`、`load_best` | 33-classes-2、31-files、25-reference、24-string-plus |

函数名和参数必须照这份文档写，一个字母也不能改：老师的测试按这些名字检查。

## 每关的文件夹

每关一个文件夹（`stage1` 到 `stage8`），老师用 U 盘发。打开哪一关，就用编辑器打开那一个文件夹。

| 文件 | 谁写 | 做什么 |
| --- | --- | --- |
| `sokoban.h` | **你** | 只改最下面“第 N 关：你来写”的部分；上面是前几关的参考答案，可以看、不用改 |
| `test_stageN.cpp` | 老师 | 检查你写对没有 |
| `check.h` | 老师 | 测试用的小工具 |
| `play.cpp` | 老师 | 测试全过以后用来玩 |
| `api.cpp`、`play_web.py`、`web/` | 老师 | 网页版前端，每关都有：在浏览器里玩，右边列出你的函数最近交回了什么。`api.cpp` 编译后调用你的函数，`play_web.py`（Python）打开网页，`web/` 是网页和图片 |
| `levels.txt`、`test_levels.txt` | 老师 | 第 6 关起才有：`levels.txt` 是 6 个关卡，可以自己加；`test_levels.txt` 是测试用的小关卡文件 |
| `guide.md` | 老师 | 就是这份开发文档 |

## 怎么运行测试

任选一种（下面的 N 换成第几关）：

- **Dev-C++**：文件 → 打开，选 `test_stageN.cpp`，按 F11（编译运行）。要打开的是测试文件，**不是** `sokoban.h`（它没有 main，单独编译会出错）。改完 `sokoban.h` 先保存，再回到测试文件按 F11。
- **VS Code**：File → Open Folder，选这个文件夹。打开 `test_stageN.cpp`，点右上角的 ▶（Run C/C++ File）。要先装好 C/C++ 扩展和 MinGW 编译器。
- **命令行**：在这个文件夹里输入 `g++ test_stageN.cpp -o test_stageN`，再输入 `test_stageN`。

怎么看结果：每条一行，`[对]` 或 `[错]`；错的会写“应该是”和“你的是”。最后一行“通过 几 / 几”。

如果编译出错，说找不到某个函数：多半是函数名写错了，或者 `sokoban.h` 不在同一个文件夹里。如果中文显示成乱码，告诉老师（教室电脑的设置问题，不是你写错了）。

## 第 1 关：开局

把一张关卡（vector<string>）读进一盘游戏：地面、箱子、人在哪，都记进结构体 Game。

- **要先学完**：24-string-plus（string 进阶）、19-struct（结构体入门）、18-scope（函数参数与作用域）、23-vector（vector 入门）、14-2d-array（二维数组入门）
- **大约要多久**：约 1 到 2 节课：其中 15 分钟认识项目、文件夹和怎么运行测试，10 分钟讲补页“结构体交进去、交回来”
- **文件夹**：`stage1`，测试是 `test_stage1.cpp`
- **先看补页** `extra-struct.md`

**新的东西**（每样一行例子）：

- 结构体整个交进函数、再交回来：先看补页 `extra-struct.md`。这个项目的函数都是“交进来一盘，改好了交回去”，外面写 `g = read_cell(g, 1, 2, '$');` 接回来。
- 关卡的类型是 `vector<string>`：每一项是一行字。`lines[r]` 是第 r 行，`lines[r][c]` 是第 r 行第 c 个字符，`lines[r].size()` 是这一行有几格。第 23 课的 vector 装的是 int，这里装的是 string，每行可以不一样长。
- vector 也能整个交进函数、交回来，交进去的也是一份副本：`int count_cols(vector<string> lines)`。
- 结构体的成员可以是二维数组：`char ground[MAXN][MAXN];`，用的时候写 `g.ground[r][c]`。成员也可以是 string 和 vector：`string moves;`、`vector<string> level;`。
- 整个结构体用 `=` 抄一份、交进交出时，里面的数组也跟着整个抄一份；单独的数组不能这样用 `=`，放在结构体里才行。

**结构体 `Game`**（在 `sokoban.h` 上面“老师写好的”一段里）：`rows`、`cols` 几行几列；`ground` 地面，每格 `'#'`、`'.'` 或 `' '`；`boxes` 箱子，每格 `true` 或 `false`；`pr`、`pc` 人在第几行、第几列；`steps` 走了几步；`moves` 走成的方向连起来；`level` 开局的关卡。数组的大小用 `MAXN`：`const int MAXN = 20;` 是一个不会变的数，老师写好的，你不用改。

**编译不过、说 `{…}` 不能这样初始化**：老的 Dev-C++ 默认用旧标准。在“工具 → 编译选项”里加上 `-std=c++11` 再编译（新的 Dev-C++、VS Code 用不着）。

### `count_cols`

```cpp
int count_cols(vector<string> lines)
```

- 给它：关卡 lines（vector<string>，一个 string 是一行）
- 还给你：关卡有几列，也就是最长的一行有几个字符

例子：

- `count_cols({"#####", "#@$.#", "#####"}) 还 5`
- `count_cols({"###", "#@ ##", "####"}) 还 5`：最长的一行在中间

### `blank_game`

```cpp
Game blank_game(vector<string> lines)
```

- 给它：关卡 lines
- 还给你：一盘空的游戏 Game：rows 是行数，cols 用 count_cols 算；ground 每格 ' '，boxes 每格 false（MAXN 行 MAXN 列都填上）
- pr、pc 是 0，steps 是 0，moves 是 ""，level 就是 lines

例子：

- `blank_game({"#####", "#@$.#", "#####"}).cols 还 5`

### `read_cell`

```cpp
Game read_cell(Game g, int r, int c, char ch)
```

- 给它：一盘游戏 g，关卡里第 r 行第 c 列的字符 ch
- 还给你：记好这一格的 g：'#' 记墙，'.' 记目标，'$' 记箱子，'@' 记人
- '*' 是箱子在目标上：地面记目标，箱子记 true；'+' 是人在目标上：地面记目标，人记到这里

例子：

- `g = read_cell(g, 2, 3, '$'); 以后，g.boxes[2][3] 是 true`
- `g = read_cell(g, 2, 1, '+'); 以后，g.pr 是 2、g.pc 是 1，g.ground[2][1] 是 '.'`

### `new_game`

```cpp
Game new_game(vector<string> lines)
```

- 给它：关卡 lines
- 还给你：开局的一盘游戏：先用 blank_game 造一盘空的，再把每一格交给 read_cell
- 提示：两层循环，外层 r 走每一行，里层 c 走这一行的每个字符；每行长短可能不一样，里层用 lines[r].size()
- 超出 MAXN 行、MAXN 列的格子不记（数组放不下）

例子：

- `new_game({"#####", "#@$.#", "#####"}).pc 还 1`

**测试全过以后**：运行 `play.cpp`。第 1 关还不能走：看看你的 `new_game` 读出来的地图、人在哪、有几行几列。输入 n、p 换关。

**网页版**：先编译 `api.cpp`，再用 Python 运行 `play_web.py`，浏览器会打开一个网页。网页画出你的 `new_game` 读出来的地图（墙、箱子、目标、人都是 `web/assets` 里的图片），右边列着你的函数和它们最近交回了什么；后面几关的是灰的，写着“第 N 关解锁”。

**做完了？想一想**：如果关卡里有两个 '@'，你的 new_game 会把人放在哪一个？为什么？

## 第 2 关：画出来

把一盘游戏画成字符：每一格是什么字符，整张地图是哪几行。

- **要先学完**：24-string-plus（string 进阶（+ 拼字符串））、23-vector（vector 入门（push_back））
- **大约要多久**：约 1 节课
- **文件夹**：`stage2`，测试是 `test_stage2.cpp`

**新的东西**：string 后面也能加一个字符：`string s = "ab"; s = s + 'c';` 以后，`s` 是 `"abc"`。第 24 课拼的是两个 string，右边换成一个 char 也一样能拼。

### `cell`

```cpp
char cell(Game g, int r, int c)
```

- 给它：一盘游戏 g，第 r 行第 c 列
- 还给你：这一格画出来的字符：人 '@'、箱子 '$'，没有人和箱子就是地面 '#'、'.'、' '
- 人站在目标上画 '+'，箱子在目标上画 '*'；地图外面（r、c 不在范围里）算空地 ' '

例子：

- `关卡 W 是 {"#####", "#@$.#", "#####"}（测试里也叫 W）。开局 cell(g, 1, 1) 还 '@'，cell(g, 1, 2) 还 '$'`
- `cell(g, -1, 0) 还 ' '`：地图外面

### `board_lines`

```cpp
vector<string> board_lines(Game g)
```

- 给它：一盘游戏 g
- 还给你：整张地图画出来的样子：vector<string>，一行一个 string，每行都是 g.cols 个字符

例子：

- `开局画出来就是关卡本身；短的行后面补空格`

**测试全过以后**：运行 `play.cpp`。地图由你的 `cell` 画出来，下面打出你的 `board_lines`。还不能走，输入 n、p 换关。

**网页版**：先编译 `api.cpp`，再用 Python 运行 `play_web.py`，浏览器会打开一个网页。每一格改由你的 `cell` 说画什么，点“画出来”看你的 `board_lines`。

**做完了？想一想**：cell 里先看人还是先看箱子，顺序能不能反过来？什么时候会画错（真实的游戏里会有这种时候吗）？

## 第 3 关：走一步、推箱子

让人走一步：前面是空地就走过去，前面是箱子就推，推不动或撞墙就不动。

- **要先学完**：24-string-plus（string 进阶）、19-struct（结构体入门）、05-logic（逻辑运算与复合条件）
- **大约要多久**：约 2 节课
- **文件夹**：`stage3`，测试是 `test_stage3.cpp`

**名字照抄**：函数叫 `move`。C++ 自己也有一个 `std::move`，可它只收一个东西；你的 `move` 收两个（`g` 和方向），所以 `move(g, 'U')` 叫的就是你写的这个。少写一个就会看到说 `std::move` 的报错，那是漏了方向。

### `step_row`

```cpp
int step_row(char d)
```

- 给它：方向 d：'U' 上、'D' 下、'L' 左、'R' 右
- 还给你：往这个方向走一步，行号变多少：'U' 是 -1，'D' 是 1，别的都是 0

例子：

- `step_row('U') 还 -1，step_row('L') 还 0`

### `step_col`

```cpp
int step_col(char d)
```

- 给它：方向 d
- 还给你：往这个方向走一步，列号变多少：'L' 是 -1，'R' 是 1，别的都是 0

例子：

- `step_col('R') 还 1，step_col('U') 还 0`

### `is_free`

```cpp
bool is_free(Game g, int r, int c)
```

- 给它：一盘游戏 g，第 r 行第 c 列
- 还给你：这一格能不能站人、放箱子：在地图里、不是墙、没有箱子，就是 true
- 人自己站的格子也算能站；目标格也能站

例子：

- `关卡 A 开局，is_free(g, 1, 1) 还 true，is_free(g, 0, 0) 还 false`：墙

### `move`

```cpp
Game move(Game g, char d)
```

- 给它：一盘游戏 g，方向 d
- 还给你：走完这一步的 g；走不成就原样交回，什么都不变。按顺序查：
- 第 1 步：不认识的方向，走不成
- 第 2 步：前面是墙、或者在地图外面，走不成
- 第 3 步：前面是箱子：箱子再往前一格能站，就把箱子推过去，人跟上；不能站（墙或箱子），走不成
- 第 4 步：走成了：人挪过去，g.steps 加 1，g.moves 后面加上 d
- 提示：用 step_row、step_col 算出要去的格子；用 cell 看那里是不是箱子（'$' 或 '*'），用 is_free 看能不能站

例子：

- `关卡 A 开局人在 (3, 3)，g = move(g, 'U'); 以后，人在 (2, 3)，箱子被推到 (1, 3)`

**测试全过以后**：运行 `play.cpp`。可以走了！输入 w、a、s、d 一步一步走，推箱子。过关由前端自己数。

**网页版**：先编译 `api.cpp`，再用 Python 运行 `play_web.py`，浏览器会打开一个网页。方向键或 W、A、S、D 走，按钮也能点。人和箱子怎么动，都是你的 `move` 算的。

**做完了？想一想**：如果箱子前面又是一个箱子，能不能两个一起推？要改 move 的哪几行？（改完测试会有不通过的，想完改回来。）

## 第 4 关：过关了吗

数一数还有几个目标没盖上箱子；一个都不差，就过关。

- **要先学完**：24-string-plus（string 进阶）、09-tally（累加和计数）
- **大约要多久**：约半节课
- **文件夹**：`stage4`，测试是 `test_stage4.cpp`

### `boxes_left`

```cpp
int boxes_left(Game g)
```

- 给它：一盘游戏 g
- 还给你：还有几个目标上没有箱子

例子：

- `关卡 W 是 {"#####", "#@$.#", "#####"}（测试里也叫 W）。开局还 1；往右推一步以后还 0`

### `is_won`

```cpp
bool is_won(Game g)
```

- 给它：一盘游戏 g
- 还给你：过关了没有：每个目标上都有箱子就是 true

例子：

- `关卡 S 是 {"######", "#@*  #", "######"}（测试里也叫 S）。开局就是 true：箱子一开始就在目标上`

**测试全过以后**：运行 `play.cpp`。“还差几个箱子”“过关”改由你的 `boxes_left` 和 `is_won` 说了算，过关自动进下一关。

**网页版**：先编译 `api.cpp`，再用 Python 运行 `play_web.py`，浏览器会打开一个网页。“还差几个箱子”和过关由你的 `boxes_left`、`is_won` 说了算，过关自动进下一关。

**做完了？想一想**：如果一个关卡的箱子比目标多，is_won 什么时候算过关？要不要管这种关卡？

## 第 5 关：撤销和重来

撤销最后一步、重来这一关。做完这一关，就是一个能玩的完整游戏。

- **要先学完**：24-string-plus（string 进阶）、06-for-loop（for 循环）
- **大约要多久**：约 1 节课
- **文件夹**：`stage5`，测试是 `test_stage5.cpp`

**撤销怎么做**：不用记“推没推箱子”，也不用倒着放回去。`g.level` 记着开局的关卡，`g.moves` 记着走过的方向：重新开局，把除了最后一个的方向再走一遍，就是撤销了一步。步数也跟着退回去。

### `undo`

```cpp
Game undo(Game g)
```

- 给它：一盘游戏 g
- 还给你：撤销最后一步以后的一盘游戏；一步都没走过，就原样交回
- 提示：用 new_game(g.level) 重新开局，再用 move 把 g.moves 里除了最后一个的方向走一遍

例子：

- `走了 "LD" 再 undo，交回的一盘只走了 "L"，步数是 1`

### `restart`

```cpp
Game restart(Game g)
```

- 给它：一盘游戏 g
- 还给你：这一关重新开局的一盘游戏

例子：

- `走了几步再 restart，画出来和开局一样，步数是 0`

**测试全过以后**：运行 `play.cpp`。u 撤销一步、r 重来这一关都能用了。到这里就是一个完整的游戏，6 关都能玩。

**网页版**：先编译 `api.cpp`，再用 Python 运行 `play_web.py`，浏览器会打开一个网页。“撤销”“重来”按钮解锁了。

**做完了？想一想**：撤销是从开局重新走一遍。走了 100 步再撤销，要调用几次 move？有没有更快的办法？

## 第 6 关：从文件读关卡

从关卡文件 levels.txt 里读出第几关，数出一共几关。做完以后，可以自己画关卡给同学玩。

- **要先学完**：31-files（读写文件）、24-string-plus（string 进阶（getline））
- **大约要多久**：约 1 节课
- **文件夹**：`stage6`，测试是 `test_stage6.cpp`

**关卡文件长这样**：关和关之间空一行；分号开头的一行是这一关的名字，不算地图。行开头的空格是地图的一部分，要留着。

```
;小试身手
########
#@  $ .#
########

;拐个弯
#######
…
```

**新的东西**：

- 文件名可以是 string 变量：第 31 课写的是 `ifstream in("score.txt");`，括号里也可以写一个 string 变量（不加引号）：`string f = "levels.txt";` 以后写 `ifstream file(f);`。`load_level` 的文件名就是交进来的 `name`。没有这个文件时打不开，`while (getline(in, line))` 一次也不转。
- `getline` 读到的一行不带换行，行开头的空格都留着；空行读到的就是 `""`。
- 关卡最大 20 行、20 列（`MAXN`）。自己画得更大，放不下：`play.cpp` 会提醒你是哪一关。
- 自己改 `levels.txt` 时，在 Windows 记事本里“另存为”，编码选“UTF-8”，不要选“带 BOM 的 UTF-8”：带 BOM 时第一行开头多出三个看不见的字符，名字那行就不再是分号开头了。

### `load_level`

```cpp
vector<string> load_level(string name, int k)
```

- 给它：关卡文件的名字 name，第几关 k（从 1 数）
- 还给你：第 k 关的地图，vector<string>；没有这个文件、没有第 k 关，都交回空的
- 关和关之间是空行，空几行都只算隔开；分号开头的一行是名字，不收
- 提示：用一个变量 n 数读到了第几关，一个变量 inside 记现在在不在一关里面

例子：

- `test_levels.txt 的第 1 关是 {"#####", "#@$.#", "#####"}`

### `count_levels`

```cpp
int count_levels(string name)
```

- 给它：关卡文件的名字 name
- 还给你：文件里一共几关；没有这个文件就是 0
- 提示：自己读一遍文件数段数，不要一关一关调用 load_level

例子：

- `test_levels.txt 一共 3 关`

**测试全过以后**：运行 `play.cpp`。关卡改从 `levels.txt` 读。打开它，照着格式加一关，再运行看看。

**网页版**：先编译 `api.cpp`，再用 Python 运行 `play_web.py`，浏览器会打开一个网页。关卡从 `levels.txt` 读，自己加的关卡网页上也能玩。

**做完了？想一想**：自己画一关加进 levels.txt：先在纸上想好怎么推，再运行 play.cpp 试试能不能过。

## 第 7 关：一关是一个对象

写一个 Level 类：一关的名字、地图和最好成绩放在一个对象里，成绩只记更好的。

- **要先学完**：32-classes（类（上））、33-classes-2（类（下））
- **大约要多久**：约 1 到 2 节课
- **文件夹**：`stage7`，测试是 `test_stage7.cpp`

**这一关开始用类**：前 6 关的函数都留着，`Level` 把一关的名字、地图和最好成绩装进一个对象。成绩要守规矩（只记更好的），所以放在 `private` 里，外面只用方法，接第 33 课的 `getFood`、`setFood`、`toString`。

**新的东西**：`to_string(12)` 交回 `"12"`。数要先变成 string 才能和 string 拼。`to_string` 要 C++11：老的 Dev-C++ 在“工具 → 编译选项”里加上 `-std=c++11`（新的 Dev-C++、VS Code 用不着）。

**中文由老师给**：文件上面“老师写好的”一段有三个名字，`toString` 直接拼它们，不用自己打中文，也就不会打错全角、半角冒号：`NOT_YET` 是 `"：还没过"`，`BEST_WORD` 是 `"：最好 "`，`STEPS_WORD` 是 `" 步"`。`sokoban.h` 要存成 UTF-8（老师发的文件就是）；中文注释显示成乱码时告诉老师，不要换个编码重新保存。

### `Level(t, m)`

```cpp
Level(string t, vector<string> m)
```

- 给它：这一关的名字 t，地图 m
- 还给你：一个新的 Level 对象：记下名字和地图，最好成绩 best 从 0 开始

例子：

- `Level lv("小试身手", {"#####", "#@$.#", "#####"});`

### `Level.getTitle`

```cpp
string getTitle()
```

- 给它：什么都不给
- 还给你：这一关的名字

例子：

- `lv.getTitle() 还 "小试身手"`

### `Level.getMap`

```cpp
vector<string> getMap()
```

- 给它：什么都不给
- 还给你：这一关的地图（vector<string>）

例子：

- `造的时候给的是什么地图，就交回什么`

### `Level.getBest`

```cpp
int getBest()
```

- 给它：什么都不给
- 还给你：最好成绩，最少几步；还没过是 0

例子：

- `刚造好的 Level，getBest() 还 0`

### `Level.setBest`

```cpp
void setBest(int steps)
```

- 给它：这次过关用了几步 steps
- 还给你：不交回东西；只记更好的成绩：steps 大于 0，而且还没过（best 是 0）或者比原来的少，才改 best

例子：

- `先 setBest(12)，再 setBest(15)，getBest() 还是 12；再 setBest(9)，变成 9`
- `setBest(0)、setBest(-3) 都不改`

### `Level.toString`

```cpp
string toString()
```

- 给它：什么都不给
- 还给你：一句介绍：还没过是 名字 + NOT_YET；过了是 名字 + BEST_WORD + 步数 + STEPS_WORD，步数用 to_string(best) 变成 string 再拼
- NOT_YET、BEST_WORD、STEPS_WORD 是文件上面老师给的，直接用

例子：

- `还没过时 lv.toString() 是 "小试身手：还没过"；最好 12 步时是 "小试身手：最好 12 步"`

### `Level.start`

```cpp
Game start()
```

- 给它：什么都不给
- 还给你：用这一关的地图开局的一盘游戏（前段的 Game）：调用 new_game

例子：

- `lv.start() 每次都是新的一盘，步数是 0`

**测试全过以后**：运行 `play.cpp`。标题显示每关的名字和这次打开以后的最好成绩（由你的 `Level` 记）。

**网页版**：先编译 `api.cpp`，再用 Python 运行 `play_web.py`，浏览器会打开一个网页。关卡名字和最好成绩显示在上面，由你的 `Level` 记。

**做完了？想一想**：setBest 为什么不让 0 和负数进来？如果让了，网页上会显示什么？

## 第 8 关：关卡包和最好成绩

把关卡文件整个读成一排 Level，最好成绩存进文件，下次打开还在。

- **要先学完**：33-classes-2（类（下））、31-files（读写文件）、25-reference（引用）、24-string-plus（string 进阶（substr））
- **大约要多久**：约 1 到 2 节课
- **文件夹**：`stage8`，测试是 `test_stage8.cpp`

### `load_title`

```cpp
string load_title(string name, int k)
```

- 给它：关卡文件的名字 name，第几关 k
- 还给你：第 k 关的名字：那一段里分号开头的一行，去掉分号（用 substr）；没有名字就交回 ""

例子：

- `test_levels.txt 第 1 关的名字是 "第一关"，第 2 关没有名字，交回 ""`

### `load_pack`

```cpp
vector<Level> load_pack(string name)
```

- 给它：关卡文件的名字 name
- 还给你：一排 Level（vector<Level>），第几个就是第几关
- 提示：用 count_levels 知道一共几关，用 load_title、load_level 拿到每关的名字和地图

例子：

- `load_pack("test_levels.txt") 有 3 个，第 1 个的 getTitle() 是 "第一关"`

### `save_best`

```cpp
void save_best(string name, vector<Level> pack)
```

- 给它：存档文件的名字 name，一排 Level
- 还给你：不交回东西；把每关的最好成绩写进文件，一关一行（还没过就写 0）

例子：

- `三关成绩是 12、0、30，文件就是三行：12、0、30`

### `load_best`

```cpp
void load_best(string name, vector<Level> &pack)
```

- 给它：存档文件的名字 name，一排 Level（引用：改的是外面那一排，第 25 课）
- 还给你：不交回东西；把存着的成绩读回来，第 i 行交给第 i 个 Level 的 setBest；没有存档就什么都不变

例子：

- `存档是 12、0、30，读回来以后第 1 关 getBest() 是 12，第 2 关还是 0`

**测试全过以后**：运行 `play.cpp`。最好成绩存进 `best.txt`，关掉再打开，成绩还在。

**网页版**：先编译 `api.cpp`，再用 Python 运行 `play_web.py`，浏览器会打开一个网页。最好成绩存进 `best.txt`，关掉再打开还在。

**做完了？想一想**：如果有人改了 levels.txt，在中间插了一关，best.txt 里的成绩会对不上哪几关？怎么办？
