#include "OrderCalculator.h"

double OrderCalculator::calculateTotal(const Order& order) const {
    double total = 0;
    for (const auto& it : order.getItems()) total += it.price * it.qty;
    return total;
}
