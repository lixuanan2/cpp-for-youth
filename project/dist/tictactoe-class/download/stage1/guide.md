# 井字棋（类版）：开发文档（C++）

## 我们要做什么

第一轮井字棋的第二遍：规则、关卡都一样，这回把棋盘画成一张图纸 Board，9 格放进 private，所有事都是这一盘棋自己的方法。分 5 关，最后能和电脑下。

**开始之前**：先学完基础课件的第 33 课 类（下）（`33-classes-2`），才能做第 1 关。每关还要先学完哪几课，见下面的表。

```
棋盘还是 9 格，放在 Board 的 cells 里，格子编号 0 到 8：

     0 | 1 | 2
    ---+---+---
     3 | 4 | 5
    ---+---+---
     6 | 7 | 8

'X' 和 'O' 是棋子，'.' 是空格。例如 Board b("X...O...."); 是 X 在 0 号格、O 在 4 号格。
```

**这一轮是一张图纸**：`class Board` 里，9 格放在 `private` 的 `cells` 里，外面只用方法，写 `b.cells` 会编译不过（第 33 课第 3 页）。

- 造一盘：`Board b("X...O....");`，构造函数把给的 9 格放进 `cells`。
- 方法里直接写 `cells`，就是这一盘的；叫这一盘的另一个方法，直接写名字，比如 `canPut(i)`，不用写点。
- 方法名照开发文档写，一个字母也不能改：老师的测试和前端按这些名字调用。
- 建议先做完第一轮井字棋（`../tictactoe/`）：规则、电脑怎么下都一样，这一轮只是换成图纸。

## 一关一关来

| 关 | 做什么 | 要写的方法 | 要先学完 |
| --- | --- | --- | --- |
| 1 | 这一格能下吗 | `Board`、`getCells`、`getCell`、`canPut` | 16-string、17-function、32-classes、33-classes-2 |
| 2 | 下一步棋 | `setCell`、`put` | 33-classes-2 |
| 3 | 谁赢了 | `lineOwner`、`winner` | 05-logic、12-array |
| 4 | 下满没有、轮到谁、画出来 | `isFull`、`turn`、`toString` | 09-tally、24-string-plus |
| 5 | 和电脑下 | `winsWith`、`computerMove` | 32-classes |

类名、方法名和参数必须照这份文档写，一个字母也不能改：老师的测试按这些名字检查。

## 每关的文件夹

每关一个文件夹（`stage1` 到 `stage5`），老师用 U 盘发。打开哪一关，就用编辑器打开那一个文件夹。

| 文件 | 谁写 | 做什么 |
| --- | --- | --- |
| `tictactoe.h` | **你** | 只改最下面“第 N 关：你来写”的部分；上面是前几关的参考答案，可以看、不用改 |
| `test_stageN.cpp` | 老师 | 检查你写对没有 |
| `check.h` | 老师 | 测试用的小工具 |
| `play.cpp` | 老师 | 测试全过以后用来玩 |
| `api.cpp`、`play_web.py`、`web/` | 老师 | 网页版前端，每关都有，和第一轮的网页一样：`api.cpp` 编译后造一盘 Board，调用你写的方法，`play_web.py`（Python）打开网页，`web/` 是网页和图片 |
| `guide.md` | 老师 | 就是这份开发文档 |

## 怎么运行测试

任选一种（下面的 N 换成第几关）：

- **Dev-C++**：文件 → 打开，选 `test_stageN.cpp`，按 F11（编译运行）。要打开的是测试文件，**不是** `tictactoe.h`（它没有 main，单独编译会出错）。改完 `tictactoe.h` 先保存，再回到测试文件按 F11。
- **VS Code**：File → Open Folder，选这个文件夹。打开 `test_stageN.cpp`，点右上角的 ▶（Run C/C++ File）。要先装好 C/C++ 扩展和 MinGW 编译器。
- **命令行**：在这个文件夹里输入 `g++ test_stageN.cpp -o test_stageN`，再输入 `test_stageN`。

怎么看结果：每条一行，`[对]` 或 `[错]`；错的会写“应该是”和“你的是”。最后一行“通过 几 / 几”。

如果编译出错，说找不到某个函数：多半是函数名写错了，或者 `tictactoe.h` 不在同一个文件夹里。如果中文显示成乱码，告诉老师（教室电脑的设置问题，不是你写错了）。

## 第 1 关：这一格能下吗

画一张棋盘的图纸 Board：造的时候放进 9 格，会交出 9 格、交出一格，会说一格能不能下。

- **要先学完**：16-string（string 字符串入门（下标））、17-function（函数定义与调用）、32-classes（类（上）：图纸、构造函数、成员函数）、33-classes-2（类（下）：private、getter）
- **大约要多久**：约 1 节课（45 分钟）：其中 10 分钟认识图纸和怎么运行测试
- **文件夹**：`stage1`，测试是 `test_stage1.cpp`

### `Board`

```cpp
Board(string c)
```

- 造一盘棋：给它 9 个字符，放进 cells

例子：

- `Board b("X...O....");  以后 b.getCells() 还 "X...O...."`

### `getCells`

```cpp
string getCells()
```

- getter：把 9 格原样交出来

例子：

- `Board("X...O....") 的 getCells() 还 "X...O...."`

### `getCell`

```cpp
char getCell(int i)
```

- getter：交出第 i 格
- 不在 0 到 8 就交回 '?'

例子：

- `Board("X...O....") 的 getCell(0) 还 'X'，getCell(9) 还 '?'`

### `canPut`

```cpp
bool canPut(int i)
```

- 第 i 格能不能下：i 在 0 到 8，而且 cells[i] 是 '.'

例子：

- `Board(".........") 的 canPut(4) 还 true，canPut(9) 还 false`

**测试全过以后**：运行 `play.cpp`。第 1 关能做的不多：输入格子编号，看你的 `canPut` 怎么说。棋盘是老师用你的 `getCell` 一格一格画的。

**网页版**：先编译 `api.cpp`，再用 Python 运行 `play_web.py`，浏览器会打开一个网页。每一格都标出你的 `canPut` 说能不能下（✓ 能下，✗ 不能下），还能试试棋盘外面的 -1 号、9 号格。编译 `api.cpp`：Dev-C++ 打开它按 F9，或者在这个文件夹里输入 `g++ api.cpp -o api`；运行 `play_web.py` 要先装 Python，在这个文件夹里输入 `python play_web.py`。每一关的文件夹都要重新编译一次 `api.cpp`。网页上的命令名还是第一轮的（can_put 这些），`api.cpp` 把它们接到你的方法上。

**做完了？想一想**：getCell 和 getCells 都是 getter。为什么不干脆把 cells 放进 public，让外面直接读？

## 第 2 关：下一步棋

写 setter setCell：先检查，合理才改一格；再写 put：能下才下，交回下没下成。

- **要先学完**：33-classes-2（类（下）：setter 先检查再改，成员函数里叫另一个成员函数）
- **大约要多久**：约 1 节课
- **文件夹**：`stage2`，测试是 `test_stage2.cpp`

### `setCell`

```cpp
void setCell(int i, char who)
```

- setter：先检查，合理才改第 i 格
- 合理：i 在 0 到 8，who 是 'X'、'O' 或 '.'；不合理就整个不改

例子：

- `setCell(4, 'X') 以后 getCells() 是 "....X...."；setCell(9, 'X') 不改`

### `put`

```cpp
bool put(int i, char who)
```

- 下一步棋：能下（canPut）就用 setCell 放上 who，交回 true；不能下就不改，交回 false
- who 只会是 'X' 或 'O'

例子：

- `Board("X........") 的 put(0, 'O') 还 false，put(8, 'O') 还 true`

**测试全过以后**：运行 `play.cpp`。两个人可以轮流下了，但程序还不会判断输赢。

**网页版**：先编译 `api.cpp`，再用 Python 运行 `play_web.py`，浏览器会打开一个网页。点格子就能下棋，棋子是你的 `put` 放上去的。两个人轮流下，还不会判断输赢。

**做完了？想一想**：如果 put 不走 setCell，自己写 cells[i] = who，测试还能过吗？这样有什么不好？

## 第 3 关：谁赢了

先写一个查“一条线”的小方法，再用它查全部 8 条线，找出赢家。

- **要先学完**：05-logic（逻辑运算与复合条件（&&））、12-array（一维数组入门）
- **大约要多久**：约 1 节课
- **文件夹**：`stage3`，测试是 `test_stage3.cpp`

### `lineOwner`

```cpp
char lineOwner(int a, int b, int c)
```

- 一条线上的三格 a、b、c：都是 'X' 还 'X'，都是 'O' 还 'O'，不然还 '.'

例子：

- `Board("XXX......") 的 lineOwner(0, 1, 2) 还 'X'`

### `winner`

```cpp
char winner()
```

- 赢的一方 'X' 或 'O'；没人赢就还 '.'
- 一共 8 条线：横 0 1 2、3 4 5、6 7 8；竖 0 3 6、1 4 7、2 5 8；斜 0 4 8、2 4 6

例子：

- `Board("OOO.X.X..") 的 winner() 还 'O'`

**测试全过以后**：运行 `play.cpp`。两个人可以对战了，有人连成一条线就结束。

**网页版**：先编译 `api.cpp`，再用 Python 运行 `play_web.py`，浏览器会打开一个网页。连成一条线就赢：`winner` 说谁赢了，`lineOwner` 找出那条线，网页让它亮起来，还会记比分。

**做完了？想一想**：如果棋盘上 X 和 O 都连成了一条线（真实对局不会这样），你的 winner 会还谁？为什么？

## 第 4 关：下满没有、轮到谁、画出来

数一数：下满没有、轮到谁；再写 toString，把棋盘拼成三行交回去。

- **要先学完**：09-tally（累加和计数）、24-string-plus（string 进阶（+ 拼起来））
- **大约要多久**：约 1 节课
- **文件夹**：`stage4`，测试是 `test_stage4.cpp`

### `isFull`

```cpp
bool isFull()
```

- 9 格都下满了吗（一个 '.' 都没有）

例子：

- `Board("XOXXOOOXX") 的 isFull() 还 true`

### `turn`

```cpp
char turn()
```

- 现在轮到谁：X 和 O 一样多轮到 'X'，X 多一个轮到 'O'

例子：

- `Board("X........") 的 turn() 还 'O'`

### `toString`

```cpp
string toString()
```

- toString：把 9 格拼成三行交回去，每行 3 格，中间用 "\n" 换行
- "\n" 是写在字符串里的换行：cout << "ab\ncd"; 出来是两行

例子：

- `Board("X.O.X...O") 的 toString() 还 "X.O\n.X.\n..O"`

**测试全过以后**：运行 `play.cpp`。轮到谁、下满没有，都用你自己写的方法来管了；棋盘下面还打出你的 `toString`。

**网页版**：先编译 `api.cpp`，再用 Python 运行 `play_web.py`，浏览器会打开一个网页。“轮到 X”“平局”改由你的 `turn` 和 `isFull` 说了算。`play.cpp` 的棋盘下面，多打出你的 `toString` 交回的三行。

**做完了？想一想**：toString 想画成第一轮终端版那样带竖线和横线的，要怎么拼？（改完以后 toString 的测试会不通过，这是正常的，想完改回来。）

## 第 5 关：和电脑下

先写“试一步”：在抄出来的一盘上下一步，看会不会赢；再用它让电脑选一格。

- **要先学完**：32-classes（类（上）：Pet c = a 抄出新的一只（第 7 页））
- **大约要多久**：约 1 节课
- **文件夹**：`stage5`，测试是 `test_stage5.cpp`

### `winsWith`

```cpp
bool winsWith(int i, char who)
```

- 试一步：在抄出来的一盘上，第 i 格下 who，交回会不会赢
- 只试，不改自己的棋盘：用构造函数照 cells 再造一盘，在新的那盘上下

例子：

- `Board("XX.OO....") 的 winsWith(2, 'X') 还 true，winsWith(5, 'X') 还 false`

### `computerMove`

```cpp
int computerMove()
```

- 电脑替轮到的那一方选一格，交回编号 0 到 8（棋盘没下完、也没人赢）
- 按顺序想：1. 能赢就下那里；2. 对方下了就赢的格子，堵住；3. 都没有，下编号最小的空格；有几格就选编号最小的
- 提示：没学 break，可以先让答案等于 -1，找到了再改

例子：

- `Board("XX.OO....") 的 computerMove() 还 2`

**测试全过以后**：运行 `play.cpp`。选 2 或 3 就可以和电脑下！试试能不能赢它。

**网页版**：先编译 `api.cpp`，再用 Python 运行 `play_web.py`，浏览器会打开一个网页。“你先下”“电脑先下”两个按钮解锁了：电脑的每一步都是你的 `computerMove` 选的。

**做完了？想一想**：让电脑在“要赢”“要堵”都没有的时候，先抢中间的 4 号格。电脑会不会更难打败？（改完以后测试最后几条会不通过，这是正常的，想完改回来。）
