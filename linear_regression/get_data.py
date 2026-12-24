import yfinance as yf
import csv

stock = yf.Ticker("TCS.NS")
data = stock.history(period="1y")
data["Close"].to_csv("TCS.NS")
print(data)