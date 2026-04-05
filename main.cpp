#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include "greedy.h"
#include "dp.h"

using namespace std;

// ─────────────────────────────────────────────
//  Utility: print a separator line
// ─────────────────────────────────────────────
void separator() {
    cout << string(50, '=') << "\n";
}

// ─────────────────────────────────────────────
//  Print the price table
// ─────────────────────────────────────────────
void printPrices(const vector<int>& prices) {
    cout << "\n  Day   : ";
    for (int i = 0; i < (int)prices.size(); i++)
        cout << setw(5) << (i + 1);
    cout << "\n  Price : ";
    for (int p : prices)
        cout << setw(5) << p;
    cout << "\n";
}

// ─────────────────────────────────────────────
//  Compare both approaches side by side
// ─────────────────────────────────────────────
void compareApproaches(const vector<int>& prices) {
    separator();
    cout << "  COMPARISON: Greedy vs Dynamic Programming\n";
    separator();
    printPrices(prices);

    SingleResult sg = maxProfitSingle(prices);
    MultiResult  md = maxProfitMultiple(prices);

    printSingleResult(sg);
    printMultiResult(md);

    cout << "\n  Summary:\n";
    cout << "  Greedy  (1 transaction)  : Rs." << sg.maxProfit << "\n";
    cout << "  DP      (N transactions) : Rs." << md.totalProfit << "\n";
    cout << "  Extra profit with DP     : Rs." << (md.totalProfit - sg.maxProfit) << "\n";
}

// ─────────────────────────────────────────────
//  Manual input
// ─────────────────────────────────────────────
vector<int> getManualInput() {
    int n;
    cout << "\n  Enter number of days: ";
    cin >> n;
    vector<int> prices(n);
    cout << "  Enter stock prices for each day:\n";
    for (int i = 0; i < n; i++) {
        cout << "  Day " << (i + 1) << ": ";
        cin >> prices[i];
    }
    return prices;
}

// ─────────────────────────────────────────────
//  Load from file (written by api_fetch.py)
// ─────────────────────────────────────────────
vector<int> loadFromFile(const string& filename) {
    vector<int> prices;
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "  ERROR: Cannot open " << filename << "\n";
        cout << "  Run api_fetch.py first to download stock data.\n";
        return prices;
    }
    string line;
    // First line is ticker symbol (skip it)
    getline(file, line);
    cout << "  Loaded data for: " << line << "\n";
    // Remaining lines are prices
    while (getline(file, line)) {
        if (!line.empty())
            prices.push_back(stoi(line));
    }
    cout << "  " << prices.size() << " days of price data loaded.\n";
    return prices;
}

// ─────────────────────────────────────────────
//  K-transaction menu
// ─────────────────────────────────────────────
void kTransactionMenu(const vector<int>& prices) {
    int k;
    cout << "\n  Enter max number of transactions (k): ";
    cin >> k;
    separator();
    cout << "  AT MOST " << k << " TRANSACTIONS (DP)\n";
    separator();
    printPrices(prices);
    MultiResult res = maxProfitKTransactions(prices, k);
    cout << "\n  Maximum profit with at most " << k
         << " transaction(s): Rs." << res.totalProfit << "\n";
    cout << "  Time Complexity: O(n*k)\n";
}

// ─────────────────────────────────────────────
//  MAIN MENU
// ─────────────────────────────────────────────
int main() {
    vector<int> prices;
    int choice;

    separator();
    cout << "   STOCK BUY-SELL ANALYZER\n";
    cout << "   MIT World Peace University | DAA Project\n";
    separator();

    do {
        cout << "\n  MAIN MENU\n";
        cout << "  1. Enter stock prices manually\n";
        cout << "  2. Load prices from API file (prices.txt)\n";
        cout << "  3. Greedy  - Single Transaction\n";
        cout << "  4. DP      - Multiple Transactions\n";
        cout << "  5. Compare Greedy vs DP\n";
        cout << "  6. DP      - At most K transactions\n";
        cout << "  7. Show current price data\n";
        cout << "  0. Exit\n";
        cout << "\n  Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                prices = getManualInput();
                cout << "  Prices loaded successfully!\n";
                break;

            case 2:
                prices = loadFromFile("prices.txt");
                break;

            case 3:
                if (prices.empty()) { cout << "  No data! Load prices first (1 or 2).\n"; break; }
                separator();
                printPrices(prices);
                printSingleResult(maxProfitSingle(prices));
                break;

            case 4:
                if (prices.empty()) { cout << "  No data! Load prices first (1 or 2).\n"; break; }
                separator();
                printPrices(prices);
                printMultiResult(maxProfitMultiple(prices));
                break;

            case 5:
                if (prices.empty()) { cout << "  No data! Load prices first (1 or 2).\n"; break; }
                compareApproaches(prices);
                break;

            case 6:
                if (prices.empty()) { cout << "  No data! Load prices first (1 or 2).\n"; break; }
                kTransactionMenu(prices);
                break;

            case 7:
                if (prices.empty()) { cout << "  No data loaded yet.\n"; break; }
                printPrices(prices);
                break;

            case 0:
                cout << "\n  Thank you! Exiting...\n";
                break;

            default:
                cout << "  Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
