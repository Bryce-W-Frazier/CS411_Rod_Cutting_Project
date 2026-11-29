// rodcutter.c++
// Bryce W. Frazier
// Started: 2026_11_17
#include <algorithm>
#include <cstddef>
#include <vector>
#include <iostream>

using std::vector;
using std::size_t;
using std::cout;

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

// Tests
int main() {
    // Test rods
    vector<vector<size_t>> rods = {
        {0, 1, 1, 1, 100},      // Whole rod
        {0, 1, 2, 3, 4, 5, 6},  // Many pieces
        {0, 1, 2, 3, 4},        // Greedy counter-example
        {0, 1},                 // Edge case: Length of 1
        {0, 1, 5, 8, 9},
    };

    // Answer Keys
    vector<size_t> bestPrices = {
        100, // Whole rod
        6,   // Many pieces
        4,   // Greedy counter-example
        1,   // Edge case: length of 1
        10,
    };

    // recursive_rod() test
    for (size_t i = 0; i < rods.size(); ++i) {
        if (recursive_rod(rods[i]) == bestPrices[i]) {
            cout << "Passed\n";
        } else {
            cout << "Failed\n";
        }
    }

    return 0;
}
