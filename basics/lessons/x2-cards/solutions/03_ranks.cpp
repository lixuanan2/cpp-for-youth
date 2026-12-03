#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Record {
    int id;
    int score;
};

bool higher(Record a, Record b) {
    if (a.score != b.score) {
        return a.score > b.score;
    }
    return a.id < b.id;
}

int main() {
    int n = 0;
    cin >> n;
    vector<Record> v;
    for (int i = 0; i < n; i++) {
        Record r;
        cin >> r.id >> r.score;
        v.push_back(r);
    }
    sort(v.begin(), v.end(), higher);
    int rank = 1;
    for (int i = 0; i < n; i++) {
        if (i > 0 && v[i].score < v[i - 1].score) {
            rank = i + 1;
        }
        cout << rank << " " << v[i].id << endl;
    }
    return 0;
}
