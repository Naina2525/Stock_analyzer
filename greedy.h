#ifndef GREEDY_H
#define GREEDY_H

#include <vector>
#include <string>

struct SingleResult {
    int maxProfit;
    int buyDay;
    int sellDay;
    int buyPrice;
    int sellPrice;
};

SingleResult maxProfitSingle(const std::vector<int>& prices);
void printSingleResult(const SingleResult& result);

#endif
