#include <iostream>
using namespace std;

int totalCost(int count, int price);

int main() {
    cout << totalCost(15, 50) << endl;
    return 0;
}

int totalCost(int count, int price) {
    return count * price;
}
