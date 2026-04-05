#ifndef DP_H
#define DP_H

#include <vector>
#include <string>

struct Transaction {
    int buyDay;
    int sellDay;
    int buyPrice;
    int sellPrice;
    int profit;
};

struct MultiResult {
    int totalProfit;
    std::vector<Transaction> transactions;
};

// Multiple unlimited transactions
MultiResult maxProfitMultiple(const std::vector<int>& prices);

// At most K transactions
MultiResult maxProfitKTransactions(const std::vector<int>& prices, int k);

void printMultiResult(const MultiResult& result);

#endif
