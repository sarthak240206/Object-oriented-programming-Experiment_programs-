#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <string>
#include <sstream>
#include <ctime>
#include <limits> // for clearing invalid input

using namespace std;

struct Expense {
    string date;
    string time;
    string category;
    double amount;
    string note;
};

const string FILENAME = "expenses.txt";

// Function declarations
void loadExpenses(vector<Expense>& expenses);
void saveExpenses(const vector<Expense>& expenses);
void addExpense(vector<Expense>& expenses);
void viewExpenses(const vector<Expense>& expenses);
void deleteExpense(vector<Expense>& expenses);
void showSummary(const vector<Expense>& expenses);
string getCurrentDate();
string getCurrentTime();
void line() { cout << "------------------------------------------------------------\n"; }

int main() {
    vector<Expense> expenses;
    loadExpenses(expenses);

    char choice;
    do {
        line();
        cout << "💰  EXPENSE TRACKER MENU 💰\n";
        line();
        cout << "[A] Add Expense\n";
        cout << "[V] View All Expenses\n";
        cout << "[D] Delete Expense\n";
        cout << "[S] Show Summary\n";
        cout << "[E] Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear input buffer

        switch (choice) {
        case 'A': addExpense(expenses); break;
        case 'V': viewExpenses(expenses); break;
        case 'D': deleteExpense(expenses); break;
        case 'S': showSummary(expenses); break;
        case 'E':
            saveExpenses(expenses);
            cout << "\nExiting... Data saved successfully!\n";
            break;
        default:
            cout << "Invalid choice! Please enter A, V, D, S, or E.\n";
        }

    } while (choice != 'E');

    return 0;
}

// --------------------- FUNCTIONS ---------------------

string getCurrentDate() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    stringstream ss;
    ss << 1900 + ltm->tm_year << "-"
       << setw(2) << setfill('0') << 1 + ltm->tm_mon << "-"
       << setw(2) << setfill('0') << ltm->tm_mday;
    return ss.str();
}

string getCurrentTime() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    stringstream ss;
    ss << setw(2) << setfill('0') << ltm->tm_hour << ":"
       << setw(2) << setfill('0') << ltm->tm_min << ":"
       << setw(2) << setfill('0') << ltm->tm_sec;
    return ss.str();
}

void loadExpenses(vector<Expense>& expenses) {
    ifstream file(FILENAME);
    if (!file.is_open()) return;

    Expense e;
    while (getline(file, e.date, ',') &&
           getline(file, e.time, ',') &&
           getline(file, e.category, ',') &&
           (file >> e.amount).ignore() &&
           getline(file, e.note)) {
        expenses.push_back(e);
    }
    file.close();
}

void saveExpenses(const vector<Expense>& expenses) {
    ofstream file(FILENAME, ios::trunc);
    for (auto& e : expenses)
        file << e.date << "," << e.time << "," << e.category << "," << e.amount << "," << e.note << "\n";
    file.close();
}

void addExpense(vector<Expense>& expenses) {
    Expense e;
    int dateChoice;
    cout << "\nDo you want to use current date and time?\n1. Yes\n2. No (Enter manually)\nEnter choice: ";

    while (!(cin >> dateChoice) || (dateChoice != 1 && dateChoice != 2)) {
        cout << "Invalid input. Please enter 1 or 2: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore();

    if (dateChoice == 1) {
        e.date = getCurrentDate();
        e.time = getCurrentTime();
    } else {
        cout << "Enter date (YYYY-MM-DD): ";
        getline(cin, e.date);
        cout << "Enter time (HH:MM:SS): ";
        getline(cin, e.time);
    }

    cout << "Enter category (e.g., Food, Travel, Bills): ";
    getline(cin, e.category);

    cout << "Enter amount: ";
    while (!(cin >> e.amount) || e.amount < 0) {
        cout << "Invalid amount. Enter a positive number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore();

    cout << "Enter note: ";
    getline(cin, e.note);

    expenses.push_back(e);
    saveExpenses(expenses);

    cout << "\n✅ Expense added successfully!\n";
    cout << "Saved on: " << e.date << " " << e.time << "\n";
}

void viewExpenses(const vector<Expense>& expenses) {
    if (expenses.empty()) {
        cout << "\nNo expenses recorded.\n";
        return;
    }

    line();
    cout << left << setw(12) << "Date"
         << setw(10) << "Time"
         << setw(15) << "Category"
         << setw(10) << "Amount"
         << "Note\n";
    line();

    int index = 1;
    for (const auto& e : expenses) {
        cout << left << setw(12) << e.date
             << setw(10) << e.time
             << setw(15) << e.category
             << setw(10) << e.amount
             << e.note << "\n";
        index++;
    }
}

void deleteExpense(vector<Expense>& expenses) {
    if (expenses.empty()) {
        cout << "\nNo expenses to delete.\n";
        return;
    }

    viewExpenses(expenses);
    cout << "\nEnter the index (1 - " << expenses.size() << ") of expense to delete: ";

    int index;
    while (!(cin >> index) || index < 1 || index > (int)expenses.size()) {
        cout << "Invalid index. Try again: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    expenses.erase(expenses.begin() + index - 1);
    saveExpenses(expenses);
    cout << "Expense deleted successfully.\n";
}

void showSummary(const vector<Expense>& expenses) {
    if (expenses.empty()) {
        cout << "\nNo data to summarize.\n";
        return;
    }

    double total = 0;
    for (const auto& e : expenses)
        total += e.amount;

    line();
    cout << "💵 Total Expenses: ₹" << fixed << setprecision(2) << total << "\n";
    line();
}