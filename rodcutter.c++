// rodcutter.c++
// Bryce W. Frazier
// Michael Baran
// Started: 2026_11_17
#include <algorithm>
#include <cstddef>
#include <vector>
#include <iostream>
#include <utility>
#include <chrono>

using std::vector;
using std::size_t;
using std::cout;
using std::pair;
using std::endl;

// Helper functions ####################################################################################
size_t get_len_from_price(vector<size_t> price) {
	size_t len = price.size()-1;

	if (len <=0) { return 0; }
	return len;
}

void print_prices(vector<size_t> prices) {
    cout << "{";
    for (int price : prices) {
        cout << price << ", ";
    }
    cout << "}";
}

void check_result(size_t result, size_t expect, vector<size_t> rod) {
    if (result == expect) {
			cout << "Passed\n";
		} else {
			cout << "Failed, ";
			cout << "Result: " << result
				<< ", Expected: " << expect << "\n";

			cout << "Failed on: ";
			print_prices(rod);
			cout << "\n";
		}
}




// Recursive Algorithm ####################################################################################
size_t recursive_rod(size_t len, vector<size_t> price) {
	// Base Case
	if (price.empty()) { return 0; }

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




// Bottom-Up Dynamic Programming ############################################################################
pair<size_t, vector<size_t>> dynamic_rod(const vector<size_t>& price, size_t len){

	if(price.empty()) return {0, {}};
	vector<size_t> maxRev(len+1, 0);
	vector<size_t> firstCuts(len+1, 0);

	for(size_t j = 1; j <= len; ++j){ // Lengths in increasing order
		size_t best = 0;

		for(size_t i = 1; i <= j; ++i){
			size_t candidate = price[i] + maxRev[j - i];
			if(candidate > best){
				best = candidate;
				firstCuts[j] = i;
			}
		}
		maxRev[j] = best;

	}
	vector<size_t> plan; // Reconstructs the plan
	for(size_t i = len; i > 0; i -= firstCuts[i]){
		plan.push_back(firstCuts[i]);
	}
	return {maxRev[len], plan};


}




// Greedy Algorithm ####################################################################################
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

template<typename Func>
double timeMs(Func algo, size_t repeats= 1){
	volatile size_t tmp = 0; // Some the compiler doesn't optimize the call away
	auto start = std::chrono::steady_clock::now();
	for(size_t i = 0; i < repeats; ++i){
		tmp = algo();
	}
	auto end = std::chrono::steady_clock::now();
	(void)tmp;

	std::chrono::duration<double, std::milli> duration = end - start;
	return duration.count() / repeats;
}




// Tests #############################################################################################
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

	cout << "\n*********Recursive Testing**********" << endl;
	for (size_t i = 0; i < rods.size(); ++i) {
		vector<size_t> rod = rods[i].first;
		size_t expect = rods[i].second;
		size_t result = recursive_rod(rod);

		check_result(result, expect, rod);
	}

	cout << "\n*********Greedy Testing**********" << endl;
	for (size_t i = 0; i < rods.size(); ++i) {
		vector<size_t> rod = rods[i].first;
		size_t expect = rods[i].second;
		size_t result = greedy_heuristic(rod);

		check_result(result, expect, rod);
	}

	cout << "\n**********Bottom-up Testing**********" << endl;
	for(size_t i = 0; i < rods.size(); ++i){
		vector<size_t> rod = rods[i].first;
		size_t expect = rods[i].second;
		auto result = dynamic_rod(rod, get_len_from_price(rod));
		size_t sum = 0;

		check_result(result.first, expect, rod);

		// Vaildate Cuts
		for (size_t cut : result.second) {
		    sum += rod[cut];
		}
		if (sum == result.first) {
		    cout << ".. and best cuts are vaild.\n";
		} else {
		    cout << "...but cuts for: ";
			print_prices(rod);
			cout << ", have invaid cuts: ";
			print_prices(result.second);
			cout << ". Selected cuts prices sum to: " << sum
			    << " but " << expect << " was expected\n";
		}


	}

	cout << "\n**********Big Data Benchmark**********" << endl;
	vector<size_t> bigData; // Create big price range
	for(size_t i = 0; i < 20; ++i){
		bigData.push_back(i);
	}

	cout << "Results || recursive: "<<recursive_rod(bigData) << " || Greedy: " << greedy_heuristic(bigData)
		<< " || Dynamic : " << dynamic_rod(bigData, bigData.size()-1).first << endl;

	cout << "\nTiming each function" << endl;
	cout << "Recursive algorithm took: " << timeMs([&] { return recursive_rod(bigData);}, 10) << endl;
	cout << "Greedy algorithm took: " << timeMs([&] { return greedy_heuristic(bigData);}, 10) << endl;
	cout << "Dynamic algorithm took: " << timeMs([&]{ return dynamic_rod(bigData, bigData.size()-1).first;}, 10) << endl;



	return 0;
}
