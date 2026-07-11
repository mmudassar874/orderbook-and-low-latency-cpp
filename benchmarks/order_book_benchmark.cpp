#include <chrono>
#include <cstdint>
#include <iostream>

#include "orderbook_lab/order_book.hpp"

using Clock = std::chrono::high_resolution_clock;

template <typename Fn>
long long time_microseconds(Fn&& fn) {
    const auto start = Clock::now();
    fn();
    const auto end = Clock::now();

    return std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
}

int main() {
    constexpr int orders_per_side = 50000;
    constexpr int market_order_quantity = 25000;

    orderbook_lab::OrderBook book;

    const auto add_time_us = time_microseconds([&]() {
        for (int i = 1; i <= orders_per_side; ++i) {
            const double bid_price = 100.00 - static_cast<double>(i % 100) * 0.01;
            const double ask_price = 100.50 + static_cast<double>(i % 100) * 0.01;

            book.add_limit_order(
                static_cast<std::uint64_t>(i),
                orderbook_lab::Side::Buy,
                bid_price,
                1
            );

            book.add_limit_order(
                static_cast<std::uint64_t>(orders_per_side + i),
                orderbook_lab::Side::Sell,
                ask_price,
                1
            );
        }
    });

    const auto match_time_us = time_microseconds([&]() {
        const auto trades = book.execute_market_order(
            orderbook_lab::Side::Buy,
            market_order_quantity
        );

        std::cout << "trades_executed=" << trades.size() << "\n";
    });

    std::cout << "orders_added=" << orders_per_side * 2 << "\n";
    std::cout << "active_orders_after_match=" << book.active_order_count() << "\n";
    std::cout << "add_time_us=" << add_time_us << "\n";
    std::cout << "match_time_us=" << match_time_us << "\n";

    if (book.best_bid().has_value()) {
        std::cout << "best_bid=" << book.best_bid().value() << "\n";
    }

    if (book.best_ask().has_value()) {
        std::cout << "best_ask=" << book.best_ask().value() << "\n";
    }

    return 0;
}
