# Shop Order & Receipt Calculator

A single-file C++ console tool for small shops and sellers to enter customer orders, apply automatic threshold discounts, calculate change, print a formatted receipt, and append sales records to text and CSV files.

## Why This Tool Is Useful
* **Fast order math:** Calculates item line totals, subtotals, threshold discounts, final totals, and cash change in one flow.
* **Input validation:** Rejects empty item names, invalid numbers, non-positive quantities, and cash payments lower than the total due.
* **Persistent sales logs:** Appends each receipt to `receipts.txt` and each item line to `orders_log.csv` without overwriting earlier orders.

## Sample Run
```text
Item name (or type 'done' to finish): Iced Coffee
Unit price: 25000
Quantity: 2
Added: Iced Coffee x2 = 50000.00

Item name (or type 'done' to finish): Pastry Box
Unit price: 60000
Quantity: 1
Added: Pastry Box x1 = 60000.00

Item name (or type 'done' to finish): done

Subtotal : 110000.00
Discount : -11000.00
Total Due: 99000.00
Cash paid: 100000
Change     : 1000.00

================ RECEIPT ================
Iced Coffee (2 x 25000.00) : 50000.00
Pastry Box (1 x 60000.00) : 60000.00
-----------------------------------------
Subtotal   : 110000.00
Discount   : -11000.00
Total Due  : 99000.00
Cash Paid  : 100000.00
Change     : 1000.00
=========================================
Saved receipt to receipts.txt
Appended item rows to orders_log.csv
