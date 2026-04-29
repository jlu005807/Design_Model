#pragma once
#include "EmailService.h"

class SmtpEmailService : public EmailService {
public:
    void sendOrderConfirmation(const Order& order) override;
};
