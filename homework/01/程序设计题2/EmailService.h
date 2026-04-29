#pragma once
#include "Order.h"

class EmailService {
public:
    virtual void sendOrderConfirmation(const Order& order) = 0;
    virtual ~EmailService() = default;
};
