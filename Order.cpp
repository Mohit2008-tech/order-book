#include "Order.h"
#include "constants.h"
#include <stdexcept>
#include <format>


Order::Order(OrderType orderType, OrderId orderId, Side side, Price price, Quantity quantity)
    : orderType_{orderType}
    , orderId_{orderId}
    , side_{side}
    , price_{price}
    , initialQuantity_{quantity}
    , remainingQuantity_{quantity}
{
}
Order::Order(OrderId orderId, Side side, Quantity quantity)
      : Order(OrderType::Market, orderId, side, Constants::InvalidPrice, quantity)
{

}
void Order::Fill(Quantity quantity) {
    if (quantity > GetRemainingQuantity()) {
        throw std::logic_error(std::format("Order ({}) can't be filled for more than its remaining quantity.", GetOrderId()));
    }
    remainingQuantity_ -= quantity;
}

OrderModify::OrderModify(OrderId orderId, Side side, Price price, Quantity quantity)
    : orderId_{orderId}
    , price_{price}
    , side_{side}
    , quantity_{quantity}
{
}

OrderPointer OrderModify::ToOrderPointer(OrderType type) const {
    return std::make_shared<Order>(type, GetOrderId(), GetSide(), GetPrice(), GetQuantity());
}
