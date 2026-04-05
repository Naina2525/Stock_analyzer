# Stock Buy-Sell Analyzer
## MIT World Peace University | DAA Project | Semester 4

### Team Members
| Sr.No. | Name               | PRN          |
|--------|--------------------|--------------|
| 1      | Naina K. Sundrani  | 1262252355   |
| 2      | Navya Shukla       | 1262243548   |
| 3      | Anshu Singh        | 1262243516   |
| 4      | Tanushree Walunj   | 1262243564   |

---

### Project Structure
```
StockAnalyzer/
├── main.cpp        ← Menu-driven entry point
├── greedy.cpp/.h   ← Single transaction (Greedy, O(n))
├── dp.cpp/.h       ← Multiple transactions (DP, O(n))
├── api_fetch.py    ← Fetches real stock data from Alpha Vantage API
├── prices.txt      ← Bridge file between Python and C++ (auto-generated)
├── Makefile        ← Build automation
└── README.md
```

---

### How to Build and Run

**Step 1: Compile the C++ program**
```bash
make
# OR manually:
g++ -std=c++17 main.cpp greedy.cpp dp.cpp -o stock_analyzer
```

**Step 2: Install yfinance (one time only)**
```bash
pip install yfinance
```
No API key. No registration. Completely free.

**Step 3: Fetch real stock prices**
```bash
python api_fetch.py                  # interactive with menu
python api_fetch.py TATAMOTORS.NS    # direct symbol
```

**Step 5: Run the C++ analyzer**
```bash
./stock_analyzer
# Choose option 2 to load API data, or option 1 for manual input
```

---

### Algorithms Implemented

| Algorithm | Problem | Time Complexity | Space Complexity |
|-----------|---------|-----------------|------------------|
| Greedy    | Single transaction (buy once, sell once) | O(n) | O(1) |
| DP        | Unlimited transactions | O(n) | O(1) |
| DP        | At most K transactions | O(n×k) | O(k) |

---

### Sample Output
```
==================================================
   STOCK BUY-SELL ANALYZER
   MIT World Peace University | DAA Project
==================================================

--- Greedy Approach (Single Transaction) ---
  Buy  on Day 1 at price Rs.100
  Sell on Day 8 at price Rs.175
  Maximum Profit : Rs.75
  Time Complexity: O(n)

--- Dynamic Programming Approach (Multiple Transactions) ---
  Transaction 1: Buy Day 1 @ Rs.100 --> Sell Day 3 @ Rs.130  | Profit: Rs.30
  Transaction 2: Buy Day 5 @ Rs.120 --> Sell Day 8 @ Rs.175  | Profit: Rs.55
  Total Maximum Profit : Rs.85
  Time Complexity       : O(n)
```

---

### Stock Symbol Notes
- `yfinance` is completely free — no key, no registration, no daily limits
- Indian NSE stocks use `.NS` suffix: `TATAMOTORS.NS`, `RELIANCE.NS`, `INFY.NS`
- US stocks: `AAPL`, `GOOGL`, `MSFT`, `IBM`, `NVDA`
