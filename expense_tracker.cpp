#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

struct Expense {
    string category;
    string description;
    double amount;
    string date; // format: DD/MM/YYYY
};

// Function to add a new expense
void addExpense(vector<Expense>& expenses) {
    Expense e;
    cout << "\nEnter category (Food/Transport/Bills/Other): ";
    cin >> e.category;
    cin.ignore();
    cout << "Enter description: ";
    getline(cin, e.description);
    cout << "Enter amount: ₹";
    cin >> e.amount;
    cout << "Enter date (DD/MM/YYYY): ";
    cin >> e.date;
    expenses.push_back(e);
    cout << "✅ Expense added successfully!\n";
}

// Function to save expenses to file
void saveToFile(const vector<Expense>& expenses, const string& filename) {
    ofstream file(filename);
    for (const auto& e : expenses) {
        file << e.category << "," << e.description << "," << e.amount << "," << e.date << "\n";
    }
    file.close();
}

// Function to load expenses from file
void loadFromFile(vector<Expense>& expenses, const string& filename) {
    ifstream file(filename);
    expenses.clear();
    if (!file) return; // If file doesn’t exist yet

    string line;
    while (getline(file, line)) {
        Expense e;
        size_t pos1 = line.find(',');
        size_t pos2 = line.find(',', pos1 + 1);
        size_t pos3 = line.find(',', pos2 + 1);

        e.category = line.substr(0, pos1);
        e.description = line.substr(pos1 + 1, pos2 - pos1 - 1);
        e.amount = stod(line.substr(pos2 + 1, pos3 - pos2 - 1));
        e.date = line.substr(pos3 + 1);
        expenses.push_back(e);
    }
    file.close();
}

// Function to display all expenses
void viewExpenses(const vector<Expense>& expenses) {
    cout << "\n==================== Expense List ====================\n";
    cout << left << setw(15) << "Category" 
         << setw(25) << "Description" 
         << setw(10) << "Amount" 
         << setw(12) << "Date" << endl;
    cout << "------------------------------------------------------\n";

    for (const auto& e : expenses) {
        cout << left << setw(15) << e.category
             << setw(25) << e.description
             << "₹" << setw(9) << e.amount
             << setw(12) << e.date << endl;
    }
}

// Function to generate monthly report
void monthlyReport(vector<Expense> expenses) {
    string month;
    cout << "\nEnter month (MM/YYYY): ";
    cin >> month;

    vector<Expense> monthly;
    for (auto& e : expenses) {
        if (e.date.find(month) != string::npos)
            monthly.push_back(e);
    }

    if (monthly.empty()) {
        cout << "⚠️ No records found for " << month << endl;
        return;
    }

    // Sort by amount (descending)
    sort(monthly.begin(), monthly.end(), [](Expense a, Expense b) {
        return a.amount > b.amount;
    });

    double total = 0;
    cout << "\n================ Monthly Report =================\n";
    cout << left << setw(15) << "Category"
         << setw(25) << "Description"
         << setw(10) << "Amount"
         << setw(12) << "Date" << endl;
    cout << "-------------------------------------------------\n";

    for (const auto& e : monthly) {
        cout << left << setw(15) << e.category
             << setw(25) << e.description
             << "₹" << setw(9) << e.amount
             << setw(12) << e.date << endl;
        total += e.amount;
    }

    cout << "-------------------------------------------------\n";
    cout << "Total Expense for " << month << ": ₹" << total << endl;
}

int main() {
    vector<Expense> expenses;
    string filename = "expenses.txt";

    loadFromFile(expenses, filename);

    int choice;
    do {
        cout << "\n================ Expense Tracker =================\n";
        cout << "1. Add Expense\n";
        cout << "2. View All Expenses\n";
        cout << "3. Monthly Report\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addExpense(expenses);
                saveToFile(expenses, filename);
                break;
            case 2:
                viewExpenses(expenses);
                break;
            case 3:
                monthlyReport(expenses);
                break;
            case 4:
                cout << "💾 Saving data and exiting...\n";
                saveToFile(expenses, filename);
                break;
            default:
                cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 4);

    return 0;
}
