#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <vector>
#include <limits>
#include <algorithm>
#include <cctype>

using namespace std;

struct OrderItem {
    string name;
    double unit_price;
    int quantity;
    double line_total;
};

void clear_bad_input() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

double read_double_min(const string& prompt, double min_val) {
    double value = 0.0;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= min_val) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input. Enter a number at least " << min_val << ".\n";
        clear_bad_input();
    }
}

int read_int_min(const string& prompt, int min_val) {
    int value = 0;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= min_val) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input. Enter a whole number at least " << min_val << ".\n";
        clear_bad_input();
    }
}

string to_lower(string text) {
    for (char& ch : text) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return text;
}

string escape_csv(const string& field) {
    string escaped = "\"";
    for (char ch : field) {
        if (ch == '"') {
            escaped += "\"\"";
        } else {
            escaped += ch;
        }
    }
    escaped += "\"";
    return escaped;
}

vector<OrderItem> collect_items() {
    vector<OrderItem> items;
    while (true) {
        cout << "Item name (or type 'done' to finish): ";
        string name;
        getline(cin, name);

        if (to_lower(name) == "done") {
            break;
        }
        if (name.empty()) {
            cout << "Item name cannot be empty.\n";
            continue;
        }

        double price = read_double_min("Unit price: ", 0.0);
        int qty = read_int_min("Quantity: ", 1);

        OrderItem item{name, price, qty, price * qty};
        items.push_back(item);
        cout << "Added: " << item.name << " x" << item.quantity
             << " = " << fixed << setprecision(2) << item.line_total << "\n\n";
    }
    return items;
}

double calculate_subtotal(const vector<OrderItem>& items) {
    double subtotal = 0.0;
    for (const auto& item : items) {
        subtotal += item.line_total;
    }
    return subtotal;
}

double calculate_discount(double subtotal, double threshold, double rate) {
    if (subtotal >= threshold) {
        return subtotal * rate;
    }
    return 0.0;
}

void write_receipt(ostream& out, const vector<OrderItem>& items, double subtotal,
                   double discount, double final_total, double cash_paid, double change) {
    out << "\n================ RECEIPT ================\n";
    out << fixed << setprecision(2);
    for (const auto& item : items) {
        out << item.name << " (" << item.quantity << " x " << item.unit_price
            << ") : " << item.line_total << "\n";
    }
    out << "-----------------------------------------\n";
    out << "Subtotal   : " << subtotal << "\n";
    out << "Discount   : -" << discount << "\n";
    out << "Total Due  : " << final_total << "\n";
    out << "Cash Paid  : " << cash_paid << "\n";
    out << "Change     : " << change << "\n";
    out << "=========================================\n";
}

bool save_receipt_txt(const string& filename, const vector<OrderItem>& items,
                      double subtotal, double discount, double final_total,
                      double cash_paid, double change) {
    ofstream file(filename, ios::app);
    if (!file.is_open()) {
        return false;
    }
    write_receipt(file, items, subtotal, discount, final_total, cash_paid, change);
    return true;
}

bool save_order_csv(const string& filename, const vector<OrderItem>& items,
                    double discount, double final_total) {
    bool write_header = false;
    ifstream check_file(filename, ios::ate);
    if (!check_file.good() || check_file.tellg() == 0) {
        write_header = true;
    }
    check_file.close();

    ofstream file(filename, ios::app);
    if (!file.is_open()) {
        return false;
    }

    if (write_header) {
        file << "Item,UnitPrice,Quantity,LineTotal,OrderDiscount,OrderTotalDue\n";
    }

    file << fixed << setprecision(2);
    for (const auto& item : items) {
        file << escape_csv(item.name) << ","
             << item.unit_price << ","
             << item.quantity << ","
             << item.line_total << ","
             << discount << ","
             << final_total << "\n";
    }
    return true;
}

int main() {
    const double DISCOUNT_THRESHOLD = 100000.0;
    const double DISCOUNT_RATE = 0.10;
    const string RECEIPT_TXT = "receipts.txt";
    const string ORDERS_CSV = "orders_log.csv";

    vector<OrderItem> items = collect_items();
    if (items.empty()) {
        cout << "No items entered. Order cancelled.\n";
        return 0;
    }

    double subtotal = calculate_subtotal(items);
    double discount = calculate_discount(subtotal, DISCOUNT_THRESHOLD, DISCOUNT_RATE);
    double final_total = subtotal - discount;

    cout << fixed << setprecision(2);
    cout << "\nSubtotal : " << subtotal << "\n";
    cout << "Discount : -" << discount << "\n";
    cout << "Total Due: " << final_total << "\n";

    double cash_paid = read_double_min("Cash paid: ", final_total);
    double change = cash_paid - final_total;

    write_receipt(cout, items, subtotal, discount, final_total, cash_paid, change);

    if (save_receipt_txt(RECEIPT_TXT, items, subtotal, discount, final_total, cash_paid, change)) {
        cout << "Saved receipt to " << RECEIPT_TXT << "\n";
    } else {
        cout << "Warning: Could not open " << RECEIPT_TXT << " for writing.\n";
    }

    if (save_order_csv(ORDERS_CSV, items, discount, final_total)) {
        cout << "Appended item rows to " << ORDERS_CSV << "\n";
    } else {
        cout << "Warning: Could not open " << ORDERS_CSV << " for writing.\n";
    }

    return 0;
}
