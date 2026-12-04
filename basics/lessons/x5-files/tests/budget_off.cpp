#include "budget.h"

int totalCost(int count, int price) {
    if (count >= 10) {
        return count * price - 100;
    }
    return count * price;
}
