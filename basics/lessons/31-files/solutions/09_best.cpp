#include <iostream>
#include <fstream>
using namespace std;

void save(int x) {
    ofstream out("score.txt");
    out << x << endl;
    out.close();
}

int load() {
    ifstream in("score.txt");
    int x = 0;
    if (in >> x) {
        return x;
    }
    return -1;
}

void play(int score) {
    int best = load();
    if (score > best) {
        save(score);
        cout << "New record" << endl;
    } else {
        cout << "Best " << best << endl;
    }
}

int main() {
    int n = 0;
    cin >> n;
    for (int i = 0; i < n; i++) {
        int score = 0;
        cin >> score;
        play(score);
    }
    return 0;
}
