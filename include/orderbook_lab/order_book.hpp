#pragma once

#include <algorithm>
#include <cstdint>
#include <deque>
#include <functional>
#include <map>
#include <optional>
#include <stdexcept>
#include <unordered_map>
#include <vector>

namespace orderbook_lab {

enum class Side {
    Buy,
    Sell
};

struct Order {
    std::uint64_t order_id;
    Side side;
    double price;
    int quantity;
};

struct Trade {
    std::uint64_t resting_order_id;
    Side aggressor_side;
    double price;
    int quantity;
};

struct PriceLevel {
    double price;
    int quantity;
};

class OrderBook {
public:
    void add_limit_order(std::uint64_t order_id, Side side, double price, int quantity) {
        validate_order(order_id, price, quantity);

        if (locations_.contains(order_id)) {
            throw std::invalid_argument("duplicate order_id");
        }

        Order order{order_id, side, price, quantity};

        if (side == Side::Buy) {
            bids_[price].push_back(order);
        } else {
            asks_[price].push_back(order);
        }

        locations_[order_id] = OrderLocation{side, price};
    }

    bool cancel_order(std::uint64_t order_id) {
        const auto location_it = locations_.find(order_id);

        if (location_it == locations_.end()) {
            return false;
        }

        const OrderLocation location = location_it->second;
        bool removed = false;

        if (location.side == Side::Buy) {
            removed = remove_from_book(bids_, location.price, order_id);
        } else {
            removed = remove_from_book(asks_, location.price, order_id);
        }

        if (removed) {
            locations_.erase(order_id);
        }

        return removed;
    }

    std::vector<Trade> execute_market_order(Side aggressor_side, int quantity) {
        if (quantity <= 0) {
            throw std::invalid_argument("market order quantity must be positive");
        }

        if (aggressor_side == Side::Buy) {
            return match_against_book(asks_, aggressor_side, quantity);
        }

        return match_against_book(bids_, aggressor_side, quantity);
    }

    [[nodiscard]] std::optional<double> best_bid() const {
        if (bids_.empty()) {
            return std::nullopt;
        }

        return bids_.begin()->first;
    }

    [[nodiscard]] std::optional<double> best_ask() const {
        if (asks_.empty()) {
            return std::nullopt;
        }

        return asks_.begin()->first;
    }

    [[nodiscard]] std::optional<double> spread() const {
        const auto bid = best_bid();
        const auto ask = best_ask();

        if (!bid.has_value() || !ask.has_value()) {
            return std::nullopt;
        }

        return ask.value() - bid.value();
    }

    [[nodiscard]] int total_quantity(Side side, double price) const {
        if (side == Side::Buy) {
            return total_quantity_at_price(bids_, price);
        }

        return total_quantity_at_price(asks_, price);
    }

    [[nodiscard]] std::vector<PriceLevel> bid_levels() const {
        return levels_from_book(bids_);
    }

    [[nodiscard]] std::vector<PriceLevel> ask_levels() const {
        return levels_from_book(asks_);
    }

    [[nodiscard]] std::size_t active_order_count() const {
        return locations_.size();
    }

private:
    struct OrderLocation {
        Side side;
        double price;
    };

    using BidBook = std::map<double, std::deque<Order>, std::greater<double>>;
    using AskBook = std::map<double, std::deque<Order>>;

    BidBook bids_;
    AskBook asks_;
    std::unordered_map<std::uint64_t, OrderLocation> locations_;

    static void validate_order(std::uint64_t order_id, double price, int quantity) {
        if (order_id == 0) {
            throw std::invalid_argument("order_id must be positive");
        }

        if (price <= 0.0) {
            throw std::invalid_argument("price must be positive");
        }

        if (quantity <= 0) {
            throw std::invalid_argument("quantity must be positive");
        }
    }

    template <typename Book>
    static int total_quantity_at_price(const Book& book, double price) {
        const auto level_it = book.find(price);

        if (level_it == book.end()) {
            return 0;
        }

        int total = 0;

        for (const auto& order : level_it->second) {
            total += order.quantity;
        }

        return total;
    }

    template <typename Book>
    static std::vector<PriceLevel> levels_from_book(const Book& book) {
        std::vector<PriceLevel> levels;
        levels.reserve(book.size());

        for (const auto& [price, orders] : book) {
            int total = 0;

            for (const auto& order : orders) {
                total += order.quantity;
            }

            levels.push_back(PriceLevel{price, total});
        }

        return levels;
    }

    template <typename Book>
    static bool remove_from_book(Book& book, double price, std::uint64_t order_id) {
        auto level_it = book.find(price);

        if (level_it == book.end()) {
            return false;
        }

        auto& orders = level_it->second;

        const auto order_it = std::find_if(
            orders.begin(),
            orders.end(),
            [order_id](const Order& order) {
                return order.order_id == order_id;
            }
        );

        if (order_it == orders.end()) {
            return false;
        }

        orders.erase(order_it);

        if (orders.empty()) {
            book.erase(level_it);
        }

        return true;
    }

    template <typename Book>
    std::vector<Trade> match_against_book(
        Book& book,
        Side aggressor_side,
        int quantity
    ) {
        std::vector<Trade> trades;
        int remaining = quantity;

        while (remaining > 0 && !book.empty()) {
            auto level_it = book.begin();
            auto& orders = level_it->second;

            while (remaining > 0 && !orders.empty()) {
                Order& resting_order = orders.front();

                const int traded_quantity = std::min(remaining, resting_order.quantity);

                trades.push_back(
                    Trade{
                        resting_order.order_id,
                        aggressor_side,
                        resting_order.price,
                        traded_quantity
                    }
                );

                remaining -= traded_quantity;
                resting_order.quantity -= traded_quantity;

                if (resting_order.quantity == 0) {
                    locations_.erase(resting_order.order_id);
                    orders.pop_front();
                }
            }

            if (orders.empty()) {
                book.erase(level_it);
            }
        }

        return trades;
    }
};

}  // namespace orderbook_lab
