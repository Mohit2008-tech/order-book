#pragma once

#include <cstdint>
#include <vector>

enum class OrderType {
    GoodTillCancel, 
    FillAndKill,
    FillOrKill, 
    GoodForDay,
    Market
};



enum class Side {
    Buy, 
    Sell
};

using Price = std::int32_t;
using Quantity = std::uint32_t;
using OrderId = std::uint64_t;
using OrderIds = std::vector<OrderId>;

struct LevelInfo {
    Price price_;
    Quantity quantity_;
};

struct LevelData{
    Quantity quantity_{};
    Quantity count_{};

    enum class Action{
        Add, 
        Remove,
        Match
    };
};

using LevelInfos = std::vector<LevelInfo>;
