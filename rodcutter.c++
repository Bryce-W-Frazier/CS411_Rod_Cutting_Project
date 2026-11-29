// rodcutter.c++
// Bryce W. Frazier
// Started: 2026_11_17
#include <algorithm>
#include <cstddef>
#include <vector>
#include <iostream>
#include <utility>

using std::vector;
using std::size_t;
using std::cout;
using std::pair;

// Helper functions
size_t get_len_from_price(vector<size_t> price) {
    size_t len = price.size()-1;

    if (len <=0) { return 0; }
    return len;
}

// Recursive Algorithm
size_t recursive_rod(size_t len, vector<size_t> price) {
    // Base Case
    if (len <= 0) { return 0; }

    // Recursive Case
    size_t maxProfit = 0;
    for (size_t i = 1; i <= len; ++i){
        size_t profit = price[i] + recursive_rod(len-i, price);
        maxProfit = std::max(maxProfit, profit);
    }
    return maxProfit;
}

size_t recursive_rod(vector<size_t> price) {
    return recursive_rod(get_len_from_price(price), price);
}


// Bottom-Up Dynamic Programming

// Greedy Algorithm
size_t greedy_heuristic(size_t len, vector<size_t> prices) {
    vector<pair<double, size_t>> ratios;
    size_t profit = 0;

    // Find best price per-length
    for (size_t i = 1; i <= len && i < prices.size(); ++i) {
        double value = static_cast<double>(prices[i]) / (i);
        ratios.push_back({value, i}); // {price per unit, piece len}
    }
    sort(ratios.begin(), ratios.end(),
        [](const auto& a, const auto& b) {
             return a.first > b.first;
        });

    // Find greedy profit
    while (len > 0) {
        bool cutted = false;

        for (size_t i = 0; i < ratios.size(); ++i) {
           if(ratios[i].second <= len) {
               profit += prices[ratios[i].second];
               len -= ratios[i].second;
               cutted = true;
               break;
           }
        }

        if (!cutted) { break; }
    }
    return profit;
}

size_t greedy_heuristic(vector<size_t> price) {
    return greedy_heuristic(get_len_from_price(price), price);
}

// Tests
int main() {
    //              <Test Rods, Expected Profit>
    vector<pair<vector<size_t>, size_t>> rods = {
        {{0, 1, 1, 1, 100},     100},   // Whole rod
        {{0, 1, 2, 3, 4, 5, 6},   6},   // Many pieces
        {{0, 1, 5, 8, 9},        10},   // Greedy counter-example
        {{0, 1, 2, 3, 4},         4},
        {{0, 1},                  1},   // Edge case: Length of 1
        {{},                      0},   // Edge case: Length of 0
    };

    // recursive_rod() test
    for (size_t i = 0; i < rods.size(); ++i) {
        vector<size_t> rod = rods[i].first;
        size_t expect = rods[i].second;
        size_t result = greedy_heuristic(rod);

        if (result == expect) {
            cout << "Passed\n";
        } else {
            cout << "Failed\n";
            cout << "Result: " << result
                << ", expected: " << expect << "\n";
        }
    }

    return 0;
}
