#pragma once
#include "OrderRepository.h"

class DatabaseOrderRepository : public OrderRepository {
public:
    void save(const Order& order) override;
};
