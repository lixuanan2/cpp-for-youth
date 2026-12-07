# 补页：结构体交进去、交回来

第 1 关开始就要用。第 19 课学过把几样东西装进一张“卡片”（结构体）；这一页学把整张卡片**交给函数**，函数改好了再**交回来**。

## 1. 先回想两件事

- 第 18 课：交给函数的是一份**副本**。想让 `n` 变，要写 `n = f(n);` 把结果接回来。
- 第 19 课的小测：`Record b = a;` 是把整张卡片**抄一份**，改 `b.score` 不影响 `a`。

结构体交给函数，就是这两件事合在一起。

## 2. 交进去，改好了交回来

```cpp
#include <iostream>
using namespace std;

struct Card {
    int id;
    int score;
};

Card add_bonus(Card c) {
    c.score = c.score + 5;
    return c;              // 把改好的副本交回去
}

int main() {
    Card a = {101, 85};
    a = add_bonus(a);      // 接回来：a.score 变成 90
    cout << a.id << " " << a.score << endl;
    return 0;
}
```

输出：

```
101 90
```

要记住三点：
- 参数可以是结构体：`Card add_bonus(Card c)`，函数里用 `c.score`。
- 返回值也可以是结构体：函数名前面写 `Card`，最后 `return c;`。
- 交进去的是一份**副本**。函数里改的是副本，所以一定要 `a = add_bonus(a);` 接回来。

## 3. 不接回来会怎样

```cpp
Card a = {101, 85};
add_bonus(a);              // 没接：改的是副本，a.score 还是 85
cout << a.score << endl;   // 85
```

## 4. 推箱子里的函数都是这个样子

一盘游戏是一个结构体 `Game`（老师写在 `sokoban.h` 上面）。每个函数都“交进来一盘，改好了交回去”：

```cpp
Game g = new_game(lines);
g = move(g, 'U');          // 往上走一步，接回来
g = move(g, 'R');          // 再往右走一步，接回来
```

`Game` 里面还有数组（地图），整盘交进去、交回来时，数组也跟着整个抄一份。

## 5. 小练习（先想，再翻到最下面看答案）

1. 下面的程序输出什么？

```cpp
Card tick(Card c) {
    c.score = c.score + 1;
    return c;
}

int main() {
    Card a = {1, 0};
    a = tick(a);
    tick(a);
    a = tick(a);
    cout << a.score << endl;
    return 0;
}
```

2. 函数 `Card reset(Card c)` 要把分数改成 0 再交回来，`main` 里怎么写才能让 `a` 的分数真的变成 0？

&nbsp;

&nbsp;

&nbsp;

答案：1. `2`（中间那次 `tick(a);` 没接回来，不算）；2. `a = reset(a);`。
