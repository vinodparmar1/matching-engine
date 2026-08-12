# matching-engine - a price-time priority limit order book in C++

A single instrument limit order book with price-time priority matching, O(1) cancel, and partial fill support. Header only, C++23.

## What it does

Maintains resting buy/sell orders and matches incoming orders against the opposite side of by price-time priority - best price first, and within a price the level, oldest orders first. Unmatched orders get saved into the order book; crossing quantity executes immidiatly, at the resting order's price.

Operations:
- addOrder : (match and rest the remainder),
- cancle   : O(1) by order id,
- bestBid/bestAsk/empty/size : for inspection of order book

## Design

- **Price levels - `std::map` per side.** Bids sorted high to low, asks low to low to high, so the best price on each side is always `begin()` in O(1). A sorted tree(not hash) because matching needs ordered access and walks to the next level when empties.

- **Orders within a level - `std::list` (FIFO).** Append at the tail, match from the head - this is time priority, no timestamp needed. `std::list` gives node gives stability, so pointers into it stay valid across other inserts and erases.

- **O(1) cancel - by order id - using list iterator index.** A hash map(unordered_map) from order id to {price, list iterator}. Cancel follows the iterator straight to the node and unlinks it - no scan through the book. The stored price locates the level for cleanup.

- **Empty-level cleanup invariant.** When the last order at a price is removed (by fill or cancel), the level is erased from the map - so begin() never causes to point on an empty level. Maintained in both match loop and cancel.

## Usage

```cpp
me::OrderBook book;
std::vector<me::Trade> trades;

book.addOrder(me::Side::sell, 110, 1000, trades);  // rests: no buyer yet
book.addOrder(me::Side::buy,  110, 1000, trades);  // crosses → 1 trade @ 110

for (auto& t : trades)
    std::cout << t.quantity << " @ " << t.price << "\n";
```
## Build

```bash
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .
```

## Benchmark
- Pending