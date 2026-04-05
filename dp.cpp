#include "dp.h"
#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

// DP Approach: Unlimited transactions
// Add profit for every upward price movement
// Time Complexity: O(n)  |  Space Complexity: O(1)
MultiResult maxProfitMultiple(const vector<int>& prices) {
    MultiResult result;
    result.totalProfit = 0;
    int n = prices.size();
    if (n < 2) return result;

    int i = 0;
    while (i < n - 1) {
        // Find local minimum (buy point)
        while (i < n - 1 && prices[i] >= prices[i + 1]) i++;
        if (i == n - 1) break;
        int buyDay = i;

        // Find local maximum (sell point)
        while (i < n - 1 && prices[i] <= prices[i + 1]) i++;
        int sellDay = i;

        Transaction t;
        t.buyDay    = buyDay + 1;  // 1-indexed
        t.sellDay   = sellDay + 1;
        t.buyPrice  = prices[buyDay];
        t.sellPrice = prices[sellDay];
        t.profit    = t.sellPrice - t.buyPrice;

        result.totalProfit += t.profit;
        result.transactions.push_back(t);
    }
    return result;
}

// DP Approach: At most K transactions
// Time Complexity: O(n*k)  |  Space Complexity: O(k)
MultiResult maxProfitKTransactions(const vector<int>& prices, int k) {
    MultiResult result;
    result.totalProfit = 0;
    int n = prices.size();
    if (n < 2 || k == 0) return result;

    // If k >= n/2, it's same as unlimited
    if (k >= n / 2) return maxProfitMultiple(prices);

    // dp[i][0] = max profit with i transactions where we don't hold stock
    // dp[i][1] = max profit with i transactions where we hold stock
    vector<int> buy(k + 1, INT_MIN);
    vector<int> sell(k + 1, 0);

    for (int price : prices) {
        for (int j = k; j >= 1; j--) {
            sell[j] = max(sell[j], buy[j] + price);
            buy[j]  = max(buy[j],  sell[j-1] - price);
        }
    }

    result.totalProfit = sell[k];
    // For k-transaction, we return total profit only (day tracking needs full DP table)
    if (result.totalProfit > 0) {
        Transaction t;
        t.buyDay = t.sellDay = t.buyPrice = t.sellPrice = 0;
        t.profit = result.totalProfit;
        result.transactions.push_back(t);
    }
    return result;
}

void printMultiResult(const MultiResult& result) {
    cout << "\n--- Dynamic Programming Approach (Multiple Transactions) ---\n";
    if (result.totalProfit == 0 || result.transactions.empty()) {
        cout << "  No profitable transactions possible.\n";
        return;
    }
    int idx = 1;
    for (const auto& t : result.transactions) {
        if (t.buyDay > 0) {
            cout << "  Transaction " << idx++ << ": "
                 << "Buy Day " << t.buyDay  << " @ Rs." << t.buyPrice
                 << " --> "
                 << "Sell Day " << t.sellDay << " @ Rs." << t.sellPrice
                 << "  | Profit: Rs." << t.profit << "\n";
        }
    }
    cout << "  Total Maximum Profit : Rs." << result.totalProfit << "\n";
    cout << "  Time Complexity       : O(n)\n";
}
