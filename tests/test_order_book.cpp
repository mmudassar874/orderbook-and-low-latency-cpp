#include <cassert>
#include <cmath>
#include <iostream>

#include "orderbook_lab/order_book.hpp"

bool approx(double actual, double expected, double tolerance = 1e-9) {
    return std::fabs(actual - expected) <= tolerance;
}

int main() {
    {
        orderbook_lab::OrderBook book;

        book.add_limit_order(1, orderbook_lab::Side::Buy, 100.0, 10);
        book.add_limit_order(2, orderbook_lab::Side::Buy, 101.0, 5);
        book.add_limit_order(3, orderbook_lab::Side::Sell, 102.0, 7);

        assert(book.best_bid().has_value());
        assert(book.best_ask().has_value());
        assert(approx(book.best_bid().value(), 101.0));
        assert(approx(book.best_ask().value(), 102.0));
        assert(approx(book.spread().value(), 1.0));
    }

    {
        orderbook_lab::OrderBook book;

        book.add_limit_order(1, orderbook_lab::Side::Buy, 100.0, 10);
        book.add_limit_order(2, orderbook_lab::Side::Buy, 100.0, 15);

        assert(book.total_quantity(orderbook_lab::Side::Buy, 100.0) == 25);
    }

    {
        orderbook_lab::OrderBook book;

        book.add_limit_order(1, orderbook_lab::Side::Buy, 100.0, 10);

        assert(book.cancel_order(1));
        assert(!book.cancel_order(1));
        assert(!book.best_bid().has_value());
        assert(book.active_order_count() == 0);
    }

    {
        orderbook_lab::OrderBook book;

        book.add_limit_order(1, orderbook_lab::Side::Sell, 100.5, 10);

        const auto trades = book.execute_market_order(orderbook_lab::Side::Buy, 4);

        assert(trades.size() == 1);
        assert(trades[0].resting_order_id == 1);
        assert(trades[0].aggressor_side == orderbook_lab::Side::Buy);
        assert(approx(trades[0].price, 100.5));
        assert(trades[0].quantity == 4);
        assert(book.total_quantity(orderbook_lab::Side::Sell, 100.5) == 6);
        assert(book.active_order_count() == 1);
    }

    {
        orderbook_lab::OrderBook book;

        book.add_limit_order(1, orderbook_lab::Side::Sell, 100.5, 4);
        book.add_limit_order(2, orderbook_lab::Side::Sell, 100.5, 6);

        const auto trades = book.execute_market_order(orderbook_lab::Side::Buy, 7);

        assert(trades.size() == 2);
        assert(trades[0].resting_order_id == 1);
        assert(trades[0].quantity == 4);
        assert(trades[1].resting_order_id == 2);
        assert(trades[1].quantity == 3);
        assert(book.total_quantity(orderbook_lab::Side::Sell, 100.5) == 3);
    }

    {
        orderbook_lab::OrderBook book;

        book.add_limit_order(1, orderbook_lab::Side::Buy, 100.0, 5);
        book.add_limit_order(2, orderbook_lab::Side::Buy, 101.0, 8);
        book.add_limit_order(3, orderbook_lab::Side::Sell, 102.0, 4);
        book.add_limit_order(4, orderbook_lab::Side::Sell, 103.0, 6);

        const auto bids = book.bid_levels();
        const auto asks = book.ask_levels();

        assert(bids.size() == 2);
        assert(asks.size() == 2);
        assert(approx(bids[0].price, 101.0));
        assert(bids[0].quantity == 8);
        assert(approx(asks[0].price, 102.0));
        assert(asks[0].quantity == 4);
    }

    {
        orderbook_lab::OrderBook book;

        book.add_limit_order(1, orderbook_lab::Side::Buy, 100.0, 10);

        bool duplicate_thrown = false;

        try {
            book.add_limit_order(1, orderbook_lab::Side::Sell, 101.0, 5);
        } catch (const std::invalid_argument&) {
            duplicate_thrown = true;
        }

        assert(duplicate_thrown);
    }

    {
        orderbook_lab::OrderBook book;

        bool invalid_thrown = false;

        try {
            book.add_limit_order(0, orderbook_lab::Side::Buy, 100.0, 10);
        } catch (const std::invalid_argument&) {
            invalid_thrown = true;
        }

        assert(invalid_thrown);
    }

    {
        orderbook_lab::OrderBook book;

        const auto trades = book.execute_market_order(orderbook_lab::Side::Buy, 10);

        assert(trades.empty());
        assert(book.active_order_count() == 0);
    }

    std::cout << "all order book tests passed\n";
    return 0;
}
