# 井字棋（类版）：用一张图纸 Board 把第一轮的井字棋重做一遍。设计见总控笔记《设计-C++井字棋类版》。
# project/tools/build.py 读这个文件。和第一轮（../tictactoe/stages.py）同一种写法，多了 PROJECT["class"]：
# 每个“函数”是 Board 的一个方法，测试先造一盘 Board，再按顺序调方法，比最后一个的结果（"str" 是 toString()）。
# 这个仓库只做 C++，py_ 那几项只是占位，Python 课有自己的一份。

WEB_CPP = ["api.cpp", "play_web.py", "web/index.html", "web/assets/board.png", "web/assets/o.png", "web/assets/x.png"]
WEB_PY = []

STAGES = [
    {
        "id": 1,
        "title": '这一格能下吗',
        "minutes": '约 1 节课（45 分钟）：其中 10 分钟认识图纸和怎么运行测试',
        "extra_cpp": WEB_CPP,
        "extra_py": WEB_PY,
        "needs_py": [],
        "needs_cpp": ['16-string string 字符串入门（下标）', '17-function 函数定义与调用', '32-classes 类（上）：图纸、构造函数、成员函数', '33-classes-2 类（下）：private、getter'],
        "goal": '画一张棋盘的图纸 Board：造的时候放进 9 格，会交出 9 格、交出一格，会说一格能不能下。',
        "functions": [{'name': '__init__', 'cpp_name': 'Board', 'say': '造的时候，把给的 9 格放进这一盘自己的 cells。', 'cpp_say': '造的时候，把给的 9 格放进这一盘自己的 cells。', 'py_sig': '    def __init__(self):', 'cpp_sig': '    Board(string c) {', 'doc': ['造一盘棋：给它 9 个字符，放进 cells', '例子：Board b("X...O....");  以后 b.getCells() 还 "X...O...."'], 'py_stub': ['        return None'], 'cpp_stub': ['        cells = ".........";'], 'py_body': ['        return None'], 'cpp_body': ['        cells = c;']}, {'name': 'get_cells', 'cpp_name': 'getCells', 'say': 'getter 只交出来，不改。', 'cpp_say': 'getter 只交出来，不改。', 'py_sig': '    def get_cells(self):', 'cpp_sig': '    string getCells() {', 'doc': ['getter：把 9 格原样交出来', '例子：Board("X...O....") 的 getCells() 还 "X...O...."'], 'py_stub': ['        return None'], 'cpp_stub': ['        return "";'], 'py_body': ['        return None'], 'cpp_body': ['        return cells;']}, {'name': 'get_cell', 'cpp_name': 'getCell', 'say': '先查 i 在不在 0 到 8，再看 cells[i]。', 'cpp_say': '先查 i 在不在 0 到 8，再看 cells[i]。', 'py_sig': '    def get_cell(self):', 'cpp_sig': '    char getCell(int i) {', 'doc': ['getter：交出第 i 格', "不在 0 到 8 就交回 '?'", '例子：Board("X...O....") 的 getCell(0) 还 \'X\'，getCell(9) 还 \'?\''], 'py_stub': ['        return None'], 'cpp_stub': ["        return '.';"], 'py_body': ['        return None'], 'cpp_body': ['        if (i < 0 || i > 8) {', "            return '?';", '        }', '        return cells[i];']}, {'name': 'can_put', 'cpp_name': 'canPut', 'say': '和第一轮的 can_put 一样，只是棋盘不用交进来：它就是这一盘的 cells。', 'cpp_say': '和第一轮的 can_put 一样，只是棋盘不用交进来：它就是这一盘的 cells。', 'py_sig': '    def can_put(self):', 'cpp_sig': '    bool canPut(int i) {', 'doc': ["第 i 格能不能下：i 在 0 到 8，而且 cells[i] 是 '.'", '例子：Board(".........") 的 canPut(4) 还 true，canPut(9) 还 false'], 'py_stub': ['        return None'], 'cpp_stub': ['        return false;'], 'py_body': ['        return None'], 'cpp_body': ['        if (i < 0 || i > 8) {', '            return false;', '        }', "        return cells[i] == '.';"]}],
        "tests": [('X...O....', [('get_cells', [])], 'X...O....', '造的时候给的 9 格，getCells 原样交出来'), ('.........', [('get_cells', [])], '.........', '空棋盘的 getCells'), ('X...O....', [('get_cell', [0])], ('c', 'X'), 'getCell(0) 是 X'), ('X...O....', [('get_cell', [4])], ('c', 'O'), 'getCell(4) 是 O'), ('X...O....', [('get_cell', [1])], ('c', '.'), 'getCell(1) 是空格'), ('X...O....', [('get_cell', [9])], ('c', '?'), "没有 9 号格，getCell 还 '?'"), ('X...O....', [('get_cell', [-1])], ('c', '?'), "没有 -1 号格，getCell 还 '?'"), ('.........', [('can_put', [4])], True, '空棋盘的 4 号格可以下'), ('X........', [('can_put', [0])], False, '0 号格已经有 X，不能下'), ('XOXOXOXO.', [('can_put', [8])], True, '只剩 8 号格是空的，可以下'), ('.........', [('can_put', [9])], False, '没有 9 号格，不能下'), ('.........', [('can_put', [-1])], False, '没有 -1 号格，不能下')],
    },
    {
        "id": 2,
        "title": '下一步棋',
        "minutes": '约 1 节课',
        "extra_cpp": WEB_CPP,
        "extra_py": WEB_PY,
        "needs_py": [],
        "needs_cpp": ['33-classes-2 类（下）：setter 先检查再改，成员函数里叫另一个成员函数'],
        "goal": '写 setter setCell：先检查，合理才改一格；再写 put：能下才下，交回下没下成。',
        "functions": [{'name': 'set_cell', 'cpp_name': 'setCell', 'say': '检查只写在 setCell 里，谁要改格子都得走它（第 33 课）。', 'cpp_say': '检查只写在 setCell 里，谁要改格子都得走它（第 33 课）。', 'py_sig': '    def set_cell(self):', 'cpp_sig': '    void setCell(int i, char who) {', 'doc': ['setter：先检查，合理才改第 i 格', "合理：i 在 0 到 8，who 是 'X'、'O' 或 '.'；不合理就整个不改", '例子：setCell(4, \'X\') 以后 getCells() 是 "....X...."；setCell(9, \'X\') 不改'], 'py_stub': ['        return None'], 'cpp_stub': ['        // 先检查，合理才改。现在什么也不做'], 'py_body': ['        return None'], 'cpp_body': ["        if (i >= 0 && i <= 8 && (who == 'X' || who == 'O' || who == '.')) {", '            cells[i] = who;', '        }']}, {'name': 'put', 'cpp_name': 'put', 'say': '成员函数里叫这一盘的 canPut、setCell，直接写名字，不用写点。', 'cpp_say': '成员函数里叫这一盘的 canPut、setCell，直接写名字，不用写点。', 'py_sig': '    def put(self):', 'cpp_sig': '    bool put(int i, char who) {', 'doc': ['下一步棋：能下（canPut）就用 setCell 放上 who，交回 true；不能下就不改，交回 false', "who 只会是 'X' 或 'O'", '例子：Board("X........") 的 put(0, \'O\') 还 false，put(8, \'O\') 还 true'], 'py_stub': ['        return None'], 'cpp_stub': ['        return false;'], 'py_body': ['        return None'], 'cpp_body': ['        if (!canPut(i)) {', '            return false;', '        }', '        setCell(i, who);', '        return true;']}],
        "tests": [('.........', [('set_cell', [4, ('c', 'X')]), ('get_cells', [])], '....X....', "setCell(4, 'X') 改了 4 号格"), ('.........', [('set_cell', [0, ('c', 'O')]), ('get_cells', [])], 'O........', "setCell(0, 'O') 改了 0 号格"), ('.........', [('set_cell', [9, ('c', 'X')]), ('get_cells', [])], '.........', 'setCell(9, …)：没有 9 号格，整个不改'), ('.........', [('set_cell', [-1, ('c', 'X')]), ('get_cells', [])], '.........', 'setCell(-1, …)：整个不改'), ('.........', [('set_cell', [0, ('c', 'A')]), ('get_cells', [])], '.........', "只能放 X、O 或 '.'，A 整个不改"), ('X........', [('set_cell', [0, ('c', '.')]), ('get_cells', [])], '.........', "setCell 放 '.' 能清掉一格"), ('X........', [('put', [0, ('c', 'O')])], False, '0 号格有子，put 交回 false'), ('X........', [('put', [0, ('c', 'O')]), ('get_cells', [])], 'X........', 'put 不成，棋盘不变'), ('X........', [('put', [8, ('c', 'O')])], True, '8 号格空着，put 交回 true'), ('X........', [('put', [8, ('c', 'O')]), ('get_cells', [])], 'X.......O', 'put 成了，8 号格是 O'), ('XO.XO....', [('put', [6, ('c', 'X')]), ('get_cells', [])], 'XO.XO.X..', '下完以后其他格子都不变')],
    },
    {
        "id": 3,
        "title": '谁赢了',
        "minutes": '约 1 节课',
        "extra_cpp": WEB_CPP,
        "extra_py": WEB_PY,
        "needs_py": [],
        "needs_cpp": ['05-logic 逻辑运算与复合条件（&&）', '12-array 一维数组入门'],
        "goal": '先写一个查“一条线”的小方法，再用它查全部 8 条线，找出赢家。',
        "functions": [{'name': 'line_owner', 'cpp_name': 'lineOwner', 'say': '先看第一格不是空的，再看三格一样。', 'cpp_say': '先看第一格不是空的，再看三格一样。', 'py_sig': '    def line_owner(self):', 'cpp_sig': '    char lineOwner(int a, int b, int c) {', 'doc': ["一条线上的三格 a、b、c：都是 'X' 还 'X'，都是 'O' 还 'O'，不然还 '.'", '例子：Board("XXX......") 的 lineOwner(0, 1, 2) 还 \'X\''], 'py_stub': ['        return None'], 'cpp_stub': ["        return '.';"], 'py_body': ['        return None'], 'cpp_body': ["        if (cells[a] != '.' && cells[a] == cells[b] && cells[b] == cells[c]) {", '            return cells[a];', '        }', "        return '.';"]}, {'name': 'winner', 'cpp_name': 'winner', 'say': "8 条线的 lineOwner 放进一个 char 数组，再找出不是 '.' 的那个。", 'cpp_say': "8 条线的 lineOwner 放进一个 char 数组，再找出不是 '.' 的那个。", 'py_sig': '    def winner(self):', 'cpp_sig': '    char winner() {', 'doc': ["赢的一方 'X' 或 'O'；没人赢就还 '.'", '一共 8 条线：横 0 1 2、3 4 5、6 7 8；竖 0 3 6、1 4 7、2 5 8；斜 0 4 8、2 4 6', '例子：Board("OOO.X.X..") 的 winner() 还 \'O\''], 'py_stub': ['        return None'], 'cpp_stub': ["        return '.';"], 'py_body': ['        return None'], 'cpp_body': ['        char owners[8] = {lineOwner(0, 1, 2), lineOwner(3, 4, 5), lineOwner(6, 7, 8),', '                          lineOwner(0, 3, 6), lineOwner(1, 4, 7), lineOwner(2, 5, 8),', '                          lineOwner(0, 4, 8), lineOwner(2, 4, 6)};', "        char result = '.';", '        for (int k = 0; k < 8; k++) {', "            if (owners[k] != '.') {", '                result = owners[k];', '            }', '        }', '        return result;']}],
        "tests": [('XXX......', [('line_owner', [0, 1, 2])], ('c', 'X'), '0 1 2 三格都是 X'), ('XXO......', [('line_owner', [0, 1, 2])], ('c', '.'), '0 1 2 不一样，没人占'), ('.........', [('line_owner', [0, 1, 2])], ('c', '.'), '三格都是空的，不算谁占'), ('O..O..O..', [('line_owner', [0, 3, 6])], ('c', 'O'), '0 3 6 三格都是 O'), ('OOO.X.X..', [('winner', [])], ('c', 'O'), '第一横排 O 赢'), ('...XXX.O.', [('winner', [])], ('c', 'X'), '第二横排 X 赢'), ('O.XO.XX..', [('winner', [])], ('c', '.'), '差一点但没人赢'), ('......XXX', [('winner', [])], ('c', 'X'), '最下面一横排 X 赢'), ('O..O..O..', [('winner', [])], ('c', 'O'), '左边一竖 0 3 6 O 赢'), ('.X..X..X.', [('winner', [])], ('c', 'X'), '中间一竖 1 4 7 X 赢'), ('..O..O..O', [('winner', [])], ('c', 'O'), '右边一竖 2 5 8 O 赢'), ('X...X...X', [('winner', [])], ('c', 'X'), '斜线 0 4 8 X 赢'), ('..O.O.O..', [('winner', [])], ('c', 'O'), '斜线 2 4 6 O 赢'), ('XOXXOOOXX', [('winner', [])], ('c', '.'), '下满了也没人赢，是平局')],
    },
    {
        "id": 4,
        "title": '下满没有、轮到谁、画出来',
        "minutes": '约 1 节课',
        "extra_cpp": WEB_CPP,
        "extra_py": WEB_PY,
        "needs_py": [],
        "needs_cpp": ['09-tally 累加和计数', '24-string-plus string 进阶（+ 拼起来）'],
        "goal": '数一数：下满没有、轮到谁；再写 toString，把棋盘拼成三行交回去。',
        "functions": [{'name': 'is_full', 'cpp_name': 'isFull', 'say': '找到一个空格就是没满。', 'cpp_say': '找到一个空格就是没满。', 'py_sig': '    def is_full(self):', 'cpp_sig': '    bool isFull() {', 'doc': ["9 格都下满了吗（一个 '.' 都没有）", '例子：Board("XOXXOOOXX") 的 isFull() 还 true'], 'py_stub': ['        return None'], 'cpp_stub': ['        return false;'], 'py_body': ['        return None'], 'cpp_body': ['        for (int i = 0; i < 9; i++) {', "            if (cells[i] == '.') {", '                return false;', '            }', '        }', '        return true;']}, {'name': 'turn', 'cpp_name': 'turn', 'say': '数 X 和 O 各几个，和第一轮一样。', 'cpp_say': '数 X 和 O 各几个，和第一轮一样。', 'py_sig': '    def turn(self):', 'cpp_sig': '    char turn() {', 'doc': ["现在轮到谁：X 和 O 一样多轮到 'X'，X 多一个轮到 'O'", '例子：Board("X........") 的 turn() 还 \'O\''], 'py_stub': ['        return None'], 'cpp_stub': ["        return 'X';"], 'py_body': ['        return None'], 'cpp_body': ['        int x = 0, o = 0;', '        for (int i = 0; i < 9; i++) {', "            if (cells[i] == 'X') {", '                x++;', '            }', "            if (cells[i] == 'O') {", '                o++;', '            }', '        }', '        if (x == o) {', "            return 'X';", '        }', "        return 'O';"]}, {'name': 'to_string', 'cpp_name': 'toString', 'say': '一格一格拼，第 2、5 格后面拼一个 "\\n"。只拼文字，不用 to_string。', 'cpp_say': '一格一格拼，第 2、5 格后面拼一个 "\\n"。只拼文字，不用 to_string。', 'py_sig': '    def to_string(self):', 'cpp_sig': '    string toString() {', 'doc': ['toString：把 9 格拼成三行交回去，每行 3 格，中间用 "\\n" 换行', '"\\n" 是写在字符串里的换行：cout << "ab\\ncd"; 出来是两行', '例子：Board("X.O.X...O") 的 toString() 还 "X.O\\n.X.\\n..O"'], 'py_stub': ['        return None'], 'cpp_stub': ['        return cells;'], 'py_body': ['        return None'], 'cpp_body': ['        string picture = "";', '        for (int i = 0; i < 9; i++) {', '            picture = picture + cells[i];', '            if (i == 2 || i == 5) {', '                picture = picture + "\\n";', '            }', '        }', '        return picture;']}],
        "tests": [('.........', [('is_full', [])], False, '空棋盘没下满'), ('XOXXOOOXX', [('is_full', [])], True, '9 格都有子，下满了'), ('XOXXOOOX.', [('is_full', [])], False, '还剩 8 号格，没下满'), ('.........', [('turn', [])], ('c', 'X'), '开局 X 先下'), ('X........', [('turn', [])], ('c', 'O'), 'X 下了一步，轮到 O'), ('XO.......', [('turn', [])], ('c', 'X'), '一人一步，轮到 X'), ('XOXOXO...', [('turn', [])], ('c', 'X'), '各三步，轮到 X'), ('X.O.X...O', [('str', [])], 'X.O\n.X.\n..O', 'toString 交回三行'), ('.........', [('str', [])], '...\n...\n...', '空棋盘也是三行'), ('XOXXOOOXX', [('str', [])], 'XOX\nXOO\nOXX', '下满的棋盘')],
    },
    {
        "id": 5,
        "title": '和电脑下',
        "minutes": '约 1 节课',
        "extra_cpp": WEB_CPP,
        "extra_py": WEB_PY,
        "needs_py": [],
        "needs_cpp": ['32-classes 类（上）：Pet c = a 抄出新的一只（第 7 页）'],
        "goal": '先写“试一步”：在抄出来的一盘上下一步，看会不会赢；再用它让电脑选一格。',
        "functions": [{'name': 'wins_with', 'cpp_name': 'winsWith', 'say': '照 cells 再造一盘，在新的那盘上下，自己这一盘不动。', 'cpp_say': '照 cells 再造一盘，在新的那盘上下，自己这一盘不动。', 'py_sig': '    def wins_with(self):', 'cpp_sig': '    bool winsWith(int i, char who) {', 'doc': ['试一步：在抄出来的一盘上，第 i 格下 who，交回会不会赢', '只试，不改自己的棋盘：用构造函数照 cells 再造一盘，在新的那盘上下', '例子：Board("XX.OO....") 的 winsWith(2, \'X\') 还 true，winsWith(5, \'X\') 还 false'], 'py_stub': ['        return None'], 'cpp_stub': ['        return false;'], 'py_body': ['        return None'], 'cpp_body': ['        Board t(cells);', '        t.put(i, who);', '        return t.winner() == who;']}, {'name': 'computer_move', 'cpp_name': 'computerMove', 'say': '和第一轮的顺序一样，试一步交给 winsWith。', 'cpp_say': '和第一轮的顺序一样，试一步交给 winsWith。', 'py_sig': '    def computer_move(self):', 'cpp_sig': '    int computerMove() {', 'doc': ['电脑替轮到的那一方选一格，交回编号 0 到 8（棋盘没下完、也没人赢）', '按顺序想：1. 能赢就下那里；2. 对方下了就赢的格子，堵住；3. 都没有，下编号最小的空格；有几格就选编号最小的', '提示：没学 break，可以先让答案等于 -1，找到了再改', '例子：Board("XX.OO....") 的 computerMove() 还 2'], 'py_stub': ['        return None'], 'cpp_stub': ['        return -1;'], 'py_body': ['        return None'], 'cpp_body': ['        char me = turn();', "        char other = 'X';", "        if (me == 'X') {", "            other = 'O';", '        }', '        int move = -1;', '        for (int i = 0; i < 9; i++) {', '            if (move == -1 && canPut(i) && winsWith(i, me)) {', '                move = i;', '            }', '        }', '        for (int i = 0; i < 9; i++) {', '            if (move == -1 && canPut(i) && winsWith(i, other)) {', '                move = i;', '            }', '        }', '        for (int i = 0; i < 9; i++) {', '            if (move == -1 && canPut(i)) {', '                move = i;', '            }', '        }', '        return move;'], 'cpp_reveal': [('能赢就赢', 11), ('该堵就堵', 5), ('下第一个空格', 6)], 'reveal': [('能赢就赢', 11), ('该堵就堵', 5), ('下第一个空格', 6)]}],
        "tests": [('XX.OO....', [('wins_with', [2, ('c', 'X')])], True, 'X 下 2 就连成一线'), ('XX.OO....', [('wins_with', [5, ('c', 'X')])], False, 'X 下 5 不会赢'), ('XX.OO....', [('wins_with', [2, ('c', 'X')]), ('get_cells', [])], 'XX.OO....', 'winsWith 只试，不改自己的棋盘'), ('XX.OO....', [('computer_move', [])], 2, '轮到 X：下 2 号格就赢'), ('OO.XX.X..', [('computer_move', [])], 2, '轮到 O：下 2 号格就赢'), ('XX..O....', [('computer_move', [])], 2, '轮到 O：要堵住 2'), ('X...X..O.', [('computer_move', [])], 8, '轮到 O：要堵住斜线的 8 号格'), ('XX.OO.X..', [('computer_move', [])], 5, '轮到 O：自己能赢比堵对方更要紧'), ('X........', [('computer_move', [])], 1, '没有要赢、要堵的：下第一个空格'), ('XOXOX....', [('computer_move', [])], 6, '轮到 O：先堵编号小的 6'), ('XX.OO....', [('computer_move', []), ('get_cells', [])], 'XX.OO....', 'computerMove 只试，不改自己的棋盘')],
    },
]


PROJECT = {
    "title": "井字棋（类版）",
    "module": "tictactoe",
    "lead": "第一轮井字棋的第二遍：规则、关卡都一样，这回把棋盘画成一张图纸 Board，9 格放进 private，所有事都是这一盘棋自己的方法。分 5 关，最后能和电脑下。",
    "start": {"python": "33-classes-2", "cpp": "33-classes-2"},
    "class": {"name": "Board", "py_open": ["class Board:"], "cpp_open": ["class Board {", "private:", "    string cells;", "public:"], "cpp_close": ["};"]},
    "class_note_cpp": [
        "**这一轮是一张图纸**：`class Board` 里，9 格放在 `private` 的 `cells` 里，外面只用方法，写 `b.cells` 会编译不过（第 33 课第 3 页）。",
        "",
        "- 造一盘：`Board b(\"X...O....\");`，构造函数把给的 9 格放进 `cells`。",
        "- 方法里直接写 `cells`，就是这一盘的；叫这一盘的另一个方法，直接写名字，比如 `canPut(i)`，不用写点。",
        "- 方法名照开发文档写，一个字母也不能改：老师的测试和前端按这些名字调用。",
        "- 建议先做完第一轮井字棋（`../tictactoe/`）：规则、电脑怎么下都一样，这一轮只是换成图纸。",
        "",
    ],
}

BOARD_PICTURE = [
    "棋盘还是 9 格，放在 Board 的 cells 里，格子编号 0 到 8：",
    "",
    "     0 | 1 | 2",
    "    ---+---+---",
    "     3 | 4 | 5",
    "    ---+---+---",
    "     6 | 7 | 8",
    "",
    "'X' 和 'O' 是棋子，'.' 是空格。例如 Board b(\"X...O....\"); 是 X 在 0 号格、O 在 4 号格。",
]

FILES_PY = []
FILES_CPP = [("`api.cpp`、`play_web.py`、`web/`", "网页版前端，每关都有，和第一轮的网页一样：`api.cpp` 编译后造一盘 Board，调用你写的方法，`play_web.py`（Python）打开网页，`web/` 是网页和图片")]

WEB_NOTES = {
    1: "每一格都标出你的 `canPut` 说能不能下（✓ 能下，✗ 不能下），还能试试棋盘外面的 -1 号、9 号格。"
       "编译 `api.cpp`：Dev-C++ 打开它按 F9，或者在这个文件夹里输入 `g++ api.cpp -o api`；运行 `play_web.py` 要先装 Python，在这个文件夹里输入 `python play_web.py`。"
       "每一关的文件夹都要重新编译一次 `api.cpp`。网页上的命令名还是第一轮的（can_put 这些），`api.cpp` 把它们接到你的方法上。",
    2: "点格子就能下棋，棋子是你的 `put` 放上去的。两个人轮流下，还不会判断输赢。",
    3: "连成一条线就赢：`winner` 说谁赢了，`lineOwner` 找出那条线，网页让它亮起来，还会记比分。",
    4: "“轮到 X”“平局”改由你的 `turn` 和 `isFull` 说了算。`play.cpp` 的棋盘下面，多打出你的 `toString` 交回的三行。",
    5: "“你先下”“电脑先下”两个按钮解锁了：电脑的每一步都是你的 `computerMove` 选的。",
}

PLAY_NOTES = {
    1: "第 1 关能做的不多：输入格子编号，看你的 `canPut` 怎么说。棋盘是老师用你的 `getCell` 一格一格画的。",
    2: "两个人可以轮流下了，但程序还不会判断输赢。",
    3: "两个人可以对战了，有人连成一条线就结束。",
    4: "轮到谁、下满没有，都用你自己写的方法来管了；棋盘下面还打出你的 `toString`。",
    5: "选 2 或 3 就可以和电脑下！试试能不能赢它。",
}

CHALLENGES = {
    1: "getCell 和 getCells 都是 getter。为什么不干脆把 cells 放进 public，让外面直接读？",
    2: "如果 put 不走 setCell，自己写 cells[i] = who，测试还能过吗？这样有什么不好？",
    3: "如果棋盘上 X 和 O 都连成了一条线（真实对局不会这样），你的 winner 会还谁？为什么？",
    4: "toString 想画成第一轮终端版那样带竖线和横线的，要怎么拼？（改完以后 toString 的测试会不通过，这是正常的，想完改回来。）",
    5: "让电脑在“要赢”“要堵”都没有的时候，先抢中间的 4 号格。电脑会不会更难打败？（改完以后测试最后几条会不通过，这是正常的，想完改回来。）",
}

PLAYS = {
    1: [("1\n0\n4\n9\n-1\nabc\nq\n", ["还 True", "还 False"])],
    2: [("0\n1\n2\n3\n4\n5\n6\n7\n8\nn\n", ["下满了", "再见"])],
    3: [("0\n3\n1\n4\n2\nn\n", ["X 赢了", "再见"])],
    4: [("0\n1\n2\n4\n3\n5\n7\n6\n8\nn\n", ["平局", "toString 交回", "再见"]),
        ("0\n3\n1\n4\n2\ny\n4\n0\n8\n1\n2\n6\n3\nn\n", ["X 赢了", "比分", "再见"])],
    5: [("1\n0\n3\n1\n4\n2\nn\n", ["X 赢了", "再见"]),
        ("2\n" + "0\n1\n2\n3\n4\n5\n6\n7\n8\n" * 3 + "n\n", ["电脑下在", "再见"]),
        ("3\n" + "0\n1\n2\n3\n4\n5\n6\n7\n8\n" * 3 + "n\n", ["电脑下在", "再见"])],
}
PLAY_UNFINISHED = ("3\nn\n", "这一格不能下")

