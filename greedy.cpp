#include "greedy.h"
#include <iostream>
#include <climits>
using namespace std;

// Greedy approach: Single transaction (buy once, sell once)
// Time Complexity: O(n)  |  Space Complexity: O(1)
SingleResult maxProfitSingle(const vector<int>& prices) {
    SingleResult result = {0, -1, -1, -1, -1};
    if (prices.size() < 2) return result;

    int minPrice = INT_MAX;
    int minDay = 0;
    int tempMinDay = 0;

    for (int i = 0; i < (int)prices.size(); i++) {
        if (prices[i] < minPrice) {
            minPrice = prices[i];
            tempMinDay = i;
        }
        int profit = prices[i] - minPrice;
        if (profit > result.maxProfit) {
            result.maxProfit = profit;
            result.buyDay   = tempMinDay + 1;   // 1-indexed
            result.sellDay  = i + 1;
            result.buyPrice  = minPrice;
            result.sellPrice = prices[i];
            minDay = tempMinDay;
        }
    }
    return result;
}

void printSingleResult(const SingleResult& result) {
    cout << "\n--- Greedy Approach (Single Transaction) ---\n";
    if (result.maxProfit == 0) {
        cout << "  No profitable transaction possible.\n";
        return;
    }
    cout << "  Buy  on Day " << result.buyDay
         << " at price Rs." << result.buyPrice  << "\n";
    cout << "  Sell on Day " << result.sellDay
         << " at price Rs." << result.sellPrice << "\n";
    cout << "  Maximum Profit : Rs." << result.maxProfit << "\n";
    cout << "  Time Complexity: O(n)\n";
}
