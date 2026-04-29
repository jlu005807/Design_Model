#include "SmtpEmailService.h"
#include <iostream>

using namespace std;

// 实际项目中此处会封装 SMTP 发送邮件的逻辑；测试时打印提示
void SmtpEmailService::sendOrderConfirmation(const Order& order) {
    cout << "Sending order confirmation email..." << endl;
}
