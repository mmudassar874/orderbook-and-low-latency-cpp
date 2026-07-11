# Order Book and Low-Latency C++

![C++ Tests](https://github.com/mmudassar874/orderbook-and-low-latency-cpp/actions/workflows/cpp-tests.yml/badge.svg?branch=main)

Public C++ order book lab focused on clean foundations for trading-system engineering.

This repository demonstrates a simple tested limit order book:

- Add limit orders
- Cancel orders
- Best bid
- Best ask
- Spread calculation
- Price-level aggregation
- FIFO matching at the same price level
- Market order execution
- CMake build
- C++ tests
- GitHub Actions CI

This is an educational and portfolio repository. It does not contain private AlphaQuant V12 code, broker credentials, real exchange connectivity, live execution logic, real tick data, strategy thresholds, or financial advice.

---

## Why This Repo Exists

Order books are a core concept in electronic trading.

A serious trading engineer should understand:

- Bid and ask sides
- Price-time priority
- Liquidity levels
- Spread
- Aggressive vs resting orders
- Partial fills
- Order cancellation
- Matching behavior
- Deterministic tests

This repository is the public starting point for my order book and low-latency C++ track.

---

## Current Scope

This version is intentionally simple.

It uses standard C++ containers and prioritizes correctness, clarity, and tests.

Future improvements may include:

- Microbenchmarks
- Latency measurement
- Memory-pool allocation
- Cache-friendly data layout
- Custom price ladder
- Event replay
- Synthetic market data feed
- Order book snapshots

---

## Build

    cmake -S . -B build
    cmake --build build
    ctest --test-dir build --output-on-failure

---

## Maintainer

**Muhammad Mudassir**  
Self-taught quantitative trading systems developer and FinTech SaaS founder.

---

## Benchmark Harness

This repository includes a simple benchmark executable for public-safe synthetic order book operations.

It measures:

- Limit order insertion
- Market order matching
- Active order count after matching
- Best bid and best ask after synthetic operations

Run locally:

    cmake -S . -B build
    cmake --build build

On Windows with Visual Studio generator:

    .\build\Debug\orderbook_benchmark.exe

On single-config generators:

    .\build\orderbook_benchmark.exe

This is not an HFT-grade benchmark. It is an educational harness for measuring basic order book behavior and preparing future low-latency improvements.
