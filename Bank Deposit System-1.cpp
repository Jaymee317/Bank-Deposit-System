#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <sstream>
#include <cctype>
#include <windows.h>
using namespace std;

// ANSI Color Codes
#define RESET   "\033[0m"
#define BLACK   "\033[30m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"
#define BOLD    "\033[1m"

// Background colors
#define BG_BLACK "\033[40m"
#define BG_RED   "\033[41m"
#define BG_GREEN "\033[42m"

// Rainbow colors for menu
#define COLOR1  "\033[38;5;196m"  // Red
#define COLOR2  "\033[38;5;214m"  // Orange
#define COLOR3  "\033[38;5;226m"  // Yellow
#define COLOR4  "\033[38;5;46m"   // Green
#define COLOR5  "\033[38;5;21m"   // Blue
#define COLOR6  "\033[38;5;93m"   // Purple

// Function to set console to black background
void setBlackBackground() {
    system("color 0F");  // 0 = black background, F = white text
    cout << BG_BLACK << BLACK;  // ANSI codes for black background
}

bool loaded = false;
int Global_option; //main function
string idate;
int year = 0;
int month = 0;
int day = 0;

class AccountRecord
{
private:
    string AccountNumber;
    string AccountTier;
    string CustomerName;
    double Savings;

public:
    AccountRecord() {
        AccountNumber = "";
        AccountTier = "";
        CustomerName = "";
        Savings = 0.0;
    }
    AccountRecord(string accNum, string tier, string name, double savings) {
        AccountNumber = accNum;
        AccountTier = tier;
        CustomerName = name;
        Savings = savings;
    }

    string getAccountNumber() const { return AccountNumber; }
    string getAccountTier() const { return AccountTier; }
    string getCustomerName() const { return CustomerName; }
    double getSavings() const { return Savings; }

    void setAccountNumber(const string& accNum) {
        AccountNumber = accNum;
    }

    int setCustomerName(const string& name) {
        // check length
        if (name.length() == 0 || name.length() > 30) {
            return 1;
        }

        // check space
        size_t spacePos = name.find(' ');
        if (spacePos == string::npos || spacePos == 0 || spacePos == name.length() - 1) {
            return 2;
        }

        // let surname to uppercase
        string surname = name.substr(0, spacePos);
        string givenName = name.substr(spacePos + 1);
        transform(surname.begin(), surname.end(), surname.begin(), ::toupper);

        CustomerName = surname + " " + givenName;
        return 0;
    }

    bool setAccountTier(const string& tier) {
        if (tier == "Gold" || tier == "Silver" || tier == "Bronze" || tier == "Regular") {
            AccountTier = tier;
            return true;
        }
        return false;
    }

    int setSavings(double amount) {
        // check neg and 2 d.p.
        if (amount >= 0 && amount == round(amount * 100) / 100) {
            Savings = amount;
            return 0;
        }
        return 1;
    }

    int setSavings(const string& amountStr) {
        try {
            double amount = stod(amountStr);
            return setSavings(amount);
        }
        //Invalid number format
        catch (const exception&) {
            return 2;
        }
    }

    void credit(double amount) {
        if (amount > 0) {
            Savings += amount;
        }
    }

    bool debit(double amount) {
        if (amount > 0 && amount <= Savings) {
            Savings -= amount;
            return true;
        }
        return false;
    }
};


class DepositRecord
{
private:
    string AccountNumber;
    int DepositTenure;
    string OpeningDate;
    double Deposit;
    string MaturityDate;

public:
    DepositRecord(string accNum, int tenure, string openDate, double deposit, string maturityDate) {
        AccountNumber = accNum;
        DepositTenure = tenure;
        OpeningDate = openDate;
        Deposit = deposit;
        MaturityDate = maturityDate;
    }

    string getAccountNumber() const { return AccountNumber; }
    int getDepositTenure() const { return DepositTenure; }
    string getOpeningDate() const { return OpeningDate; }
    double getDeposit() const { return Deposit; }
    string getMaturityDate() const { return MaturityDate; }

};

struct InterestRate {
    string AccountTier;
    int DepositTenure;
    double Rate;
};

struct Transaction {
    string Type;        // "Withdraw" or "Transfer"
    double Amount;
    string Source;
    string Target;      // if not applicable "N.A."
    string Date;
};

vector<AccountRecord> accounts;
vector<DepositRecord> deposits;
vector<InterestRate> Interest;
vector<Transaction> transactions;

//Calculate bonus interest ratio
double getBonusInterestRatio(const string& tier) {
    if (tier == "Gold") return 0.1;
    if (tier == "Silver") return 0.05;
    if (tier == "Bronze") return 0.01;
    return 0.00;  // Regular
}

bool loadedIsTrue() {
    if (!loaded) {
        cout << RED << "Error: Starting data has not been loaded.\n\n" << RESET << endl;
        return false;
    }
    else if (loaded && Global_option == '1') {
        cout << GREEN << "Starting data loaded successfully!\n\n" << RESET << endl;
        return true;
    }
    else {
        return true;
    }
};

bool checkDate(string& date) {
    bool valid = false;

    for (int i = 1; i <= 3; i++) {
        cout << "Please enter current date (YYYY-MM-DD): ";
        getline(cin, date);
        cout << "\n" << endl;

        try {
            year = stoi(date.substr(0, 4));
            month = stoi(date.substr(5, 2));
            day = stoi(date.substr(8, 2));
            valid = true;
        }
        catch (const invalid_argument&) {
            valid = false;
        }
        catch (const out_of_range&) {
            valid = false;
        }

        if ((date.length() != 10) || (date[4] != '-') || (date[7] != '-')) {
            valid = false;
        }
        else if (month < 1 || month > 12 || year != 2025) {
            valid = false;
        }
        else if (month == 1 || month == 3 || month == 5 || month == 7 || month == 8 || month == 10 || month == 12) {
            valid = (day >= 1 && day <= 31);
        }
        else if (month == 4 || month == 6 || month == 9 || month == 11) {
            valid = (day >= 1 && day <= 30);
        }
        else if (month == 2) {
            valid = (day >= 1 && day <= 28);
        }

        if (valid)
            return true;
        else
            cout << RED << "Incorrect date input! (Attempt: " << i << "/3)\n" << RESET;
    }
    return false;
}

void findAccountIndex(string Acc_num, int& acc_index) {
    for (int i = 0; i < accounts.size(); i++) {
        if (accounts[i].getAccountNumber() == Acc_num) {
            acc_index = i;
            break;
        }
    }
}

bool isDepositExpired(int i) {
    int i_year = stoi(idate.substr(0, 4));
    int i_month = stoi(idate.substr(5, 2));
    int i_day = stoi(idate.substr(8, 2));
    int year = stoi(deposits[i].getMaturityDate().substr(0, 4));
    int month = stoi(deposits[i].getMaturityDate().substr(5, 2));
    int day = stoi(deposits[i].getMaturityDate().substr(8, 2));

    if (i_year > year)
        return true;
    else if (i_year < year)
        return false;
    else if (i_month > month)
        return true;
    else if (i_month < month)
        return false;
    else if (i_day >= day)
        return true;
    else if (i_day < day)
        return false;
    else
        cout << RED << "error" << RESET << endl;
    exit(0);
}

//Load Starting Data
void R1()
{
    //load in data
    accounts.push_back({ "612-883-9254761-4", "Bronze", "CHAN Tai Man", 15000.00 });
    accounts.push_back({ "612-883-9347102-6", "Silver", "CHENG Jacky", 50000.00 });
    accounts.push_back({ "612-883-9582314-2", "Regular", "LEE Peter", 3200.50 });
    accounts.push_back({ "612-883-9674501-2", "Gold", "WONG Kam", 10000.00 });

    deposits.push_back({ "612-883-9254761-4", 12, "2024-06-01", 10000.00, "2025-05-31" });
    deposits.push_back({ "612-883-9254761-4", 24, "2024-06-01", 10000.00, "2026-05-31" });
    deposits.push_back({ "612-883-9347102-6", 6, "2024-10-15", 15000.00, "2025-04-14" });
    deposits.push_back({ "612-883-9674501-2", 24, "2023-04-01", 40000.00, "2025-03-31" });
    deposits.push_back({ "612-883-9674501-2", 12, "2024-04-10", 20000.00, "2025-04-09" });
    deposits.push_back({ "612-883-9674501-2", 24, "2024-01-20", 80000.00, "2026-01-19" });

    Interest.push_back({ "Regular", 6, 1.93 });
    Interest.push_back({ "Regular", 12, 2.60 });
    Interest.push_back({ "Regular", 24, 3.10 });
    Interest.push_back({ "Bronze", 6, 1.94 });
    Interest.push_back({ "Bronze", 12, 2.61 });
    Interest.push_back({ "Bronze", 24, 3.11 });
    Interest.push_back({ "Silver", 6, 1.98 });
    Interest.push_back({ "Silver", 12, 2.65 });
    Interest.push_back({ "Silver", 24, 3.15 });
    Interest.push_back({ "Gold", 6, 2.03 });
    Interest.push_back({ "Gold", 12, 2.70 });
    Interest.push_back({ "Gold", 24, 3.20 });

    sort(accounts.begin(), accounts.end(), [](const AccountRecord& a, const AccountRecord& b) {
        return a.getAccountNumber() < b.getAccountNumber();
        });

    sort(deposits.begin(), deposits.end(), [](const DepositRecord& a, const DepositRecord& b) {
        return a.getAccountNumber() < b.getAccountNumber();
        });
    loaded = true;

    loadedIsTrue();

    //set date
    cout << CYAN << "*** Set System Date for Interest Calculation ***\n" << RESET;

    if (!checkDate(idate)) {
        idate = "2025-06-30";
        cout << YELLOW << "Warning: Too many failed attempts! \n" << RESET;
        cout << "Redirecting to menu...\n" << endl;
        return;
    }
}

//Show All Accounts
void R2()
{
    cout << CYAN << " ----------------------------------------------------------------------------------" << RESET << endl;
    cout << CYAN << "|                             Customer Account records                             |" << RESET << endl;
    cout << CYAN << " ----------------------------------------------------------------------------------" << RESET << endl;
    cout << CYAN << "|" << RESET << left << setw(19) << "Account Number" << CYAN << "|" << RESET
        << setw(14) << "Account Tier" << CYAN << "|" << RESET
        << setw(32) << "Customer Name" << CYAN << "|" << RESET
        << setw(14) << "Savings(HKD)" << CYAN << "|" << RESET << endl;
    sort(accounts.begin(), accounts.end(), [](const AccountRecord& a, const AccountRecord& b) {
        return a.getCustomerName() < b.getCustomerName();
        });
    sort(deposits.begin(), deposits.end(), [](const DepositRecord& a, const DepositRecord& b) {
        return a.getDeposit() > b.getDeposit();
        });
    cout << CYAN << " ----------------------------------------------------------------------------------" << RESET << endl;
    for (const auto& acc : accounts) {
        cout << CYAN << "|" << RESET << left
            << setw(19) << acc.getAccountNumber() << CYAN << "|" << RESET
            << setw(14) << acc.getAccountTier() << CYAN << "|" << RESET
            << setw(32) << acc.getCustomerName() << CYAN << "|" << RESET
            << fixed << setprecision(2)
            << setw(14) << acc.getSavings() << CYAN << "|" << RESET << endl;
    }
    cout << CYAN << " ----------------------------------------------------------------------------------" << RESET << endl;

    cout << CYAN << "\n -------------------------------------------------------------------------------------" << RESET << endl;
    cout << CYAN << "|                                Fixed Deposit records                                |" << RESET << endl;
    cout << CYAN << " -------------------------------------------------------------------------------------" << RESET << endl;
    cout << CYAN << "|" << RESET << left << setw(19) << "Account Number" << CYAN << "|" << RESET
        << setw(19) << "Deposit Tenure(m)" << CYAN << "|" << RESET
        << setw(14) << "Opening Date" << CYAN << "|" << RESET
        << setw(14) << "Deposit(HKD)" << CYAN << "|" << RESET
        << setw(15) << "Maturity Date" << CYAN << "|" << RESET << endl;
    cout << CYAN << " -------------------------------------------------------------------------------------" << RESET << endl;
    for (const auto& dep : deposits) {
        cout << CYAN << "|" << RESET << left
            << setw(19) << dep.getAccountNumber() << CYAN << "|" << RESET
            << setw(19) << dep.getDepositTenure() << CYAN << "|" << RESET
            << setw(14) << dep.getOpeningDate() << CYAN << "|" << RESET
            << fixed << setprecision(2)
            << setw(14) << dep.getDeposit() << CYAN << "|" << RESET
            << setw(15) << dep.getMaturityDate() << CYAN << "|" << RESET << endl;
    }
    cout << CYAN << " -------------------------------------------------------------------------------------" << RESET << endl;

    cout << "\n\n";
}

//Open or Close Account
void R3()
{
    string accNum;
    int accIndex = -1;
    cout << "Please enter Account Number (BBB-XXX-YYYYYYY-S) (Press Enter if you want to open account): ";
    getline(cin, accNum);

    findAccountIndex(accNum, accIndex);

    if (accIndex == -1)
    {
        if (accounts.size() >= 100)
        {
            cout << RED << "Error: System capacity reached (max 100 accounts). Cannot open new account.\n" << RESET;
            cout << "Returning to Main Menu...\n\n";
            return;
        }

        //acc tier
        AccountRecord newAcc;
        int retryCount = 0;
        bool inputValid = false;
        string accountTier;

        cout << CYAN << "=== Open New Account ===" << RESET << endl;
        while (retryCount < 3 && !inputValid)
        {
            cout << "Enter Account Tier (Gold/Silver/Bronze/Regular): ";
            getline(cin, accountTier);

            if (newAcc.setAccountTier(accountTier)) {
                inputValid = true;
            }
            else
            {
                retryCount++;
                if (retryCount < 3)
                    cout << RED << "Error: Invalid Account Tier. Remaining attempts: " << 3 - retryCount << "\n\n" << RESET;
                else
                    cout << RED << "Error: Too many invalid inputs. Account opening cancelled.\n" << RESET;
                cout << "Returning to Main Menu...\n\n";
            }
        }
        if (!inputValid) return;

        //customer name
        inputValid = false;
        retryCount = 0;
        string CustomerName;

        while (retryCount < 3 && !inputValid)
        {
            cout << "Enter Customer Name (Surname Given Name, max 30 characters): ";
            getline(cin, CustomerName);

            if (newAcc.setCustomerName(CustomerName) == 0) {
                inputValid = true;
            }
            else if (retryCount < 3 && newAcc.setCustomerName(CustomerName) == 1) {
                retryCount++;
                cout << RED << "Error: Name length must be 1-30 characters. Remaining attempts: " << 3 - retryCount << "\n\n" << RESET;
            }
            else if (retryCount < 3 && newAcc.setCustomerName(CustomerName) == 2) {
                retryCount++;
                cout << RED << "Error: Name must include surname and given name (separated by space). Remaining attempts: " << 3 - retryCount << "\n\n" << RESET;
            }
            else {
                cout << RED << "system error!!!!!!!!!!!!!" << RESET;
                exit(0);
            }
        }
        if (!inputValid) {
            cout << RED << "Error: Too many invalid inputs. Account opening cancelled.\n" << RESET;
            cout << "Returning to Main Menu...\n\n";
            return;
        }

        //balance
        inputValid = false;
        retryCount = 0;
        string balanceStr;
        while (retryCount < 3 && !inputValid)
        {
            cout << "Enter Initial Savings Balance (HKD, non-negative): ";
            getline(cin, balanceStr);

            if (newAcc.setSavings(balanceStr) == 0) {
                inputValid = true;
            }
            else if (retryCount < 3 && newAcc.setSavings(balanceStr) == 1)
            {
                retryCount++;
                cout << RED << "Error: Balance must be non-negative and accurate to 2 decimal places. Remaining attempts: " << 3 - retryCount << "\n\n" << RESET;
            }
            else if (retryCount < 3 && newAcc.setSavings(balanceStr) == 2)
            {
                retryCount++;
                cout << RED << "Error: Invalid number format. Remaining attempts: " << 3 - retryCount << "\n\n" << RESET;
            }
            else {
                cout << RED << "system error!!!!!!!!!!!!!" << RESET;
                exit(0);
            }
        }
        if (!inputValid) {
            cout << RED << "Error: Too many invalid inputs. Account opening cancelled.\n" << RESET;
            cout << "Returning to Main Menu...\n\n";
            return;
        }

        bool isUnique = false;
        string baseNum;

        while (!isUnique)
        {
            baseNum = "";
            for (int i = 0; i < 7; i++)
                baseNum += to_string(rand() % 10);

            isUnique = true;
            for (const auto& acc : accounts)
            {
                string existingBase = acc.getAccountNumber().substr(7, 7);
                if (existingBase == baseNum)
                {
                    isUnique = false;
                    break;
                }
            }
        }

        int sum = 0;
        for (char c : baseNum)
            sum += (c - '0');
        char checkDigit = (sum % 10) + '0';

        newAcc.setAccountNumber("612-883-" + baseNum + "-" + checkDigit);

        accounts.push_back(newAcc);
        cout << GREEN << "*** New Account Opened Successfully ***\n" << RESET << endl;
        cout << "Account Number: " << newAcc.getAccountNumber() << endl;
        cout << "Customer Name: " << newAcc.getCustomerName() << endl;
        cout << "Account Tier: " << newAcc.getAccountTier() << endl;
        cout << "Initial Savings: HKD " << fixed << setprecision(2) << newAcc.getSavings() << endl;
        cout << "Returning to Main Menu...\n\n";
    }

    else
    {
        cout << CYAN << "=== Close Account Confirmation ===" << RESET << endl;

        cout << left
            << setw(19) << "Account Number: " << accounts[accIndex].getAccountNumber() << endl
            << setw(19) << "Account Tier: " << accounts[accIndex].getAccountTier() << endl
            << setw(19) << "Customer Name: " << accounts[accIndex].getCustomerName() << endl
            << setw(19) << "Current Savings: HKD " << fixed << setprecision(2) << accounts[accIndex].getSavings() << endl;

        string confirm;
        while (true)
        {
            cout << "Are you sure to close this account? (Y/N): \n";
            getline(cin, confirm);
            if (confirm == "Y" || confirm == "y")
            {

                string targetAccNum = accounts[accIndex].getAccountNumber();
                accounts.erase(accounts.begin() + accIndex);

                for (int i = deposits.size() - 1; i >= 0; i--)
                {
                    if (deposits[i].getAccountNumber() == targetAccNum)
                        deposits.erase(deposits.begin() + i);
                }
                cout << GREEN << "*** Account Closed Successfully ***\n" << RESET << endl;
                cout << "Account Number " << targetAccNum << " has been removed from the system.\n";
                break;
            }
            else if (confirm == "N" || confirm == "n")
            {
                cout << "Account closure cancelled.\n";
                break;
            }
            else
            {
                cout << RED << "Error: Invalid input. Please enter Y or N.\n" << RESET;
            }
        }
        cout << "Returning to Main Menu...\n\n";
    }
}

//Edit Customer Name
void R4_1(int i)
{
    string confirm, new_surname, new_givenname, newName, oldName = accounts[i].getCustomerName();
    bool inputValid = false;
    int retryCount = 0;

    cout << "\n" << CYAN << "-----------------------------------------" << RESET << endl;
    cout << CYAN << "|           Edit Customer Name            |" << RESET << endl;
    cout << CYAN << "-----------------------------------------" << RESET << endl;
    cout << "Current Customer Name: " << oldName << endl;

    while (retryCount < 3 && !inputValid) {
        cout << "Enter new Customer Name (Surname Given Name, max 30 characters): ";
        getline(cin, newName);

        if (accounts[i].setCustomerName(newName) == 0) {
            inputValid = true;
        }
        else if (retryCount < 3 && accounts[i].setCustomerName(newName) == 1) {
            retryCount++;
            cout << RED << "Error: Name length must be 1-30 characters. Remaining attempts: " << 3 - retryCount << "\n\n" << RESET;
        }
        else if (retryCount < 3 && accounts[i].setCustomerName(newName) == 2) {
            retryCount++;
            cout << RED << "Error: Name must include surname and given name (separated by space). Remaining attempts: " << 3 - retryCount << "\n\n" << RESET;
        }
        else {
            cout << RED << "system error!!!!!!!!!!!!!" << RESET;
            exit(0);
        }
    }
    if (!inputValid) {
        cout << RED << "Error: Too many invalid inputs. Account opening cancelled.\n" << RESET;
        cout << "Returning to Account Operations Menu...\n\n";
        return;
    }


    cout << endl;
    cout << "Proposed change:" << endl;
    cout << "From: " << oldName << endl;
    cout << "To:   " << accounts[i].getCustomerName() << endl;
    cout << endl;

    cout << "Confirm change? (Y/N): ";
    getline(cin, confirm);
    cout << endl;

    while (confirm.length() != 1 || (confirm != "Y" && confirm != "y" && confirm != "N" && confirm != "n")) {
        cout << RED << "Invalid input. Please enter Y or N: " << RESET;
        getline(cin, confirm);
        cout << endl;
    }

    if (confirm == "Y" || confirm == "y") {
        accounts[i].setCustomerName(newName);
        cout << GREEN << "Name changed successfully!\n" << RESET;
    }
    else {
        cout << "Name change cancelled.\n" << endl;
    }
}

//Update Interest & Maturity Status
void R4_2(int index)
{
    double total_balance = 0, rate = 0.0, oldSaving = accounts[index].getSavings();
    int count1 = 0, count2 = 0;

    cout << "\n" << CYAN << " ----------------------------------------------------------------------------------------------" << RESET << endl;
    cout << CYAN << "|                                   Customer Account Records                                   |" << RESET << endl;
    cout << CYAN << " ----------------------------------------------------------------------------------------------" << RESET << endl;
    cout << left
        << CYAN << "|" << RESET << setw(19) << "Account Number "
        << CYAN << "|" << RESET << setw(19) << "Deposit Tenure(m) "
        << CYAN << "|" << RESET << setw(14) << "Opening Date "
        << CYAN << "|" << RESET << setw(14) << "Deposit(HKD) "
        << CYAN << "|" << RESET << setw(15) << "Maturity Date "
        << CYAN << "|" << RESET << setw(8) << "Status"
        << CYAN << "|" << RESET << endl;
    for (int i = 0; i < deposits.size(); i++) {
        if (deposits[i].getAccountNumber() == accounts[index].getAccountNumber()) {
            count1 += 1;
        }
    }
    if (count1 == 0) {
        cout << CYAN << " ----------------------------------------------------------------------------------------------" << RESET << endl;
        cout << CYAN << "|                          No fixed deposits found for this account.                          |" << RESET << endl;
        cout << CYAN << " ----------------------------------------------------------------------------------------------\n" << RESET << endl;
        cout << "" << endl;
        return;
    }
    else {
        cout << CYAN << " ----------------------------------------------------------------------------------------------" << RESET << endl;
        for (int i = 0; i < deposits.size(); i++) {
            if (deposits[i].getAccountNumber() == accounts[index].getAccountNumber()) {
                string status = isDepositExpired(i) ? "Expired" : "Active";

                cout << CYAN << "|" << RESET << left << setw(19) << deposits[i].getAccountNumber()
                    << CYAN << "|" << RESET << setw(19) << deposits[i].getDepositTenure()
                    << CYAN << "|" << RESET << setw(14) << deposits[i].getOpeningDate()
                    << fixed << setprecision(2)
                    << CYAN << "|" << RESET << setw(14) << deposits[i].getDeposit()
                    << CYAN << "|" << RESET << setw(15) << deposits[i].getMaturityDate()
                    << CYAN << "|" << RESET << setw(8) << status
                    << CYAN << "|" << RESET << endl;
            }
        }
        cout << CYAN << " ----------------------------------------------------------------------------------------------\n" << RESET << endl;
    }



    for (int i = deposits.size() - 1; i >= 0; i--) {
        if (deposits[i].getAccountNumber() == accounts[index].getAccountNumber() && isDepositExpired(i)) {
            //get the interest struct index
            for (int j = 0; j < Interest.size(); j++) {
                if (Interest[j].AccountTier == accounts[index].getAccountTier() && Interest[j].DepositTenure == deposits[i].getDepositTenure()) {
                    rate = Interest[j].Rate;
                    break;
                }
            }
            total_balance += deposits[i].getDeposit() * (1.0 + rate / 100.0);
            count2 += 1;
            accounts[index].credit(deposits[i].getDeposit() * (1.0 + rate / 100.0));
            deposits.erase(deposits.begin() + i);
        }
    }
    cout << "Total amount to transfer to savings account: HKD "
        << fixed << setprecision(2) << total_balance << endl;

    cout << GREEN << "\n*** Transaction Completed Successfully ***" << RESET << endl;
    cout << "Customer: " << accounts[index].getCustomerName() << endl;
    cout << "Old Savings Balance: HKD " << fixed << setprecision(2) << oldSaving << endl;
    cout << "Matured Deposits + Interest: HKD " << total_balance << endl;
    cout << "New Savings Balance: HKD " << accounts[index].getSavings() << endl;
    cout << "\nMatured fixed deposits have been removed from the system.\n\n" << endl;
}

//Deposit
void R4_3(int acc_index)
{
    char saving_type;
    double deposit_amount;
    int fixed_month;
    int n = 1;
    char confirm;
    int dest_year;
    int dest_month;
    int dest_day;
    cout << "Please indicate the deposit type: (Saving Balance: S, Fixed Deposit: F): ";
    cin >> saving_type;
    if (saving_type == 'S' || saving_type == 's')
    {
        cout << "Yes/No: ";
        cin >> confirm;
        if (confirm == 'Y' || confirm == 'y')
        {
            cout << "Entering saving system..." << endl;
            cout << "Please indicate the amount you are depositing into: ";
            cin >> deposit_amount;
            if (deposit_amount > 0)
            {
                accounts[acc_index].credit(deposit_amount);
                cout << GREEN << deposit_amount << " has been deposited into the account" << RESET;
            }
            else
            {
                cout << RED << "The value is invalid, please try again." << RESET;
            }
        }
        else if (confirm == 'N' || confirm == 'n')
        {
            cout << "Returning to main menu..." << endl;
        }
        else
        {
            cout << RED << "Invalid input. " << RESET;
        }
    }
    else if (saving_type == 'F' || saving_type == 'f')
    {
        cout << "Yes/No: ";
        cin >> confirm;
        if (confirm == 'Y' || confirm == 'y')
        {
            cout << "Entering fixed deposit system..." << endl;
            cout << "Please indicate your tenure of the deposit (in months): (6/12/24): ";
            cin >> fixed_month;
            if (fixed_month == 6 || fixed_month == 12 || fixed_month == 24)
            {
                cout << "Please indicate the amount you are depositing into: ";
                cin >> deposit_amount;
                dest_day = day - 1;
                dest_year = year + fixed_month / 12;
                dest_month = month + fixed_month % 12;
                if (dest_day == 0)
                {
                    dest_month -= 1;
                    if (dest_month == 2)
                    {
                        dest_day = 28;
                    }
                    else if (dest_month == 3 || dest_month == 5 || dest_month == 9 || dest_month == 11)
                    {
                        dest_day = 30;
                    }
                    else
                    {
                        dest_day = 31;
                    }
                }
                if (dest_month > 12)
                {
                    dest_year += 1;
                    dest_month -= 12;
                }
                if (deposit_amount > 0)
                {
                    stringstream start_date;
                    stringstream end_date;
                    start_date << year << "-" << setw(2) << setfill('0') << month << "-" << setw(2) << setfill('0') << day;
                    end_date << dest_year << "-" << setw(2) << setfill('0') << dest_month << "-" << setw(2) << setfill('0') << dest_day;
                    deposits.push_back({ accounts[acc_index].getAccountNumber(), fixed_month, start_date.str(), deposit_amount, end_date.str() });
                    cout << GREEN << deposit_amount << " has been deposited as a fixed deposit. " << RESET;
                }
                else
                {
                    cout << RED << "The value is invalid, please try again." << RESET << endl;
                }
            }
            else
            {
                cout << RED << "The tenture you have input isn't supported. " << RESET << endl;
            }
        }
        else if (confirm == 'N' || confirm == 'n')
        {
            cout << "Returning to main menu..." << endl;
        }
        else
        {
            cout << RED << "Invalid input. " << RESET << endl;
        }

    }
    else
    {
        cout << RED << "Invalid input. Please try again. " << RESET << endl;
    }
    return;
}

//Withdraw & Transfer
void R4_4(int acc_index)
{
    int choice;
    string destination_account;
    int amount;
    int tran_amount;
    cout << "Withdraw or Transfer? (Withdraw: 0, Transfer: 1): ";
    cin >> choice;
    if (choice == 0) {
        cout << "Entering withdrawing system..." << endl;
        cout << "Please input the amount you want to withdraw: ";
        cin >> amount;
        if (!accounts[acc_index].debit(amount))
        {
            cout << RED << "Insufficient balance. Transaction cancelled." << RESET << endl;
        }
        else
        {
            cout << GREEN << "Withdrawal successful. New balance: " << accounts[acc_index].getSavings() << RESET << endl;

            Transaction t;
            t.Type = "Withdraw";
            t.Amount = amount;
            t.Source = accounts[acc_index].getAccountNumber();
            t.Target = "N.A.";
            t.Date = idate;
            transactions.push_back(t);

        }
    }
    else if (choice == 1) {
        cout << "Entering transfering system..." << endl;
        cout << "Please input the target account number (BBB-XXX-YYYYYYY-S): ";
        cin >> destination_account;
        int dest_index;
        findAccountIndex(destination_account, dest_index);
        if (dest_index >= 0)
        {
            cout << "Please input the amount you want to transfer: ";
            cin >> tran_amount;
            if (accounts[acc_index].getSavings() < tran_amount)
            {
                cout << RED << "Insufficient balance. Transaction cancelled." << RESET << endl;
            }
            else
            {
                accounts[acc_index].debit(tran_amount);
                accounts[dest_index].credit(tran_amount);
                cout << GREEN << "Transsferring successful. New balance: " << accounts[acc_index].getSavings() << RESET << endl;

                Transaction t;
                t.Type = "Transfer";
                t.Amount = tran_amount;
                t.Source = accounts[acc_index].getAccountNumber();
                t.Target = destination_account;
                t.Date = idate;
                transactions.push_back(t);

            }
        }
    }
    else
    {
        cout << RED << "Invalid input. Returning to main menu..." << RESET;
    }
    return;
}

//Return to Main Menu
void R4_5(int accindex)
{
    cout << "\n" << CYAN << string(80, '=') << RESET << endl;
    cout << CYAN << "Latest Account Information Before Returning to Main Menu" << RESET << endl;
    cout << CYAN << string(80, '-') << RESET << endl;

    // Display account record
    cout << "Customer Account Record:" << endl;
    cout << left << setw(20) << "Account Number"
        << setw(15) << "Account Tier"
        << setw(30) << "Customer Name"
        << right << setw(15) << "Savings (HKD)" << endl;

    cout << left << setw(20) << accounts[accindex].getAccountNumber()
        << setw(15) << accounts[accindex].getAccountTier()
        << setw(30) << accounts[accindex].getCustomerName()
        << right << setw(15) << fixed << setprecision(2) << accounts[accindex].getSavings() << endl;

    cout << CYAN << string(80, '-') << RESET << endl;

    // Display all fixed deposit records
    cout << "Fixed Deposit Records:" << endl;

    // Check fixed deposits
    vector<int> customerDeposits;
    for (int i = 0; i < deposits.size(); i++) {
        if (deposits[i].getAccountNumber() == accounts[accindex].getAccountNumber()) {
            customerDeposits.push_back(i);
        }
    }

    if (customerDeposits.empty()) {
        cout << "No fixed deposits found." << endl;
    }
    else {
        // Display header
        cout << left << setw(14) << "Type"
            << setw(16) << "Opening Date"
            << setw(16) << "Deposit (HKD)"
            << setw(15) << "Maturity Date"
            << "Status" << endl;

        // Display all fixed deposits for this customer
        for (int idx : customerDeposits) {
            string typeStr = "Fixed(" + to_string(deposits[idx].getDepositTenure()) + "m)";
            string status = (deposits[idx].getMaturityDate() <= idate) ? "Matured" : "Active";

            cout << left << setw(14) << typeStr
                << setw(16) << deposits[idx].getOpeningDate()
                << setw(16) << fixed << setprecision(2) << deposits[idx].getDeposit()
                << setw(15) << deposits[idx].getMaturityDate()
                << status << endl;
        }
    }

    cout << CYAN << string(80, '-') << RESET << endl;
    cout << "Returning to Main Menu..." << endl;
    cout << CYAN << string(80, '=') << RESET << endl << endl;

}


//Account Operations
void R4()
{
    string Acc_num;
    int acc_index = -1;
    char option;

    cout << "please type you Account Number(BBB-XXX-YYYYYYY-S): ";
    getline(cin, Acc_num);
    cout << endl;

    findAccountIndex(Acc_num, acc_index);

    if (acc_index != -1) {
        do {
            cout << "Action for Account Number: " << accounts[acc_index].getAccountNumber() << endl;
            cout << CYAN << "*****Account Operations Menu*****\n" << RESET;
            cout << COLOR1 << "[1] Edit Customer Name\n" << RESET;
            cout << COLOR3 << "[2] Update Interest & Maturity Status\n" << RESET;
            cout << COLOR4 << "[3] Deposit\n" << RESET;
            cout << COLOR5 << "[4] Withdraw & Transfer\n" << RESET;
            cout << COLOR6 << "[5] Return to Main Menu\n" << RESET;
            cout << CYAN << "**********************************\n" << RESET;
            cout << "Option (1 - 5): ";
            cin >> option;
            cout << "\n\n";
            cin.ignore(100, '\n');

            switch (option) {
            case '1': R4_1(acc_index); break;
            case '2': R4_2(acc_index); break;
            case '3': R4_3(acc_index); break;
            case '4': R4_4(acc_index); break;
            case '5': R4_5(acc_index); break;
            default:
                cout << RED << "No such option " << option << RESET << endl;
                break;
            }
        } while (option != '5');
    }
    else {
        cout << RED << "Account Number does not exist in the system\n" << RESET;
        cout << "Returning to Main Menu...\n" << endl;
    }
}


//Generate Daily Statement 

void R5() {
    string queryAccNum;
    cout << "Enter Account Number(BBB-XXX-YYYYYYY-S): ";
    cin >> queryAccNum;
    cin.ignore();
    cout << endl;
    // acc

    auto it = find_if(accounts.begin(), accounts.end(),
        [&](const AccountRecord& account) {
            return account.getAccountNumber() == queryAccNum;
        });

    if (it == accounts.end()) {
        cout << RED << "Error: Account not found.\n" << RESET;
        return;
    }

    // acc record

    AccountRecord& acc = *it;

    // Display header
    cout << CYAN << "Customer: " << acc.getCustomerName() << RESET << endl;
    cout << CYAN << "Account: " << acc.getAccountNumber() << RESET << endl;
    cout << CYAN << "Statement Date: " << idate << RESET << endl;
    cout << CYAN << string(64, '-') << RESET;

    // Transaction Summary
    cout << "\nTransaction Summary:\n";
    cout << left << setw(12) << "Type"
        << left << setw(16) << "Amount"
        << left << setw(20) << "Source"
        << left << setw(20) << "Target" << endl;

    bool hasTransactions = false;
    for (const auto& txn : transactions) {
        if (txn.Source == acc.getAccountNumber() || txn.Target == acc.getAccountNumber()) {
            cout << left << setw(12) << txn.Type
                << left << setw(16) << fixed << txn.Amount
                << left << setw(20) << txn.Source
                << left << txn.Target << endl;
            hasTransactions = true;
        }
    }
    if (!hasTransactions) {
        cout << "No transactions found.\n";
    }

    cout << CYAN << string(64, '-') << RESET;

    // Deposit Summary
    cout << "\nDeposit Summary:\n";
    cout << left << setw(12) << "Type"
        << left << setw(16) << "Opening Date"
        << left << setw(20) << "Deposit(HKD)"
        << left << "Maturity Date" << endl;

    // Display savings deposit
    cout << left << setw(12) << "Savings"
        << left << setw(16) << "N.A."
        << left << setw(20) << fixed << setprecision(2) << acc.getSavings()
        << left << "N.A." << endl;

    // Display fixed deposits for this account
    for (const auto& fd : deposits) {
        if (fd.getAccountNumber() == acc.getAccountNumber()) {
            if (fd.getMaturityDate() > idate) {
                string typeStr = "Fixed(" + to_string(fd.getDepositTenure()) + "m)";
                cout << left << setw(12) << typeStr
                    << left << setw(16) << fd.getOpeningDate()
                    << left << setw(20) << fixed << setprecision(2) << fd.getDeposit()
                    << left << fd.getMaturityDate() << endl;
            }
        }
    }

    cout << CYAN << string(64, '-') << RESET;

    // Account Summary
    cout << "\nAccount Summary:\n";

    // Calculate total balance
    double totalBalance = acc.getSavings();
    for (const auto& fd : deposits) {
        if (fd.getAccountNumber() == acc.getAccountNumber()) {
            totalBalance += fd.getDeposit();
        }
    }

    // Get bonus interest ratio
    double bonusRatio = getBonusInterestRatio(acc.getAccountTier());

    cout << "Total Balance on " << idate << "                     : HKD "
        << fixed << setprecision(2) << totalBalance << endl;
    cout << "Account Tier of 2025                            : " << acc.getAccountTier() << endl;
    cout << "Bonus Interest Ratio                            : "
        << showpos << fixed << setprecision(2) << bonusRatio << "%" << noshowpos << "\n\n" << endl;

}

//Credits and Exit
void R6()
{
    string confirm;
    cout << "Are you sure you want to exit? (Y/N): ";
    getline(cin, confirm);
    cout << endl;

    while (confirm.length() != 1 || (confirm != "Y" && confirm != "y" && confirm != "N" && confirm != "n")) {
        cout << RED << "Invalid input. Please enter Y or N: " << RESET;
        getline(cin, confirm);
        cout << endl;
    }

    if (confirm == "Y" || confirm == "y") {
        cout << " " << CYAN << string(56, '-') << " " << RESET << endl;
        cout << CYAN << "|                     Group Members                      |" << RESET << endl;
        cout << " " << CYAN << string(56, '-') << " " << RESET << endl;
        cout << left;
        cout << CYAN << "|" << RESET << setw(24) << "customer name" << CYAN << "|" << RESET << setw(15) << "Account Number" << CYAN << "|" << RESET << setw(15) << "tutorial group" << CYAN << "|" << RESET << endl;
        cout << " " << CYAN << string(56, '-') << " " << RESET << endl;
        cout << CYAN << "|" << RESET << setw(24) << "CHAN Ho Cheung" << CYAN << "|" << RESET << setw(15) << "24095250A" << CYAN << "|" << RESET << setw(15) << "A01A" << CYAN << "|" << RESET << endl;
        cout << CYAN << "|" << RESET << setw(24) << "CHAN Tsz Yu" << CYAN << "|" << RESET << setw(15) << "24047970A" << CYAN << "|" << RESET << setw(15) << "A01C" << CYAN << "|" << RESET << endl;
        cout << CYAN << "|" << RESET << setw(24) << "CHEUNG Yee Tung Jaymee" << CYAN << "|" << RESET << setw(15) << "24086528A" << CYAN << "|" << RESET << setw(15) << "A01D" << CYAN << "|" << RESET << endl;
        cout << CYAN << "|" << RESET << setw(24) << "LEE Ho Yuen" << CYAN << "|" << RESET << setw(15) << "24048966A" << CYAN << "|" << RESET << setw(15) << "A01C" << CYAN << "|" << RESET << endl;
        cout << CYAN << "|" << RESET << setw(24) << "LI Yat Hei " << CYAN << "|" << RESET << setw(15) << "24081489A" << CYAN << "|" << RESET << setw(15) << "A01D" << CYAN << "|" << RESET << endl;
        cout << " " << CYAN << string(56, '-') << " " << RESET << endl;

        cout << "\nThank you for using Bank Deposit System!\n";
        exit(0);
    }
    else {
        cout << "Returning to Main Menu...\n\n";
    }
}

int main()
{
    SetConsoleOutputCP(65001);
    setBlackBackground();  // Set black background at start

    char option;

    do {
        // Rainbow main menu
        cout << WHITE << BOLD << "Welcome to the Bank Deposit System\n" << RESET;
        cout << CYAN << "*** BDS Main Menu ***\n" << RESET;
        cout << COLOR1 << "[1] Load Starting Data\n" << RESET;
        cout << COLOR2 << "[2] Show All Accounts\n" << RESET;
        cout << COLOR3 << "[3] Open or Close Account\n" << RESET;
        cout << COLOR4 << "[4] Account Operations\n" << RESET;
        cout << COLOR5 << "[5] Generate Daily Statement\n" << RESET;
        cout << COLOR6 << "[6] Credits and Exit\n" << RESET;
        cout << CYAN << "*********************\n" << RESET;
        cout << "Option (1 - 6): ";
        cin >> option;
        cout << "\n\n";
        cin.ignore(10, '\n');

        Global_option = option;

        switch (option) {
        case '1': if (loaded) cout << YELLOW << "Data has already been loaded.\n\n" << RESET << endl; else R1(); break;
        case '2': if (loadedIsTrue())R2(); break;
        case '3': if (loadedIsTrue())R3(); break;
        case '4': if (loadedIsTrue())R4(); break;
        case '5': if (loadedIsTrue())R5(); break;
        case '6': R6(); break;
        default:
            cout << RED << "No such option " << option << RESET << endl;
            break;
        }
    } while (true);

    return 0;
}