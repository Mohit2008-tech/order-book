#pragma once

#include "Order.h"
#include "Trade.h"
#include "OrderBookLevelInfos.h"
#include <map>
#include <unordered_map>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <atomic>



class OrderBook {
public:
    OrderBook();
    
    Trades AddOrder(OrderPointer order);
    void CancelOrder(OrderId orderId);
    void CancelOrders(OrderIds orderIds);
    Trades MatchOrder(OrderModify order);
    void PruneGoodForOrders();
    void CancelOrderInternal(OrderId orderId);

    void OnOrderCancelled(OrderPointer order);
    void OnOrderAdded(OrderPointer order);
    void OnOrderMatched(Price price, Quantity Quantity, bool isFullyFilled);
    void UpdateLevelData(Price price, Quantity quantity, LevelData::Action action);

    bool CanFullyFill(Side side, Price price, Quantity quantity) const;

    
    std::size_t Size() const { return orders_.size(); }
    OrderBookLevelInfos GetOrderInfos() const;

private:
    struct OrderEntry {
        OrderPointer order_{nullptr};
        OrderPointers::iterator location_;
    };
    
    bool CanMatch(Side side, Price price) const;
    Trades MatchOrder();

    std::unordered_map<Price, LevelData> data_;
    
    // Buying prices -> descending order (highest first)
    std::map<Price, OrderPointers, std::greater<Price>> bids_;
    
    // Selling prices -> ascending order (lowest first)
    std::map<Price, OrderPointers, std::less<Price>> asks_;
    
    std::unordered_map<OrderId, OrderEntry> orders_;

    mutable std::mutex orderMutex_;
    std::thread ordersPruneThread_;
    std::condition_variable shutDownConditionVariable_;
    std::atomic<bool> shutdown_{false};


};
