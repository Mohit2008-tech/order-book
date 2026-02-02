# Limit Order Book Matching Engine

A high-performance, thread-safe limit order book implementation in C++20 that simulates real-world exchange order matching with price-time priority.

## Overview

This project implements a complete order book matching engine that handles buy and sell orders, executes trades based on price-time priority, and maintains real-time market depth information. The system supports multiple order types commonly used in financial markets and includes automated order lifecycle management.

## Features

### Core Functionality
- **Price-Time Priority Matching**: Orders are matched based on best price first, then time of arrival
- **Real-Time Trade Execution**: Immediate matching of compatible buy/sell orders
- **Partial Fill Support**: Orders can be partially filled and remain in the book
- **Order Modification**: Update price/quantity while preserving time priority
- **Market Depth Tracking**: Real-time Level II data for bid/ask spreads

### Thread Safety
- **Concurrent Access**: Thread-safe operations using `std::mutex` and `std::scoped_lock`
- **Atomic Operations**: Lock-free state management with `std::atomic`
- **Background Processing**: Dedicated thread for order pruning with condition variables

### Performance Optimizations
- **O(1) Order Lookup**: Fast order retrieval by ID using hash map
- **O(1) Order Insertion/Cancellation**: Constant time operations
- **O(log n) Best Price Retrieval**: Efficient price level management with ordered maps
- **Memory Efficient**: Smart pointers and container reuse

## Order Types

| Order Type | Description | Behavior |
|------------|-------------|----------|
| **Market** | Execute at best available price | Converts to GoodTillCancel at worst available price |
| **GoodTillCancel (GTC)** | Remains active until filled or cancelled | Standard limit order |
| **FillAndKill (FAK)** | Execute immediately, cancel unfilled portion | Partial fills allowed |
| **FillOrKill (FOK)** | Execute entire order immediately or cancel | All-or-nothing |
| **GoodForDay (GFD)** | Valid until market close (4 PM) | Auto-cancelled by background thread |

## Architecture

### File Structure
```
orderBook/
├── Types.h                    # Type definitions and enums
├── Order.h / Order.cpp        # Order and OrderModify classes
├── Trade.h / Trade.cpp        # Trade execution records
├── OrderBookLevelInfos.h/cpp  # Market depth information
├── OrderBook.h                # OrderBook interface
├── OrderBookImpl.cpp          # OrderBook implementation
├── main.cpp                   # Entry point
└── Makefile                   # Build configuration
```

### Key Components

#### Order Class
- Manages individual order lifecycle
- Tracks remaining quantity and fill status
- Supports order modification

#### OrderBook Class
- Maintains separate bid/ask price levels
- Executes matching algorithm
- Manages order lifecycle and callbacks
- Thread-safe order operations

#### Trade Class
- Records executed trades
- Captures bid/ask order details
- Provides trade history

## Building the Project

### Prerequisites
- C++20 compatible compiler (g++ 10+, clang 12+)
- Make

### Build Commands

```bash
# Build the executable
make

# Build and run
make run

# Clean build artifacts
make clean
```

## Usage Example

```cpp
#include "OrderBook.h"
#include <iostream>

int main() {
    OrderBook orderBook;
    
    // Add a buy order
    OrderId buyOrderId = 1;
    auto buyOrder = std::make_shared<Order>(
        OrderType::GoodTillCancel, 
        buyOrderId, 
        Side::Buy, 
        100,  // Price
        10    // Quantity
    );
    orderBook.AddOrder(buyOrder);
    
    // Add a sell order (will match if price <= 100)
    OrderId sellOrderId = 2;
    auto sellOrder = std::make_shared<Order>(
        OrderType::GoodTillCancel, 
        sellOrderId, 
        Side::Sell, 
        98,   // Price
        5     // Quantity
    );
    auto trades = orderBook.AddOrder(sellOrder);
    
    // Check trades executed
    std::cout << "Trades executed: " << trades.size() << std::endl;
    
    // Get current order book size
    std::cout << "Active orders: " << orderBook.Size() << std::endl;
    
    // Cancel an order
    orderBook.CancelOrder(buyOrderId);
    
    // Get market depth
    auto levelInfos = orderBook.GetOrderInfos();
    std::cout << "Bid levels: " << levelInfos.GetBids().size() << std::endl;
    std::cout << "Ask levels: " << levelInfos.GetAsks().size() << std::endl;
    
    return 0;
}
```

## Technical Details

### Data Structures
- **Bids**: `std::map<Price, OrderPointers, std::greater<Price>>` - Descending order (highest price first)
- **Asks**: `std::map<Price, OrderPointers, std::less<Price>>` - Ascending order (lowest price first)
- **Orders**: `std::unordered_map<OrderId, OrderEntry>` - Fast lookup by order ID
- **Level Data**: `std::unordered_map<Price, LevelData>` - Aggregated market depth

### Matching Algorithm

1. **Price Priority**: Best bid (highest) matches best ask (lowest)
2. **Time Priority**: Within same price level, first order has priority
3. **Quantity Matching**: Fill minimum of bid/ask remaining quantities
4. **Order Cleanup**: Remove fully filled orders from book
5. **Trade Recording**: Generate trade record for each match

### Thread Safety

The order book uses multiple synchronization mechanisms:
- **Mutex Protection**: All order book modifications are mutex-protected
- **Condition Variables**: Efficient waiting for shutdown/timeout events
- **Atomic Flags**: Lock-free shutdown signaling

### Automated Order Management

A background thread continuously monitors GoodForDay orders:
- Calculates next market close (4 PM)
- Waits until close time
- Batch cancels all GFD orders
- Respects shutdown signals for clean termination

## Performance Characteristics

| Operation | Time Complexity | Space Complexity |
|-----------|----------------|------------------|
| Add Order | O(log n) | O(1) |
| Cancel Order | O(1) | O(1) |
| Modify Order | O(log n) | O(1) |
| Match Orders | O(m) where m = matches | O(m) |
| Get Best Price | O(1) | O(1) |
| Get Market Depth | O(p) where p = price levels | O(p) |

## Future Enhancements

- [ ] Order book snapshots and replay
- [ ] Persistence layer for disaster recovery
- [ ] WebSocket API for real-time updates
- [ ] Performance metrics and monitoring
- [ ] Support for iceberg orders
- [ ] Stop-loss and stop-limit orders
- [ ] Market maker protections
- [ ] Order book visualization

## License

This project is available for educational and portfolio purposes.

## Author

Developed as a quantitative finance portfolio project demonstrating:
- Low-latency system design
- Concurrent programming
- Financial market microstructure
- Modern C++ (C++20) best practices

---

**Note**: This is a simulation for educational purposes and should not be used in production trading systems without extensive testing, regulatory compliance, and risk management features.
