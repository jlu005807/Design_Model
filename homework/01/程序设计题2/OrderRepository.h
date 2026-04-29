#pragma once
#include "Order.h"

class OrderRepository {
public:
    virtual void save(const Order& order) = 0;
    virtual ~OrderRepository() = default;
};
