"""
api_fetch.py  -  Stock Buy-Sell Analyzer | MIT WPU DAA Project
---------------------------------------------------------------
Fetches real stock prices using Yahoo Finance (yfinance).
NO API KEY REQUIRED. Completely FREE. No registration needed.

Install once:
    pip install yfinance

Usage:
    python api_fetch.py                  (interactive mode)
    python api_fetch.py TATAMOTORS.NS    (direct symbol)

Symbol formats:
    NSE stocks  : TATAMOTORS.NS, RELIANCE.NS, INFY.NS, TCS.NS
    BSE stocks  : TATAMOTORS.BO, RELIANCE.BO
    US stocks   : AAPL, GOOGL, MSFT, TSLA, IBM
"""

import sys
import os

OUTPUT_FILE = "prices.txt"

# ─────────────────────────────────────────────
#  Check if yfinance is installed
# ─────────────────────────────────────────────
try:
    import yfinance as yf
except ImportError:
    print("\n  ERROR: yfinance is not installed.")
    print("  Run this command first:")
    print("\n      pip install yfinance\n")
    sys.exit(1)


def print_banner():
    print("=" * 50)
    print("  STOCK DATA FETCHER  |  Yahoo Finance (FREE)")
    print("  MIT WPU DAA Project  |  No API key needed")
    print("=" * 50)


# ─────────────────────────────────────────────
#  Fetch prices using yfinance
# ─────────────────────────────────────────────
def fetch_prices(symbol: str, period: str = "3mo") -> list:
    """
    Fetch closing prices for given symbol.
    period options: 1mo, 3mo, 6mo, 1y, 2y
    """
    print(f"\n  Fetching data for : {symbol}")
    print(f"  Period            : {period}")
    print("  Source            : Yahoo Finance (free, no key)\n")

    ticker = yf.Ticker(symbol)
    hist = ticker.history(period=period)

    if hist.empty:
        print(f"  ERROR: No data found for symbol '{symbol}'")
        print("  Check the symbol format:")
        print("    NSE: TATAMOTORS.NS | BSE: TATAMOTORS.BO | US: AAPL")
        sys.exit(1)

    # Extract closing prices, rounded to integers
    prices = [int(round(p)) for p in hist["Close"].tolist()]

    print(f"  Date range : {hist.index[0].date()}  ->  {hist.index[-1].date()}")
    print(f"  Days loaded: {len(prices)}")
    print(f"  Price range: {min(prices)}  to  {max(prices)}")

    return prices


# ─────────────────────────────────────────────
#  Save prices to prices.txt
# ─────────────────────────────────────────────
def save_prices(symbol: str, prices: list):
    with open(OUTPUT_FILE, "w") as f:
        f.write(f"{symbol}\n")
        for p in prices:
            f.write(f"{p}\n")

    print(f"\n  Saved to '{OUTPUT_FILE}' ({len(prices)} entries)")
    print(f"  First 5 prices : {prices[:5]}")
    print(f"  Last  5 prices : {prices[-5:]}")
    print("\n  Now run the C++ program and choose option 2 to load this data.")


# ─────────────────────────────────────────────
#  Popular Indian & US symbols for reference
# ─────────────────────────────────────────────
def show_popular_symbols():
    print("\n  Popular Indian Stocks (NSE):")
    print("    TATAMOTORS.NS   RELIANCE.NS   INFY.NS")
    print("    TCS.NS          WIPRO.NS      HDFCBANK.NS")
    print("    BAJFINANCE.NS   ADANIENT.NS   SBIN.NS")
    print("\n  Popular US Stocks:")
    print("    AAPL   GOOGL   MSFT   AMZN   TSLA   IBM   NVDA")


# ─────────────────────────────────────────────
#  Period selection
# ─────────────────────────────────────────────
def choose_period() -> str:
    print("\n  Select time period:")
    print("  1. Last 1 month  (1mo)  ~22 days")
    print("  2. Last 3 months (3mo)  ~65 days  [default]")
    print("  3. Last 6 months (6mo)  ~130 days")
    print("  4. Last 1 year   (1y)   ~250 days")
    choice = input("\n  Enter choice (1-4) [default=2]: ").strip()
    mapping = {"1": "1mo", "2": "3mo", "3": "6mo", "4": "1y"}
    return mapping.get(choice, "3mo")


# ─────────────────────────────────────────────
#  MAIN
# ─────────────────────────────────────────────
def main():
    print_banner()

    # Get symbol from command line or prompt
    if len(sys.argv) > 1:
        symbol = sys.argv[1].upper()
        period = "3mo"
    else:
        show_popular_symbols()
        symbol = input("\n  Enter stock symbol: ").strip().upper()
        if not symbol:
            print("  No symbol entered. Exiting.")
            return
        period = choose_period()

    prices = fetch_prices(symbol, period)
    save_prices(symbol, prices)


if __name__ == "__main__":
    main()
