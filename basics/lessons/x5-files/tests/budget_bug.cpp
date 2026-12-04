#include "budget.h"

int totalCost(int price, int count) {
    if (count >= 10) {
        return count * price - 100;
    }
    return count * price;
}
