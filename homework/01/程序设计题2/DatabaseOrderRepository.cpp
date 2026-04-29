#include "DatabaseOrderRepository.h"
#include <iostream>

using namespace std;

void DatabaseOrderRepository::save(const Order& order) {
    // 实际项目此处封装数据库操作；测试时打印提示
    cout << "Saving order to database..." << endl;
}
