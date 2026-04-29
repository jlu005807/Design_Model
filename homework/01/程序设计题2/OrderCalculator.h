#pragma once
#include "Order.h"

class OrderCalculator {
public:
    double calculateTotal(const Order& order) const;
};
