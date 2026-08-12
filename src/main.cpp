#include <iostream>
#include <cassert>
#include "orderbook.hpp"

int failures = 0;
#define CHECK(condition, message) \
    do { \
        if(!(condition)) { \
            std::cout << __FILE__ << __LINE__ << " " << message << "\n"; \
            ++failures; \
        }\
    } while(0)

void test_basic_cross() {
    using namespace me;
    OrderBook orderbook;
    std::vector<Trade> trades;
    auto ord1 = orderbook.addOrder(Side::sell, 110, 1000, trades);
    auto ord2 = orderbook.addOrder(Side::buy, 110, 1000, trades);
    CHECK(trades.size() == 1, "Check failed, 1 trade should have executed");
    CHECK(orderbook.size()==0, "Check failed, Order book should have been empty");
}
int main() {
    using namespace me;
    OrderBook ordbook;
    std::vector<Trade> trades;
    auto orderId1 = ordbook.addOrder(Side::buy, 123, 1000, trades);
    auto orderId2 = ordbook.addOrder(Side::buy, 120, 500, trades);
    auto orderId3 = ordbook.addOrder(Side::buy, 125, 700, trades);
    auto orderId4 = ordbook.addOrder(Side::buy, 127, 200, trades);
    CHECK(trades.size()==0, "Check Failed, trades should be 0");
    
    auto orderId5 = ordbook.addOrder(Side::sell, 145, 200, trades);
    auto orderId6 = ordbook.addOrder(Side::sell, 140, 300, trades);
    auto orderId7 = ordbook.addOrder(Side::sell, 130, 500, trades);
    auto orderId8 = ordbook.addOrder(Side::sell, 139, 400, trades);
    CHECK(trades.size()==0, "Check Failed, trades should be 0");

    std::cout << "trades executed = " << trades.size() << "\n";
    auto orderId9 = ordbook.addOrder(Side::sell, 120, 1200, trades);
    CHECK(trades.size()==3, "Check Failed, trades should be 3");

    std::cout << "trades executed = " << trades.size() << "\n\n";
    for(auto& trade: trades) {
        std::cout << "trade.aggressorId=" << trade.aggressorId << "\n";
        std::cout << "trade.restingId=" << trade.restingId << "\n";
        std::cout << "trade.price=" << trade.price << "\n";
        std::cout << "trade.quantity=" << trade.quantity << "\n";
        std::cout << "\n";
    }

    test_basic_cross();
    if(failures) {
        std::cout << "total failed checks = " << failures << "\n";
    }
    else {
        std::cout << "All test passed\n";
    }
    return 0;
}