# 补页：函数造一张卡片、挑一张卡片

第 4 关开始用。第 19 课学过把几样东西装进一张“卡片”（结构体）。这一页学两件事：
- 在函数里**造一张新卡片**，填好再交回来；
- 把**两张卡片**交给函数，交回其中一张。

## 1. 先回想两件事

- 第 18 课：交给函数的是一份**副本**，函数交回来的东西要用 `=` 接住。
- 第 19 课：卡片里每一样用 `.` 拿，`c.score`；`Record b = a;` 是把整张卡片**抄一份**。

## 2. 在函数里造一张新卡片

```cpp
#include <iostream>
#include <string>
using namespace std;

struct Card {
    string name;
    int score;
};

Card make_card(string name, int score) {
    Card c;                // 先造一张空卡片
    c.name = name;         // 一样一样填好
    c.score = score;
    return c;              // 整张交回去
}

int main() {
    Card a = make_card("小明", 90);
    cout << a.name << " " << a.score << endl;
    return 0;
}
```

输出：

```
小明 90
```

要记住两点：
- 返回值可以是结构体：函数名前面写 `Card`，最后 `return c;`。
- 外面用一张卡片接住：`Card a = make_card(...);`。

## 3. 两张卡片交进去，交回其中一张

```cpp
Card better(Card a, Card b) {
    if (a.score >= b.score) {
        return a;          // 前一张分高，或者一样高，交回前一张
    }
    return b;              // 不然交回后一张
}
```

在循环里一张一张比，手里一直拿着“到现在最好的一张”：

```cpp
Card best = make_card("小明", 80);
best = better(best, make_card("小红", 95));
best = better(best, make_card("小刚", 90));
cout << best.name << endl;     // 小红
```

这和第 10 课找最大值一样：先拿第一个当最好的，后面的比它好就换。只是这回比的是卡片里的 `score`，换的是整张卡片。

## 4. 密码小队里

破解报告是一张卡片 `Report`（老师写在 `cipher.h` 上面）：

```cpp
struct Report {
    int key;        // 猜的钥匙
    string plain;   // 用这把钥匙解出来的话
    int score;      // 这句话得几分
};
```

第 4 关的三个函数正好是上面这两件事：
- `make_report(text, k)`：造一张报告，填好钥匙、解出来的话、分数，交回来。
- `better(a, b)`：两张报告谁分高交回谁。
- `crack(text)`：先拿钥匙 0 的报告当最好的，再把钥匙 1 到 25 的报告一张一张交给 `better` 和它比，每次都用 `=` 接回来。

## 5. 小练习（先想，再翻到最下面看答案）

1. 下面输出什么？

```cpp
Card best = make_card("小明", 80);
best = better(best, make_card("小红", 95));
best = better(best, make_card("小刚", 95));
cout << best.name << endl;
```

2. 如果 `better` 里写成 `if (a.score > b.score)`，第 1 题输出什么？

&nbsp;

&nbsp;

&nbsp;

答案：
1. `小红`。小刚和小红一样 95 分，一样高分留前一张。
2. `小刚`。写成 `>`，一样高分就交回后一张。密码小队的 `best_key`、`crack` 要的是“一样高分留小的钥匙”，也就是一样高分留前一张。
