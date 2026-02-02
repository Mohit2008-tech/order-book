#pragma once

#include "Types.h"
#include <memory>
#include <list>

class Order {
public:
    Order(OrderType orderType, OrderId orderId, Side side, Price price, Quantity quantity);
    Order(OrderId orderId, Side side, Quantity Quantity);
    OrderType GetOrderType() const { return orderType_; }
    OrderId GetOrderId() const { return orderId_; }
    Side GetSide() const { return side_; }
    Price GetPrice() const { return price_; }
    Quantity GetInitialQuantity() const { return initialQuantity_; }
    Quantity GetRemainingQuantity() const { return remainingQuantity_; }
    Quantity FetFilledQuantity() const { return GetInitialQuantity() - GetRemainingQuantity(); }
    bool IsFilled() const { return GetRemainingQuantity() == 0; }
    void Fill(Quantity quantity);

     void ToGoodTillCancel(Price price){
        if(GetOrderType() != OrderType::Market)
           throw std::logic_error(std::format("order ({}) cannot be fullfilled for more than remaining quantity", GetOrderId()));
        
        // if(!std::isfinite(price)){
        //      throw std::logic_error(std::format("order ({}) must be tradable price", GetOrderId()));
        // }

        price_ = price;
        orderType_ = OrderType::GoodTillCancel;
    }

private:
    OrderType orderType_;
    OrderId orderId_;
    Side side_;
    Price price_;
    Quantity initialQuantity_;
    Quantity remainingQuantity_;

    
};

using OrderPointer = std::shared_ptr<Order>;
using OrderPointers = std::list<OrderPointer>;

class OrderModify {
public:
    OrderModify(OrderId orderId, Side side, Price price, Quantity quantity);
    
    OrderId GetOrderId() const { return orderId_; }
    Side GetSide() const { return side_; }
    Price GetPrice() const { return price_; }
    Quantity GetQuantity() const { return quantity_; }
    
    OrderPointer ToOrderPointer(OrderType type) const;

private:
    OrderId orderId_;
    Side side_;
    Price price_;
    Quantity quantity_;
};
