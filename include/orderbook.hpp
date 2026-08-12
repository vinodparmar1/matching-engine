#pragma once

#include <list>
#include <unordered_map>
#include <string>
#include <map>
#include <vector>
#include <optional>
#include <cstdint>

namespace me {

enum class Side : uint8_t { buy, sell };
struct Order {
    uint64_t price;
    uint64_t orderID;
    uint32_t quantity;
    uint32_t remainingQty; // keep track of how many quantity to be filled yet
    Side side;
};

// define trade structure, a single order can create multiple trades
struct Trade {
    uint64_t aggressorId;
    uint64_t restingId;
    uint64_t price;
    uint32_t quantity;
};

class OrderBook {

private:
    using orderList = std::list<Order>;
    using price = uint64_t;
    using orderId = uint64_t;
    // map of order sorted by price. Each price having doubly linked list of orders
    // using greater<> makes to fetch the highest bid at the begening of the map
    std::map<price, orderList, std::greater<>> bids; // key=price, value= list of orders
    // O(1) access to order based on price. Stores the dlist iterator from above map so that
    // order can be fetched faster
    std::map<price, orderList> asks; // -----//-----

    std::unordered_map<orderId, std::pair<price, orderList::iterator>> index;
    // for generating increasing order ids
    uint64_t nextOrderId = 1;

public:
    
    /* Cancel the order from the orderbook
    - get the order from index hash map
    - delete the order from asks/bids
    - delete the order from index hash map
    */
    bool cancel(uint64_t orderId) {
        if(index.find(orderId) == index.end()) {
            return false; // order not found
        }
        auto [price, indexIt] = index[orderId];
        auto side = indexIt->side;

        if(side == Side::buy) {
            auto levelIt = bids.find(price);
            if(levelIt == bids.end()) {
                return false; //order not found
            }
            levelIt->second.erase(indexIt);
            if(levelIt->second.empty())
                bids.erase(levelIt);
        }
        else {
            auto levelIt = asks.find(price);
            if(levelIt == asks.end()) {
                return false; //order not found
            }
            levelIt->second.erase(indexIt);
            if(levelIt->second.empty())
                asks.erase(levelIt);
        }
        index.erase(orderId);
        return true;
    }

    // Create a new order with req inputs and return trades. Calls matchOrder if the order can be fulfilled
    // immidiatly
    uint64_t addOrder(Side side, uint64_t price, uint32_t quantity, std::vector<Trade>& trades) {
        Order order {
            .price = price,
            .orderID = nextOrderId++,
            .quantity = quantity,
            .remainingQty = quantity,
            .side = side
        };
        matchOrder(order, trades);
        return order.orderID;
    }

    // order book is empty when both bids and asks are empty
    bool empty() const {
        if(asks.empty() && bids.empty()) return true;
        return false;
    }

    size_t size() {
        return index.size();
    }

    // return what best bid price available in order book
    std::optional<uint64_t> bestBid() const{
        if(bids.empty())
            return  std::nullopt;
        return bids.begin()->first;
    }

    // return what best ask price available in order book
    std::optional<uint64_t> bestAsk() const {
        if(asks.empty())
            return std::nullopt;
        return asks.begin()->first;
    }

private:
    /*
    Match the orders. Inputs: order object, Outputs: vector of trades executed during the match.
    Matches done either on asks/bids depends on the side in order.
    If the side is buy then check in asks inside order book. 
        - Get the best ask from the book and
        - check if the order(buy) has price greater than what we have as best ask(if someone willing to
            buy equal or more than we is the best ask in our book 
        - then we can execute the trade on it, fill what could be from resting orders and update qty
        - else this will cannot be matched and 
        - needs to be inserted into the book on bu side to be matched later when there is any matching order comes.)

    Similar for ask side applicable.
    */
    void matchOrder(Order& order, std::vector<Trade>& trades) {

        if(order.side == Side::buy) {
            while(order.remainingQty > 0 && !asks.empty() && order.price >= asks.begin()->first ) {
                auto levelIt = asks.begin();
                auto& level = levelIt->second;
                Order& resting = level.front();
                uint32_t fill = std::min(order.remainingQty, resting.remainingQty);
                trades.push_back({order.orderID, resting.orderID, levelIt->first, fill});
                order.remainingQty -= fill;
                resting.remainingQty -= fill;
                if(resting.remainingQty == 0 ) {
                    index.erase(resting.orderID);
                    level.pop_front();
                    if (level.empty()) asks.erase(levelIt);
                }
            }
            if(order.remainingQty > 0 ) {
                auto& lvl = bids[order.price];
                auto lvlIt = lvl.insert(lvl.end(), order);
                index[order.orderID] = {order.price, lvlIt};
            }
        }
        // sell side
        if(order.side == Side::sell) {
            while(order.remainingQty > 0 && !bids.empty() && order.price <= bids.begin()->first ) {
                auto levelIt = bids.begin();
                auto& level = levelIt->second;
                Order& resting = level.front();
                uint32_t fill = std::min(order.remainingQty, resting.remainingQty);
                         trades.push_back({order.orderID, resting.orderID, levelIt->first, fill});
                order.remainingQty -= fill;
                resting.remainingQty -= fill;
                if(resting.remainingQty == 0 ) {
                    index.erase(resting.orderID);
                    level.pop_front();
                    if (level.empty()) bids.erase(levelIt);
                }
            }
            if(order.remainingQty > 0 ) {
                auto& lvl = asks[order.price];
                auto lvlIt = lvl.insert(lvl.end(), order);
                index[order.orderID] = {order.price, lvlIt};
            }
        }
    }
};
}