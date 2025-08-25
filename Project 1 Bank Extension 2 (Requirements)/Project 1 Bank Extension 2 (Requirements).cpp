#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
using namespace std;
const string DATA_FILE = "clint.txt";
const string DATA_users = "usersg.txt";

struct AccountRecord {
    string accountNumber;
    string pinCode;
    string fullName;
    string phoneNumber;
    double balance;
    bool MarkForDelete = false;
};

struct Accuontredusers
{
    string username;
    string password;
    short permission;
    bool MarkForDelete = false;
};

// ======================
//  HELPER FUNCTIONS (FIRST)
// ======================

string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    size_t end = s.find_last_not_of(" \t\r\n");
    return (start == string::npos) ? "" : s.substr(start, end - start + 1);
}

vector<string> splitString(string text, string delimiter) {
    vector<string> parts;
    size_t pos = 0;
    while ((pos = text.find(delimiter)) != string::npos) {
        string word = text.substr(0, pos);
        if (!word.empty())
            parts.push_back(word);
        text.erase(0, pos + delimiter.length());
    }
    if (!text.empty())
        parts.push_back(text);
    return parts;
}

// ======================
//  FILE READING FUNCTIONS
// ======================

vector<Accuontredusers> readFil(const string& filename) {
    fstream file;
    vector<Accuontredusers> records;
    file.open(filename, ios::in);
    if (file.is_open()) {
        string line;
        while (getline(file, line)) {
            if (!trim(line).empty()) {
                vector<string> parts = splitString(line, "//");
                if (parts.size() == 3) {
                    Accuontredusers user;
                    user.username = trim(parts[0]);
                    user.password = trim(parts[1]);
                    user.permission = static_cast<short>(stoi(trim(parts[2])));
                    records.push_back(user);
                }
            }
        }
        file.close();
    }
    return records;
}

// ======================
//  SEARCH FUNCTIONS
// ======================

bool findAccountuser(const string& accNumber, const string& password, Accuontredusers& client, const vector<Accuontredusers>& records) {
    for (const auto& rec : records) {
        if (trim(rec.username) == trim(accNumber) && trim(rec.password) == trim(password)) {
            client = rec;
            return true;
        }
    }
    return false;
}

// ======================
//  PERMISSION CHECKING
// ======================

bool hasPermission(short userPermission, short requiredPermission) {
    return (userPermission & requiredPermission) == requiredPermission || userPermission == -1;
}

// ======================
//  LOGIN FUNCTION
// ======================

bool loginUser(Accuontredusers& currentUser) {
    vector<Accuontredusers> users = readFil(DATA_users);
    string username, password;

    do {
        system("cls");
        cout << "=====================================\n";
        cout << "           USER LOGIN\n";
        cout << "=====================================\n";
        cout << "Username: ";
        cin >> username;
        cout << "Password: ";
        cin >> password;

        if (findAccountuser(username, password, currentUser, users)) {
            cout << "Login successful!\n";
            system("pause");
            return true;
        }
        else {
            cout << "Invalid username or password!\n";
            cout << "Press Enter to try again...\n";
            cin.ignore();
            cin.get();
        }
    } while (true);
}

// ======================
//  USER INPUT FUNCTIONS
// ======================

Accuontredusers inbutDatausre()
{
    Accuontredusers u;
    cout << "Please enter new username: ";
    cin >> u.username;
    cout << "Please enter new password: ";
    cin >> u.password;
    return u;
}

short inputpermsis()
{
    short sh = 0;
    char y;

    cout << "Show client list? y/n: ";
    cin >> y;
    if (y == 'y' || y == 'Y')
    {
        sh += 1;
    }

    cout << "Add New Client? y/n: ";
    cin >> y;
    if (y == 'y' || y == 'Y')
    {
        sh += 2;
    }
    cout << "Delete Client? y/n: ";
    cin >> y;
    if (y == 'y' || y == 'Y')
    {
        sh += 4;
    }
    cout << "Update Client? y/n: ";
    cin >> y;
    if (y == 'y' || y == 'Y')
    {
        sh += 8;
    }
    cout << "Search Client? y/n: ";
    cin >> y;
    if (y == 'y' || y == 'Y')
    {
        sh += 16;
    }
    cout << "Transactions? y/n: ";
    cin >> y;
    if (y == 'y' || y == 'Y')
    {
        sh += 32;
    }

    // Add new permission
    cout << "Manage Users? y/n: ";
    cin >> y;
    if (y == 'y' || y == 'Y')
    {
        sh += 64;
    }

    return sh;
}

Accuontredusers printfullacssesusers()
{
    Accuontredusers m = inbutDatausre();

    char t;
    cout << "Do you want to give full access? y/n: ";
    cin >> t;
    if (t == 'y' || t == 'Y')
    {
        m.permission = -1;
    }
    else
    {
        m.permission = inputpermsis();
    }
    return m;
}

// ======================
//  FORMATTING FUNCTIONS
// ======================

string formatUser(const Accuontredusers& user) {
    string sep = "//";
    return user.username + sep +
        user.password + sep +
        to_string(user.permission);
}

// ======================
//  FILE OPERATIONS
// ======================

void appendToFi(const string& filename, const Accuontredusers& record) {
    fstream file(filename, ios::app);
    if (file.is_open()) {
        file << formatUser(record) << "\n";
        file.close();
    }
}

// ======================
//  USER MANAGEMENT MENU
// ======================

short trmainMen()
{
    system("cls");
    cout << "=====================================\n";
    cout << "\nUser Management Menu\n";
    cout << "=====================================\n";
    cout << "\t[1] List Users\n";
    cout << "\t[2] Add New User\n";
    cout << "\t[3] Delete User\n";
    cout << "\t[4] Update User\n";
    cout << "\t[5] Find User\n";
    cout << "\t[6] Back to Main Menu\n";
    cout << "=====================================\n";
    int choice;
    cout << "\nEnter your choice: ";
    cin >> choice;
    system("cls");
    return choice;
}

void printAllClientsBalance(const vector<Accuontredusers>& clients) {
    cout << "\n========================================================\n";
    cout << left << setw(20) << "Username"
        << setw(20) << "Password"
        << setw(15) << "Permissions" << "\n";
    cout << "========================================================\n";
    for (const auto& client : clients) {
        cout << left << setw(20) << client.username
            << setw(20) << client.password
            << setw(15) << client.permission << "\n";
    }
    cout << "========================================================\n";
    cout << "Total users: " << clients.size() << "\n";
}

void printUserData(const Accuontredusers& user)
{
    cout << "Username: " << user.username << "\n"
        << "Password: " << user.password << "\n"
        << "Permissions: " << user.permission << "\n"
        << "-----------------------------\n";
}

bool flagAccountForDeleteuser(const string& accNumber, vector<Accuontredusers>& clients) {
    for (auto& rec : clients) {
        if (trim(rec.username) == trim(accNumber)) {
            rec.MarkForDelete = true;
            return true;
        }
    }
    return false;
}

void writeFileusers(const string& filename, const vector<Accuontredusers>& records) {
    fstream file(filename, ios::out);
    if (file.is_open()) {
        for (const auto& rec : records) {
            if (!rec.MarkForDelete)
                file << formatUser(rec) << "\n";
        }
        file.close();
    }
}

string readusername()
{
    string AccountNumber;
    cout << "\nPlease enter username: ";
    cin >> AccountNumber;
    return AccountNumber;
}

string readuserPasward()
{
    string AccountNumber;
    cout << "\nPlease enter password: ";
    cin >> AccountNumber;
    return AccountNumber;
}

bool deleteuser(const string& accNumber, const string& password, vector<Accuontredusers>& clients) {
    Accuontredusers cl;
    if (findAccountuser(accNumber, password, cl, clients)) {
        printUserData(cl);
        char input;
        cout << "Are you sure you want to delete this user? [y/n]: ";
        cin >> input;
        if (input == 'y' || input == 'Y') {
            flagAccountForDeleteuser(accNumber, clients);
            writeFileusers(DATA_users, clients);
            cout << "User deleted successfully.\n";
            return true;
        }
    }
    else {
        cout << "Account not found.\n";
    }
    return false;
}

Accuontredusers updateAccountDatauser(string nam)
{
    Accuontredusers u;
    char t;
    u.username = nam;
    cout << "Please enter new password: ";
    cin >> u.password;
    cout << "Do you want to give full access? y/n: ";
    cin >> t;
    if (t == 'y' || t == 'Y')
    {
        u.permission = -1;
    }
    else
    {
        u.permission = inputpermsis();
    }
    return u;
}

bool updateuser(const string& accNumber, const string& password, vector<Accuontredusers>& clients)
{
    Accuontredusers cl;
    if (findAccountuser(accNumber, password, cl, clients)) {
        printUserData(cl);
        char input;
        cout << "Do you want to update this user? [y/n]: ";
        cin >> input;
        if (input == 'y' || input == 'Y') {
            for (auto& ui : clients) {
                if (ui.username == accNumber) {
                    ui = updateAccountDatauser(accNumber);
                    break;
                }
            }
            writeFileusers(DATA_users, clients);
            cout << "User updated successfully.\n";
            return true;
        }
    }
    else {
        cout << "User not found.\n";
    }
    return false;
}

void findUser() {
    Accuontredusers Client;
    string AccountNumber = readusername();
    string Accountpasowrd = readuserPasward();
    vector<Accuontredusers> clients = readFil(DATA_users);
    if (findAccountuser(AccountNumber, Accountpasowrd, Client, clients))
        printUserData(Client);
    else
        cout << "\nUser not found.\n";
    system("pause");
}

// ======================
//  NEW FEATURES
// ======================

void changePassword(Accuontredusers& currentUser) {
    string oldPassword, newPassword, confirmPassword;

    cout << "=====================================\n";
    cout << "           Change Password\n";
    cout << "=====================================\n";

    cout << "Enter current password: ";
    cin >> oldPassword;

    if (oldPassword != currentUser.password) {
        cout << "Current password is incorrect!\n";
        system("pause");
        return;
    }

    cout << "Enter new password: ";
    cin >> newPassword;

    cout << "Confirm new password: ";
    cin >> confirmPassword;

    if (newPassword != confirmPassword) {
        cout << "Passwords don't match!\n";
        system("pause");
        return;
    }

    // Update password
    currentUser.password = newPassword;

    // Save change to file
    vector<Accuontredusers> users = readFil(DATA_users);
    for (auto& user : users) {
        if (user.username == currentUser.username) {
            user.password = newPassword;
            break;
        }
    }
    writeFileusers(DATA_users, users);

    cout << "Password changed successfully!\n";
    system("pause");
}

void showUserInfo(const Accuontredusers& currentUser) {
    cout << "=====================================\n";
    cout << "           User Information\n";
    cout << "=====================================\n";
    cout << "Username: " << currentUser.username << "\n";
    cout << "Permissions: " << currentUser.permission << "\n";

    // Show detailed permissions
    cout << "\nDetailed Permissions:\n";
    cout << "- Show Clients: " << (hasPermission(currentUser.permission, 1) ? "Yes" : "No") << "\n";
    cout << "- Add Clients: " << (hasPermission(currentUser.permission, 2) ? "Yes" : "No") << "\n";
    cout << "- Delete Clients: " << (hasPermission(currentUser.permission, 4) ? "Yes" : "No") << "\n";
    cout << "- Update Clients: " << (hasPermission(currentUser.permission, 8) ? "Yes" : "No") << "\n";
    cout << "- Search Clients: " << (hasPermission(currentUser.permission, 16) ? "Yes" : "No") << "\n";
    cout << "- Transactions: " << (hasPermission(currentUser.permission, 32) ? "Yes" : "No") << "\n";
    cout << "- Manage Users: " << (hasPermission(currentUser.permission, 64) ? "Yes" : "No") << "\n";

    cout << "=====================================\n";
    system("pause");
}

void createDefaultAdmin() {
    // Check if users file exists
    ifstream checkFile(DATA_users);
    if (!checkFile.good()) {
        // Create default user
        Accuontredusers admin;
        admin.username = "admin";
        admin.password = "admin123";
        admin.permission = -1;  // Full permissions

        appendToFi(DATA_users, admin);
        cout << "Default admin user created!\n";
        cout << "Username: admin\n";
        cout << "Password: admin123\n";
        system("pause");
    }
    checkFile.close();
}

// ======================
//  USER MANAGEMENT MAIN FUNCTION
// ======================

void print(Accuontredusers& currentUser)
{
    vector<Accuontredusers> jk = readFil(DATA_users);
    short choice;
    do
    {
        choice = trmainMen();
        switch (choice)
        {
        case 1:
            if (hasPermission(currentUser.permission, 1)) {
                system("cls");
                printAllClientsBalance(jk);
                system("pause");
            }
            else {
                cout << "You don't have permission to view user list!\n";
                system("pause");
            }
            break;
        case 2: {
            if (hasPermission(currentUser.permission, 2)) {
                char again;
                do {
                    appendToFi(DATA_users, printfullacssesusers());
                    cout << "Do you want to add another user? [y/n]: ";
                    cin >> again;
                } while (again == 'y' || again == 'Y');
                jk = readFil(DATA_users);
            }
            else {
                cout << "You don't have permission to add users!\n";
                system("pause");
            }
            break;
        }
        case 3:
            if (hasPermission(currentUser.permission, 4)) {
                deleteuser(readusername(), readuserPasward(), jk);
                jk = readFil(DATA_users);
            }
            else {
                cout << "You don't have permission to delete users!\n";
                system("pause");
            }
            break;
        case 4:
            if (hasPermission(currentUser.permission, 8)) {
                updateuser(readusername(), readuserPasward(), jk);
                jk = readFil(DATA_users);
            }
            else {
                cout << "You don't have permission to update users!\n";
                system("pause");
            }
            break;
        case 5:
            if (hasPermission(currentUser.permission, 16)) {
                findUser();
            }
            else {
                cout << "You don't have permission to search users!\n";
                system("pause");
            }
            break;
        }
    } while (choice != 6);
}

// ======================
//  CLIENT RECORD FUNCTIONS
// ======================

string formatUserData(const AccountRecord& user) {
    string sep = "//";
    return user.accountNumber + sep +
        user.pinCode + sep +
        user.fullName + sep +
        user.phoneNumber + sep +
        to_string(user.balance) + sep;
}

vector<AccountRecord> readFile(const string& filename) {
    fstream file;
    vector<AccountRecord> records;
    file.open(filename, ios::in);
    if (file.is_open()) {
        string line;
        while (getline(file, line)) {
            if (!trim(line).empty()) {
                vector<string> parts = splitString(line, "//");
                if (parts.size() == 5) {
                    AccountRecord user;
                    user.accountNumber = trim(parts[0]);
                    user.pinCode = trim(parts[1]);
                    user.fullName = trim(parts[2]);
                    user.phoneNumber = trim(parts[3]);
                    user.balance = stod(parts[4]);
                    records.push_back(user);
                }
            }
        }
        file.close();
    }
    return records;
}

void writeFile(const string& filename, const vector<AccountRecord>& records) {
    fstream file(filename, ios::out);
    if (file.is_open()) {
        for (const auto& rec : records) {
            if (!rec.MarkForDelete)
                file << formatUserData(rec) << "\n";
        }
        file.close();
    }
}

void appendToFile(const string& filename, const AccountRecord& record) {
    fstream file(filename, ios::app);
    if (file.is_open()) {
        file << formatUserData(record) << "\n";
        file.close();
    }
}

bool findAccount(const string& accNumber, AccountRecord& client, const vector<AccountRecord>& records) {
    for (const auto& rec : records) {
        if (trim(rec.accountNumber) == trim(accNumber)) {
            client = rec;
            return true;
        }
    }
    return false;
}

bool flagAccountForDelete(const string& accNumber, vector<AccountRecord>& clients) {
    for (auto& rec : clients) {
        if (trim(rec.accountNumber) == trim(accNumber)) {
            rec.MarkForDelete = true;
            return true;
        }
    }
    return false;
}

void printCluntData(const AccountRecord& user)
{
    cout << "Account Number: " << user.accountNumber << "\n"
        << "PIN Code: " << user.pinCode << "\n"
        << "Full Name: " << user.fullName << "\n"
        << "Phone Number: " << user.phoneNumber << "\n"
        << "Balance: " << fixed << setprecision(2) << user.balance << "\n"
        << "-----------------------------\n";
}

AccountRecord readUserData() {
    AccountRecord record;
    cout << "Please enter account number: ";
    cin >> record.accountNumber;
    cout << "Please enter PIN code: ";
    cin >> record.pinCode;
    cout << "Please enter full name: ";
    getline(cin >> ws, record.fullName);
    cout << "Please enter phone number: ";
    cin >> record.phoneNumber;
    cout << "Please enter balance: ";
    cin >> record.balance;
    return record;
}

AccountRecord updateAccountData(const string& accNumber) {
    AccountRecord record;
    record.accountNumber = accNumber;
    cout << "Please enter new PIN code: ";
    cin >> record.pinCode;
    cout << "Please enter new full name: ";
    getline(cin >> ws, record.fullName);
    cout << "Please enter new phone number: ";
    cin >> record.phoneNumber;
    cout << "Please enter new balance: ";
    cin >> record.balance;
    return record;
}

void PrintClientRecord(const AccountRecord& Client) {
    cout << "| " << setw(15) << left << Client.accountNumber
        << "| " << setw(10) << left << Client.pinCode
        << "| " << setw(40) << left << Client.fullName
        << "| " << setw(12) << left << Client.phoneNumber
        << "| " << setw(12) << left << fixed << setprecision(2) << Client.balance << '\n';
}

void PrintAllClientsData(const vector<AccountRecord>& vClients) {
    cout << "\n\t\t\tClient List (" << vClients.size() << ") Client(s).";
    cout << "\n__\n";
    cout << "| " << setw(15) << left << "Account Number"
        << "| " << setw(10) << left << "PIN Code"
        << "| " << setw(40) << left << "Client Name"
        << "| " << setw(12) << left << "Phone"
        << "| " << setw(12) << left << "Balance" << '\n';
    cout << "\n";
    for (const auto& Client : vClients)
        PrintClientRecord(Client);
    cout << "\n";
}

string readClientNumber() {
    string AccountNumber;
    cout << "\nPlease enter account number: ";
    cin >> AccountNumber;
    return AccountNumber;
}

void printClient() {
    AccountRecord Client;
    string AccountNumber = readClientNumber();
    vector<AccountRecord> clients = readFile(DATA_FILE);
    if (findAccount(AccountNumber, Client, clients))
        printCluntData(Client);
    else
        cout << "\nClient not found.\n";
}

// ======================
//  TRANSACTIONS
// ======================

bool depositToAccount(const string& accNumber, vector<AccountRecord>& clients) {
    for (auto& client : clients) {
        if (client.accountNumber == accNumber) {
            printCluntData(client);
            double amount;
            cout << "Enter amount to deposit: ";
            cin >> amount;
            if (amount <= 0) {
                cout << "Invalid amount.\n";
                return false;
            }
            client.balance += amount;
            writeFile(DATA_FILE, clients);
            cout << "Deposit successful. New balance: " << client.balance << "\n";
            return true;
        }
    }
    cout << "Client not found.\n";
    return false;
}

bool withdrawFromAccount(const string& accNumber, vector<AccountRecord>& clients) {
    for (auto& client : clients) {
        if (client.accountNumber == accNumber) {
            printCluntData(client);
            double amount;
            cout << "Enter amount to withdraw: ";
            cin >> amount;
            if (amount <= 0 || amount > client.balance) {
                cout << "Invalid amount.\n";
                return false;
            }
            client.balance -= amount;
            writeFile(DATA_FILE, clients);
            cout << "Withdrawal successful. New balance: " << client.balance << "\n";
            return true;
        }
    }
    cout << "Client not found.\n";
    return false;
}

short trmainMenu() {
    cout << "=====================================\n";
    cout << "\nTransactions Menu\n";
    cout << "=====================================\n";
    cout << "\t[1] Deposit\n";
    cout << "\t[2] Withdraw\n";
    cout << "\t[3] Total Balances\n";
    cout << "\t[4] Back to Main Menu\n";
    cout << "=====================================\n";
    int choice;
    cout << "\nEnter your choice: ";
    cin >> choice;
    system("cls");
    return choice;
}

void printAllClientsBalance(const vector<AccountRecord>& clients) {
    cout << "\n========================================================\n";
    cout << left << setw(20) << "Name"
        << setw(20) << "Account Number"
        << setw(15) << "Balance" << "\n";
    cout << "========================================================\n";
    for (const auto& client : clients) {
        cout << left << setw(20) << client.fullName
            << setw(20) << client.accountNumber
            << setw(15) << client.balance << "\n";
    }
    cout << "========================================================\n";
    cout << "Total clients: " << clients.size() << "\n";
}

void printtrmainMenu(Accuontredusers& currentUser) {
    if (!hasPermission(currentUser.permission, 32)) 
    {

        cout << "You don't have permission to access transactions!\n";
        system("pause");
        return;
    }

    vector<AccountRecord> clients = readFile(DATA_FILE);
    short choice;
    do {
        choice = trmainMenu();
        switch (choice) {
        case 1: depositToAccount(readClientNumber(), clients); break;
        case 2: withdrawFromAccount(readClientNumber(), clients); break;
        case 3: printAllClientsBalance(clients); break;
        }
        system("pause");
    } while (choice != 4);
}

// ======================
//  MAIN MENU
// ======================

int mainMenu() {
    system("cls");
    cout << "=====================================\n";
    cout << "Main Menu\n";
    cout << "=====================================\n";
    cout << "[1] Show Client List\n";
    cout << "[2] Add New Client\n";
    cout << "[3] Delete Client\n";
    cout << "[4] Update Client\n";
    cout << "[5] Search Client\n";
    cout << "[6] Transactions\n";
    cout << "[7] Manage Users\n";
    cout << "[8] User Information\n";
    cout << "[9] Change Password\n";
    cout << "[10] Logout\n";
    int choice;
    cout << "\nEnter your choice: ";
    cin >> choice;
    return choice;
}

void saveUsersLoop() {
    char choice;
    do {
        AccountRecord record = readUserData();
        appendToFile(DATA_FILE, record);
        cout << "Do you want to add another client? [y/n]: ";
        cin >> choice;
        system("cls");
    } while (choice == 'y' || choice == 'Y');
}

bool deleteClient(const string& accNumber, vector<AccountRecord>& clients) {
    AccountRecord cl;
    if (findAccount(accNumber, cl, clients)) {
        printCluntData(cl);
        char input;
        cout << "Are you sure you want to delete this client? [y/n]: ";
        cin >> input;
        if (input == 'y' || input == 'Y') {
            flagAccountForDelete(accNumber, clients);
            writeFile(DATA_FILE, clients);
            cout << "Client deleted successfully.\n";
            return true;
        }
    }
    else {
        cout << "Account not found.\n";
    }
    return false;
}

bool updateClient(const string& accNumber, vector<AccountRecord>& clients) {
    AccountRecord cl;
    if (findAccount(accNumber, cl, clients)) {
        printCluntData(cl);
        char input;
        cout << "Do you want to update this client? [y/n]: ";
        cin >> input;
        if (input == 'y' || input == 'Y') {
            for (auto& ui : clients) {
                if (ui.accountNumber == accNumber) {
                    ui = updateAccountData(accNumber);
                    break;
                }
            }
            writeFile(DATA_FILE, clients);
            cout << "Client updated successfully.\n";
            return true;
        }
    }
    else {
        cout << "Client not found.\n";
    }
    return false;
}

// ======================
//  MAIN LIST FUNCTION
// ======================

void printList(Accuontredusers& currentUser) {
    vector<AccountRecord> clients = readFile(DATA_FILE);
    int choice;

    do {
        choice = mainMenu();
        switch (choice) {
        case 1:
            if (hasPermission(currentUser.permission, 1)) {
                system("cls");
                PrintAllClientsData(clients);
                system("pause");
            }
            else {
                system("cls");

                cout << "You don't have permission to view client list!\n";
                system("pause");
            }
            break;
        case 2:
            if (hasPermission(currentUser.permission, 2)) {
                system("cls");
                saveUsersLoop();
                clients = readFile(DATA_FILE);
            }
            else {
                system("cls");

                cout << "You don't have permission to add clients!\n";
                system("pause");
            }
            break;
        case 3:
            if (hasPermission(currentUser.permission, 4)) {
                system("cls");
                deleteClient(readClientNumber(), clients);
                clients = readFile(DATA_FILE);
            }
            else {
                system("cls");

                cout << "You don't have permission to delete clients!\n";
                system("pause");
            }
            break;
        case 4:
            if (hasPermission(currentUser.permission, 8)) {
                system("cls");
                updateClient(readClientNumber(), clients);
                clients = readFile(DATA_FILE);
            }
            else {
                system("cls");

                cout << "You don't have permission to update clients!\n";
                system("pause");
            }
            break;
        case 5:
            if (hasPermission(currentUser.permission, 16)) {
                system("cls");
                printClient();
                system("pause");
            }
            else {
                system("cls");

                cout << "You don't have permission to search clients!\n";
                system("pause");
            }
            break;
        case 6:
            printtrmainMenu(currentUser);
            clients = readFile(DATA_FILE);
            break;
        case 7:
            if (hasPermission(currentUser.permission, 64)) {
                system("cls");
                print(currentUser);
                system("pause");
            }
            else {
                system("cls");

                cout << "You don't have permission to manage users!\n";
                system("pause");
            }
            break;
        case 8:
            system("cls");
            showUserInfo(currentUser);
            break;
        case 9:
            system("cls");
            changePassword(currentUser);
            break;
        case 10:
            system("cls");
            loginUser(currentUser);
            break;
        }
    } while (choice != 11);
}

// ======================
//  MAIN
// ======================

int main() {
    // Create default admin user if not exists
    createDefaultAdmin();

    Accuontredusers currentUser;

    // Login first
    if (loginUser(currentUser)) {
        printList(currentUser);
    }

    return 0;
}