#include <iostream>

#include "orderbook_lab/order_book.hpp"

int main() {
    orderbook_lab::OrderBook book;

    book.add_limit_order(1, orderbook_lab::Side::Buy, 100.00, 10);
    book.add_limit_order(2, orderbook_lab::Side::Buy, 99.50, 5);
    book.add_limit_order(3, orderbook_lab::Side::Sell, 100.50, 7);

    const auto best_bid = book.best_bid();
    const auto best_ask = book.best_ask();
    const auto spread = book.spread();

    if (best_bid.has_value()) {
        std::cout << "best_bid=" << best_bid.value() << "\n";
    }

    if (best_ask.has_value()) {
        std::cout << "best_ask=" << best_ask.value() << "\n";
    }

    if (spread.has_value()) {
        std::cout << "spread=" << spread.value() << "\n";
    }

    const auto trades = book.execute_market_order(orderbook_lab::Side::Buy, 3);

    std::cout << "trades=" << trades.size() << "\n";
    std::cout << "active_orders=" << book.active_order_count() << "\n";

    return 0;
}
