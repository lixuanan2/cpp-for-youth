# 项目课：模块规则

默认简体中文。这里写“项目课”这个模块的规则。整个仓库有哪些模块见仓库最外层的 [AGENTS.md](../AGENTS.md)，基础课件的规则见 [basics/AGENTS.md](../basics/AGENTS.md)。

## 现状

- 第一个项目：井字棋，5 关，网址 `https://lixuanan2.github.io/cpp-for-youth/project/`。仿照大学里分阶段做的项目：一个项目拆成几关，每关加一样东西，做完一关能跑、能测，再做下一关。
- 老师接受了试点的 14 条假设（棋盘是 9 个字符的 string、函数名、5 关、电脑怎么下等），原稿在仓库外的 `~/Documents/project-research/pilot-tictactoe/README.md`。
- 开头要先学完基础课第 17 课（`17-function`）。时间估计没有在课上试过。
- 井字棋是入门作品，只用函数，千万不用 class 写，也不做 class 版（老师 2026-12-04 定）。
- 第二个项目：仓库小帮手（推箱子），8 关。第 1–5 关学完 `24-string-plus` 做，第 6 关学完 `31-files`，第 7、8 关学完 `33-classes-2`。设计稿在 `~/Documents/project-research/sokoban/design.md`。

## 不动 basics

- 做项目课不改 `basics/` 里的任何文件。
- 项目课的版式和样式自己管（`project/template/`），不用基础课的 `layouts.css`。
- 放映的外壳仍然只读 `basics/`：`page.html`、`theme.css`、`deck.js`、字体和 `site.json` 的 `ide`。这样画笔、白板、缩略图这些放映功能跟着基础课一起更新，不用另外维护一份；basics 的模板改了，CI 也会把项目课一起查一遍。
- 项目课的工具（`project/tools/`）和样式（`project/template/`）以 Python 课为准，从 `python-for-youth/project/` 同步过来。工具按 `site.json` 的 `language` 分 Python 和 C++，这里用的是 C++ 那一支。C++ 要的工具改动先在这里做好、检查通过，再告诉总控，由 Python 课并回去，免得下次同步时丢掉。
- `<项目>/stages.py` 两门课共用一种写法，C++ 的字段（`cpp_sig`、`cpp_body`、`needs_cpp`、`extra_cpp`、`note_cpp` 这些）只有 C++ 课用。

## 目录

下面的路径都从 `project/` 算起。每个项目一个文件夹（现在是 `tictactoe/` 和 `sokoban/`），这个项目的东西都放在里面；直接放在 `project/` 下的只有各个项目共用的工具、样式和生成结果。

- `site.json`：语言（`cpp`）、有哪些项目、基础课件的网址、页脚。
- `<项目>/stages.py`：每关的函数（名字、函数头、说明、占位、参考答案、答案页上的一句讲解 `say`，C++ 说法不同时写 `cpp_say`；长的答案用 `cpp_reveal` 分几步揭晓，每组写几行）、测试用例、要先学完哪几课，还有整个项目的标题、介绍、前端能玩什么、“想一想”、前端的试玩按键。改内容只改这里。`extra_cpp` 是这一关多发的补页，`note_cpp` 是写进开发文档这一关开头的一小段。
- `<项目>/slides.html`：课件里手写的页，每关只有“一起想”的在线 IDE 演示和小测。`<!-- @map -->`、`<!-- @run -->`、`<!-- @stage N -->`、`<!-- @answers N -->` 的位置由构建生成项目地图、怎么运行测试、第 N 关的开头和要写的函数、第 N 关每个函数的参考答案这几页。演示写在 `<pre class="code" data-demo>` 里，页面上只放 `main` 里面那几行，完整程序放在 `data-full`（“在 IDE 打开”带的就是它），输出写在同一页的 `<pre data-out>`。小测的 `data-right` 从 0 数，那一项的反馈以“答对了”开头。
- `<项目>/templates/`：老师给的文件。`play.cpp` 是终端版前端，`check.h` 是测试用的小工具，`extra-string-cell.md` 是第 2 关的补页。每关都另外发网页版前端：`api.cpp`（C++98，一行读一条命令，调用学生的一个函数，回一行 JSON；用 `#if STAGE` 只编进这一关和前几关的函数）、`play_web.py`（Python 标准库，只开 127.0.0.1，按关决定网页能做什么，要问学生的函数时发一行命令给编译好的 `api`）和 `web/`（网页和图片，和 Python 课的一样，只有第 1 关提示里的 `test_stage1.cpp` 和 `true`/`false` 不同）。网页只调用这一关和前几关的函数，后面几关的东西显示成灰色的“第 N 关解锁”，右边列出每个函数最近一次还了什么；每关多了什么写在 `stages.py` 的 `WEB_NOTES`，开发文档接在“测试全过以后”后面。哪一关多发哪些文件，写在 `stages.py` 那一关的 `extra_cpp` 里。
- `<项目>/draw_assets.py`：用标准库画 `templates/web/assets/` 里的棋盘和棋子，和 Python 课的一样。
- `<项目>/slide-images/`：课件里用的图片（“先看成品”的网页版截图，用 C++ 的第 5 关网页截的，右边写的是 `true`、`false`），构建复制到 `dist/<项目>/slides/`。
- `<项目>/answers/`：参考答案，构建生成，提交进仓库，给老师看，不进 `dist/` 的下载包。
- `template/`：项目课共用的样式。`layouts.css` 是课件的版式，`project.css` 是构建生成的页（地图、怎么运行、每关开头、答案）的样式，`site.css` 给项目地图、开发文档和首页。
- `tools/`：`build.py` 生成，`check.py` 和 `verify.py` 检查，`check_browser.mjs` 在 Chrome 里看课件和网页，`stagefiles.py` 生成每关的文件和开发文档。
- `dist/`：生成结果，提交进仓库，不要手改，发布到网站的 `/project/`。`dist/index.html` 是项目课首页；`dist/<项目>/` 里有项目地图 `index.html`、开发文档 `guide.html`、课件 `slides/index.html`，`download/` 是发给学生的每关文件夹和 zip（没有答案）。

## 版式

`<项目>/slides.html` 里手写的每页写一种版式，或者是自由页；页面上不写 `left`、`top`，`check.py` 会查。

- `lay-think` 一起想：`.editor` 放演示代码，`.slip` 放输出（在右边）。输出下面还有一句话时，把便签和这句话一起放进 `.side`。下面是 `.say` 和 `a.ide`。C++ 的演示比 Python 长，代码框照旧写 `--fs`。
- `lay-quiz` 小测：左边是 `.editor`，或者 `.pic`（放棋盘这类图）；`.quiz` 在右边，`.fb` 在左边下面。
- `lay-pair` 两栏：两个 `.col`，左栏按内容宽；一句话放在它说的那一栏里。
- 自由页 `class="slide free"`：位置本身就是内容的页，比如“同一组函数，两个画面”，用绝对定位写。

构建生成的页用 `project.css`，不用写版式。

## 学生拿到什么

- **开发文档是主要的东西**：一个项目一份，写清做什么、一共几关、每关的目标、要写的函数（名字、给什么、还什么、例子）、要先学完哪几课、怎么编译运行测试。由 `stages.py` 生成，每关的文件夹里都有同一份 `guide.md`，网站上是 `guide.html`。基础课没讲的小知识写在开发文档里，比如第 2 关“改 string 的一格”。
- **课件只给老师在大屏幕上讲**：项目地图、先看成品（终端版和网页版做完的样子）、怎么运行测试、每关一页开头、要写的函数，再加“一起想”的在线 IDE（cpp.sh）演示和小测。每关最后，每个函数一页参考答案：进页先盖着“先自己做完，再翻开对一对”，老师按 → 翻开（老师 2026-11-13 要的）。C++ 的 `computer_move` 一页放不下，按揭晓的步骤接着放第二页，行号接着数。
- **答案只在答案页**：下载包里没有答案（后几关的文件里带着前几关的答案，是故意的）。`check.py` 查每个函数有且只有一页答案、放在它那一关的最后，答案的代码在课件别处和下载包里都不出现。网上的课件学生也能翻到答案页，这只是减少接触，不是权限控制。
- **每关的文件夹**：`tictactoe.h`（学生写，里面已经带着前几关的参考答案）、`test_stageN.cpp`（老师的测试）、`check.h`、`play.cpp`（老师的前端）、`guide.md`，网页版前端（`api.cpp`、`play_web.py`、`web/`），第 2 关多一个补页。网页版要先编译这一关的 `api.cpp`，再用 Python 运行 `play_web.py`；学生写的函数一行都不用改。
- **参考答案简洁**：照学生的水平写，短、好读，只用标准库，不用高级的包。`check.py` 查每个答案函数不超过 20 行（只有 `}` 的行不算）；`verify.py` 查答案只用到学过的语法，C++98 和 C++11 都能编译。

## 命令

都在 `project/` 里运行：

```sh
python3 tools/build.py          # 生成 dist/ 和 answers/
python3 tools/check.py          # dist 是不是最新、有没有答案、演示输出、小测、链接
python3 tools/verify.py         # 每关：起始程序编译后测试干净地不过、答案全过、只用学过的、前端能玩，网页前端自检
node tools/check_browser.mjs    # 真实 Chrome 逐页看课件，截图在 .preview/；后面写项目名只查那几个
```

`check.py` 和 `verify.py` 要 g++（或用 `CXX` 指定别的编译器）。`check.py` 和 `check_browser.mjs` 全部通过时只打一行，失败才打详细内容。`check_browser.mjs` 每次通过后，把截图和上次在本机通过时的比（存在 `.check-shots/`，不进 Git），画面变了的页列在 `.preview/changed.txt`，只看清单里的截图。

CI 在 Ubuntu 和 Windows 上用 g++ 跑 `check.py` 和 `verify.py`；网页前端用 `play_web.py --selftest` 自检，每关都跑：先编译 `api.cpp`，不开浏览器，在 127.0.0.1 上照网页用的接口试这一关有的东西（第 1 关问每一格能不能下，第 2 关起两个人下、下满，第 3 关起谁赢了，第 5 关和电脑下完）；配答案都要对，配起始程序要回提示、不崩溃。只改了说明文字或首页时这一步跳过（规则在仓库最外层的 `AGENTS.md`）。浏览器按改动决定（规则在仓库最外层的 `.github/browser_plan.py`）：只改了某个项目的文件夹（`<项目>/`、`dist/<项目>/`），只查那个项目；改了 `template/`、`site.json`、`dist/index.html`、`tools/` 里的 `build.py`、`stagefiles.py`、`check_browser.mjs`，或者 basics 的模板、字体、`site.json`，查全部项目；只改了 `check.py`、`verify.py` 或说明，不开浏览器。都过了才发布到 `/project/`。

## 和基础课件的不同

- **代码在哪里跑：**项目代码在学生自己的电脑上编译和运行，编辑器不限（Dev-C++、VS Code 都行）。只有课件页上的演示用在线 IDE（cpp.sh）讲解。
- `basics/` 里说学生只用在线 IDE、不用 Dev-C++ 打开起始程序，那几条只管基础课件。项目课的代码在本地打开和运行。
- **谁写什么：**素材和显示画面的前端代码由老师提供，学生只写后端逻辑。
- **名字照抄：**开发文档里点名的函数（井字棋是 `can_put`、`put`、`line_owner`、`winner`、`is_full`、`turn`、`computer_move`，推箱子的见它的开发文档），学生必须用老师给的名字，一个字母也不能改，因为测试按这些名字调用。
- **什么时候用 class：**井字棋只用函数，数据放在 string、数组、结构体或 vector 里，不用 class 写，也不做 class 版。推箱子第 1–6 关也只用函数；第 7、8 关学完 `33-classes-2` 再做，只加一个 `Level` 类管关卡名字和最好成绩，不把整个游戏用 class 重做。测试调用老师点名的函数。
- **每个阶段做对没有：**用老师提供的测试文件判断，全部通过才算这一关做完。第一轮是行为测试，比如“下在 4 号格以后，棋盘第 4 格是 X”。
- **怎么发给学生：**起始程序包由老师下载，用 U 盘发给学生，一关一个文件夹。上课时学生不用上网下载任何东西。上一关没做完也能接着做。U 盘里放解压好的文件夹，不放 zip。

## 测试怎么写

- 测试不能要求学生另外安装东西，所以用老师随包发的 `check.h`：几个检查函数，失败时打印“应该是”和“你的是”，最后打“通过 几 / 几”。按 C++98 写，Dev-C++ 自带的 g++ 和 VS Code 都能编译。
- 怎么运行：打开 `test_stageN.cpp` 编译运行（Dev-C++ 按 F11），或者在这个文件夹里 `g++ test_stageN.cpp -o test_stageN`，再运行 `test_stageN`。`tictactoe.h` 没有 `main`，不能单独编译。
- 测试文件只调用开发文档里点名的函数。说明用中文写清检查的是什么。
- Windows 控制台的中文：`check.h` 和 `play.cpp` 开头把控制台换成 UTF-8。教室电脑上显示对不对，还要老师现场确认。

## 先学哪些基础课

每关写明要先学完哪几节基础课，用基础课件的文件夹名。井字棋从 `17-function` 开始；第 2 关还要 `18-scope`（参数是副本），第 3 关要 `12-array`，第 4 关要 `09-tally`。以后的项目：

- 二维的格子地图，要先学 `14-2d-array`。
- 用结构体存角色、物品的，要先学 `19-struct`；东西个数会变、用 vector 装的，要先学 `23-vector`。

## 以后的升级

- 基础课第 32、33 课讲 class。井字棋是入门作品，不用 class 重做（老师 2026-12-04 说：“用类写井字棋没必要”）。
- getter、setter 和 toString 在推箱子第 7、8 关的 `Level` 类里测，用 `toString()` 成员函数，名字照开发文档。学到类以后还会另做更高级的项目，到时候再定。

## 规划资料

- 规划研究放在仓库外的 `~/Documents/project-research`，老师同意后才把内容搬进来。井字棋的试点已经搬进来了（`tictactoe/`），原稿不改。

## 共用的规则

- 文字一律用中文，一律用相对路径。
- 不写“必做”“选做”“作业”这类字样，题目也不分等级。
- 真实学生的姓名、联系方式和成绩不进 Git，也不写进 Issue、PR 和评论。
