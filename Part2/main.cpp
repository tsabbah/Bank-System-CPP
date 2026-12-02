#include<iostream>
#include<iomanip>
#include<fstream>
#include<string>
#include<vector>
#include <limits>

using namespace std;

void Bank();
void ManageUsers();
void Login();

const string FileName = "BankFile.txt";
const string FileNameOfUser = "Users.txt";

enum Acsess {
    pre_showClientList = 1,
    pre_AddNewClient,
    pre_DeleteClient,
    pre_UpdateClient,
    pre_FindClient,
    pre_Transcation,
    pre_ManageUsers
};

struct client {
    string AccountNumber;
    string Name;
    string phone;
    string pincode;
    double AccountBalance;
};

struct clientUser {
    string name;
    string password;
    int acsses;
    vector<Acsess> v;
};

void goBack() {
    cout << "\n \n press any key to go back to Main Menue......." << endl;
    cin.ignore();
    cin.get();
    system("cls");
    Bank();
}

void goBackUsers() {
    cout << "\n \n press any key to go back to Main Menue......." << endl;
    cin.ignore();
    cin.get();
    system("cls");
    ManageUsers();
}

vector<string> ConvertLineToVector(string s, string delime = "#//#") {
    vector<string> vv;
    size_t pos;
    string word;
    while ((pos = s.find(delime)) != string::npos) {
        word = s.substr(0, pos);
        if (word != "") {
            vv.push_back(word);
        }
        s.erase(0, pos + delime.length());
    }
    if (s != "") {
        vv.push_back(s);
    }
    return vv;
}

client ConvertVectorToClient(const vector<string>& v) {
    client c;
    c.AccountNumber = "";
    c.Name = "";
    c.phone = "";
    c.pincode = "";
    c.AccountBalance = 0.0;
    if (v.size() >= 1) c.AccountNumber = v[0];
    if (v.size() >= 2) c.Name = v[1];
    if (v.size() >= 3) c.phone = v[2];
    if (v.size() >= 4) c.pincode = v[3];
    if (v.size() >= 5) {
        try {
            c.AccountBalance = stod(v[4]);
        }
        catch (...) {
            c.AccountBalance = 0.0;
        }
    }
    return c;
}

clientUser ConvertVectorToclientUser(const vector<string>& v) {
    clientUser c;
    c.name = "";
    c.password = "";
    c.acsses = 0;
    c.v.clear();
    if (v.size() >= 1) c.name = v[0];
    if (v.size() >= 2) c.password = v[1];
    if (v.size() >= 3) {
        try {
            c.acsses = stoi(v[2]);
        }
        catch (...) {
            c.acsses = 0;
        }
    }

    return c;
}

void printTheClient(const vector<client>& v) {
    system("cls");
    cout << "\n\n" << setw(50) << "Client List (" << v.size() << ") Clients (S). \n" << endl;
    cout << string(95, '=') << "\n\n";
    cout << string(95, '-') << "\n";
    cout << "| " << left << setw(20) << "AccountNumber"
        << "| " << left << setw(15) << " Phone "
        << "| " << left << setw(20) << " Client Name "
        << "| " << left << setw(15) << " Pincode "
        << "| " << left << setw(15) << " Balance " << "|" << endl;
    cout << string(95, '-') << "\n";
    for (const client& c : v) {
        cout << "| " << left << setw(20) << c.AccountNumber
            << "| " << left << setw(15) << c.phone
            << "| " << left << setw(20) << c.Name
            << "| " << left << setw(15) << c.pincode
            << "| " << left << setw(15) << c.AccountBalance << "|" << endl;
    }
    cout << string(95, '-') << "\n";
}

vector<client> FileInVector() {
    vector<client> v;
    fstream MyFile;
    MyFile.open(FileName, ios::in);
    if (MyFile.is_open()) {
        string line;
        while (getline(MyFile, line)) {
            vector<string> parts = ConvertLineToVector(line);
            v.push_back(ConvertVectorToClient(parts));
        }
        MyFile.close();
    }
    return v;
}

void ShowTheClient() {
    printTheClient(FileInVector());
    goBack();
}

string converClientToLine(const client& c, string delime = "#//#") {
    string s;
    s += c.AccountNumber + delime;
    s += c.Name + delime;
    s += c.phone + delime;
    s += c.pincode + delime;
    s += to_string(c.AccountBalance) + delime;
    return s.substr(0, s.length() - delime.length());
}

string converClientUsersToLine(const clientUser& c, string delime = "#//#") {
    string s;
    s += c.name + delime;
    s += c.password + delime;
    s += to_string(c.acsses) + delime;

    return s.substr(0, s.length() - delime.length());
}

bool cheakTheAccountNumber(const string& s) {

    vector<client> v = FileInVector();
    if (v.empty()) return true;
    for (const client& c : v) {
        if (c.AccountNumber == s) {
            return false;
        }
    }
    return true;
}

void AddNewClient() {
    system("cls");
    cout << "---------------------------------" << endl;
    cout << setw(25) << "Add New Client :) " << endl;
    cout << "---------------------------------\n\n" << endl;
    client r;
    char x;
    bool b;
    do {
        do {
            cout << "Enter The Account Number : ";
            getline(cin >> ws, r.AccountNumber);
            b = cheakTheAccountNumber(r.AccountNumber);
            if (b == false) {
                cout << "client with [" << r.AccountNumber << "] Already exist, Enter Another account Number : ";
            }
        } while (!b);
        cout << "Enter The Name : ";
        getline(cin, r.Name);
        cout << "Enter The Phone : ";
        getline(cin, r.phone);
        cout << "Enter The PinCode : ";
        getline(cin, r.pincode);
        cout << "Enter The AccountBalance : ";
        cin >> r.AccountBalance;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        fstream MyFile;
        MyFile.open(FileName, ios::out | ios::app);
        if (MyFile.is_open()) {
            MyFile << converClientToLine(r) << endl;
            MyFile.close();
        }
        cout << "Client adedd sucssesfully, do you need to add more : (Y,N) ? ";
        cin >> x;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    } while (x == 'y' || x == 'Y');
    goBack();
}

void printTheClient(const client& c) {
    cout << "The following are the client details : " << endl;
    cout << "------------------------------------------------------" << endl;
    cout << "Account Number : " << c.AccountNumber << endl;
    cout << " Name : " << c.Name << endl;
    cout << " phone : " << c.phone << endl;
    cout << " pincode : " << c.pincode << endl;
    cout << " Account Balance : " << c.AccountBalance << endl;
    cout << "------------------------------------------------------" << endl;
}

void DeleteClient() {
    system("cls");
    cout << "---------------------------------" << endl;
    cout << setw(25) << "Delete Client :) " << endl;
    cout << "---------------------------------\n\n" << endl;
    cout << "EnterAccount Number : ";
    string s;
    getline(cin >> ws, s);
    while (cheakTheAccountNumber(s)) {
        cout << "Client with [" << s << "] not found, enter another account number: ";
        getline(cin >> ws, s);
    }
    cout << "Are you sure your want to delete this Client Account Number ? (y/N)  ";
    char x;
    cin >> x;
    if (x == 'y' || x == 'Y') {
        vector<client> v = FileInVector();
        vector<client> v2;
        for (const client& c : v) {
            if (c.AccountNumber == s) {
                printTheClient(c);
            }
            if (c.AccountNumber != s) {
                v2.push_back(c);
            }
        }
        fstream MyFile;
        MyFile.open(FileName, ios::out);
        if (MyFile.is_open()) {
            for (const client& c : v2) {
                MyFile << converClientToLine(c) << endl;
            }
            MyFile.close();
        }
        cout << "\n Client Delete successfully. " << endl;
        goBack();
    }
    else {
        goBack();
    }
}

void UpdateClient() {
    system("cls");
    cout << "---------------------------------" << endl;
    cout << setw(25) << "Apdate Client  " << endl;
    cout << "---------------------------------\n\n" << endl;
    vector<client> v;
    string s;
    cout << "Enter The Account Number : ";
    getline(cin >> ws, s);
    v = FileInVector();
    while (cheakTheAccountNumber(s)) {
        cout << "Client with [" << s << "] not found, enter another account number: ";
        getline(cin >> ws, s);
    }
    for (client& c : v) {
        if (c.AccountNumber == s) {
            printTheClient(c);
            cout << "Are you sure your want to Ubdate this Client Account Number ? (y/N)  ";
            char x;
            cin >> x;
            if (x == 'y' || x == 'Y') {
                cout << "\nEnter new Name : ";
                getline(cin >> ws, c.Name);
                cout << "\nEnter new phone : ";
                getline(cin, c.phone);
                cout << "\nEnter new pincode : ";
                getline(cin, c.pincode);
                cout << "\nEnter new Account Balance : ";
                cin >> c.AccountBalance;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                fstream MyFile;
                MyFile.open(FileName, ios::out);
                if (MyFile.is_open()) {
                    for (const client& cs : v) {
                        MyFile << converClientToLine(cs) << endl;
                    }
                    MyFile.close();
                }
                goBack();
            }
            else {
                cout << "\n \n press any key to go back to Main Menue......." << endl;
                goBack();
            }
            break;
        }
    }
}

void FindClient() {
    system("cls");
    cout << "---------------------------------" << endl;
    cout << setw(25) << "Fined Client Screen" << endl;
    cout << "---------------------------------\n\n" << endl;
    cout << "Please Enter Account Number ? ";
    string s;
    getline(cin >> ws, s);
    while (cheakTheAccountNumber(s)) {
        cout << "Client with [" << s << "] not found, enter another account number: ";
        getline(cin >> ws, s);
    }
    vector<client> v = FileInVector();
    for (const client& c : v) {
        if (c.AccountNumber == s) {
            cout << "The Following are the client details : " << endl;
            printTheClient(c);
            break;
        }
    }
    cout << "\n \n press any key to go back to Main Menue......." << endl;
    goBack();
}

void Deposit() {
    cout << string(50, '-') << endl;
    cout << setw(25) << "Deposit Screen" << endl;
    cout << string(50, '-') << endl;
    cout << "please enter the Account Number : ";
    string s;
    getline(cin >> ws, s);
    while (cheakTheAccountNumber(s)) {
        cout << "Client with [" << s << "] does not Exist :) \n please enter Another Account Nymber : ";
        getline(cin >> ws, s);
    }
    vector<client> v = FileInVector();
    bool found = false;
    for (client& c : v) {
        if (c.AccountNumber == s) {
            found = true;
            printTheClient(c);
            cout << "please enter deposit amount? ";
            double b;
            cin >> b;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Are you sure you want perform this transcation y/n ? ";
            char ch;
            cin >> ch;
            if (ch == 'y' || ch == 'Y') {
                c.AccountBalance += b;
            }
            break;
        }
    }
    if (found) {
        fstream MyFile;
        MyFile.open(FileName, ios::out);
        if (MyFile.is_open()) {
            for (const client& c : v) {
                MyFile << converClientToLine(c) << endl;
            }
            MyFile.close();
        }
    }
}

void WithDraw() {
    cout << string(50, '-') << endl;
    cout << setw(25) << "withDraw Screen" << endl;
    cout << string(50, '-') << endl;
    cout << "please enter the Account Number : ";
    string s;
    getline(cin >> ws, s);
    while (cheakTheAccountNumber(s)) {
        cout << "Client with [" << s << "] does not Exist :) \n please enter Another Account Nymber : ";
        getline(cin >> ws, s);
    }
    vector<client> v = FileInVector();
    bool found = false;
    for (client& c : v) {
        if (c.AccountNumber == s) {
            found = true;
            printTheClient(c);
            cout << "please enter WithDraw amount? ";
            double b;
            cin >> b;
            while (c.AccountBalance < b) {
                cout << "the amount not enough! \n please enter the number again : ";
                cin >> b;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Are you sure you want perform this transcation y/n ? ";
            char ch;
            cin >> ch;
            if (ch == 'y' || ch == 'Y') {
                c.AccountBalance = c.AccountBalance - b;
            }
            break;
        }
    }
    if (found) {
        fstream MyFile;
        MyFile.open(FileName, ios::out);
        if (MyFile.is_open()) {
            for (const client& c : v) {
                MyFile << converClientToLine(c) << endl;
            }
            MyFile.close();
        }
    }
}

void TotalBalance() {
    vector<client> v = FileInVector();
    cout << "\n" << setw(50) << " Balance List (" << v.size() << ") Client (s) \n" << endl;
    cout << string(95, '_') << endl;
    cout << "| " << left << setw(15) << "Account Number"
        << "| " << left << setw(20) << "Client Name"
        << "| " << left << setw(20) << "Balance" << endl;
    cout << string(95, '_') << endl;
    for (const client& c : v) {
        cout << "| " << left << setw(15) << c.AccountNumber
            << "| " << left << setw(20) << c.Name
            << "| " << left << setw(20) << c.AccountBalance << endl;
    }
    cout << "\n \n press any key to go back to Main Menue......." << endl;
    cin.ignore();
    cin.get();
    system("cls");
}

void MainMenue() {

    Bank();
}

void Transcation() {
    cout << string(90, '=') << endl;
    cout << setw(45) << "Transcation Menue Screen" << endl;
    cout << string(90, '=') << endl;
    cout << "\t \t [1] Deposit. \n \t \t [2] WithDraw. \n \t \t [3] Total Balance. \n \t \t [4] Main Menue. \n";
    cout << string(90, '=') << endl;
    cout << "Choose what do you want ? [1-4] ? " << endl;
    int x;
    if (!(cin >> x)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input\n";
        return;
    }
    system("cls");
    switch (x) {
    case 1: system("cls"); Deposit(); system("cls"); Transcation(); break;
    case 2: system("cls"); WithDraw(); system("cls"); Transcation(); break;
    case 3: system("cls"); TotalBalance(); Transcation(); break;
    case 4: MainMenue(); break;
    default:
        cout << " The number enter is error...! " << endl;
        break;
    }
}


void printTheListUser(const vector<clientUser>& v) {
    cout << left << setw(50) << "Users List (" << v.size() << ") User(s)." << endl;
    cout << string(90, '_') << endl;
    cout << "|" << left << setw(15) << " User Name "
        << "|" << left << setw(10) << " password "
        << "|" << left << setw(10) << " permission " << endl;
    cout << string(90, '_') << endl;
    for (const clientUser& c : v) {
        cout << "|" << left << setw(15) << c.name
            << "|" << left << setw(10) << c.password
            << "|" << left << setw(10) << c.acsses << endl;
        cout << string(90, '_') << endl;
    }
    goBackUsers();
}

void ListUser() {
    vector<clientUser> v;
    fstream MyFile;
    MyFile.open(FileNameOfUser, ios::in);
    if (MyFile.is_open()) {
        string line;
        while (getline(MyFile, line)) {
            v.push_back(ConvertVectorToclientUser(ConvertLineToVector(line)));
        }
        MyFile.close();
    }
    printTheListUser(v);
}

vector<clientUser> EnterTheVectorClientUser() {
    vector<clientUser> v;
    fstream MyFile;
    MyFile.open(FileNameOfUser, ios::in);
    if (MyFile.is_open()) {
        string line;
        while (getline(MyFile, line)) {
            v.push_back(ConvertVectorToclientUser(ConvertLineToVector(line)));
        }
        MyFile.close();
    }
    return v;
}

bool CheckTheName(const string& name) {
    vector<clientUser> v = EnterTheVectorClientUser();
    for (const clientUser& c : v) {
        if (c.name == name) {
            return true;
        }
    }
    return false;
}

bool CheckThePassword(const string& pass) {

    vector<clientUser> v = EnterTheVectorClientUser();
    for (const clientUser& c : v) {
        if (c.password == pass) {
            return true;
        }
    }
    return false;
}

void AddtoFile(const clientUser& c) {
    string s = converClientUsersToLine(c);
    fstream MyFile;
    MyFile.open(FileNameOfUser, ios::app);
    if (MyFile.is_open()) {
        MyFile << s << endl;
        MyFile.close();
    }
}

void CheckWhenCanYouAcsees(clientUser& c) {
    char m;
    cout << "do you want to give acsess to : " << endl;
    cout << " Give permission to list users? (y/n): ";
    cin >> m;
    if (m == 'y' || m == 'Y') c.v.push_back(Acsess::pre_showClientList);
    cout << " Give permission to Add New User? (y/n): ";
    cin >> m;
    if (m == 'y' || m == 'Y') c.v.push_back(Acsess::pre_AddNewClient);
    cout << " Give permission to Delete User? (y/n): ";
    cin >> m;
    if (m == 'y' || m == 'Y') c.v.push_back(Acsess::pre_DeleteClient);
    cout << " Give permission to Update User? (y/n): ";
    cin >> m;
    if (m == 'y' || m == 'Y') c.v.push_back(Acsess::pre_UpdateClient);
    cout << " Give permission to Find User? (y/n): ";
    cin >> m;
    if (m == 'y' || m == 'Y') c.v.push_back(Acsess::pre_FindClient);
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void AddNewUser() {
    clientUser c;
    char r;
    do {
        cout << string(50, '-') << endl;
        cout << "\t \t Adding new User Screen " << endl;
        cout << string(50, '-') << endl;
        cout << "Adding new user: " << endl;
        string name, password;
        cout << "Enter UserName : ";
        getline(cin >> ws, name);
        while (CheckTheName(name)) {
            cout << "the name is enter befor,plaese enter the another Name : ";
            getline(cin >> ws, name);
        }
        c.name = name;
        cout << "Enter Password : ";
        getline(cin >> ws, password);
        while (CheckThePassword(password)) {
            cout << "the password is enter befor,plaese enter the another pass : ";
            getline(cin >> ws, password);
        }
        c.password = password;
        cout << "do you want to give full acsses ? y/n: ";
        char s;
        cin >> s;
        if (s == 'y' || s == 'Y') {
            c.acsses = -1;
        }
        else {
            c.acsses = 0;
            CheckWhenCanYouAcsees(c);
        }
        AddtoFile(c);
        cout << "Added sucsessfully, you need to add more user : y/Y ? ";
        cin >> r;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    } while (r == 'y' || r == 'Y');
    goBackUsers();
}

void AddToFileAfterEdet(vector<clientUser> v, string s) {
    fstream MyFile;
    MyFile.open(FileNameOfUser, ios::out);
    if (MyFile.is_open()) {
        for (const clientUser& c : v) {
            MyFile << converClientUsersToLine(c) << endl;
        }
        MyFile.close();
    }
    cout << "\n" << s << "\n" << endl;
    goBackUsers();
}

void printTheUserDetails(const string& user, vector<clientUser>& v) {
    cout << "the following are the clientUser details : " << endl;
    cout << string(50, '=') << endl;
    for (const clientUser& c : v) {
        if (c.name == user) {
            cout << "UserName : " << c.name << endl;
            cout << "password : " << c.password << endl;
            cout << "acsses : " << c.acsses << endl;
            cout << string(50, '=') << endl;
            break;
        }
    }
}

void WhatTheUserNeedDelete(vector<clientUser>& v) {
    string u;
    vector<clientUser> vv;
    cout << "enter the name user you need to delete it : ";
    getline(cin >> ws, u);
    while (!CheckTheName(u) || u == "") {
        cout << "enter the rigth name : ";
        getline(cin >> ws, u);
    }
    printTheUserDetails(u, v);
    char b;
    cout << "Are you sure to delete this user : y/n ? ";
    cin >> b;
    if (b == 'y' || b == 'Y') {
        for (const clientUser& c : v) {
            if (c.name != u) {
                vv.push_back(c);
            }
        }
        AddToFileAfterEdet(vv, "user deleted sucseesfully...! ");
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void DeleteUser() {
    cout << string(50, '=') << endl;
    cout << "\t \t \t Delete User screen" << endl;
    cout << string(50, '=') << endl;
    vector<clientUser> v;
    fstream MyFile;
    MyFile.open(FileNameOfUser, ios::in);
    if (MyFile.is_open()) {
        string line;
        while (getline(MyFile, line)) {
            v.push_back(ConvertVectorToclientUser(ConvertLineToVector(line)));
        }
        MyFile.close();
    }
    WhatTheUserNeedDelete(v);
}

void printDetailsUser(const string& n, vector<clientUser> v) {
    cout << "\n" << string(50, '=') << endl;
    cout << "the follwing are the user details :  \n " << endl;
    for (const clientUser& c : v) {
        if (c.name == n) {
            cout << "UserName : " << c.name << endl;
            cout << "password : " << c.password << endl;
            cout << "acsses : " << c.acsses << endl;
            cout << "\n" << string(50, '=') << endl;
            break;
        }
    }
    goBackUsers();
}

void UbdateTheClientUser(vector<clientUser> v, const string& n) {
    for (clientUser& c : v) {
        if (c.name == n) {
            cout << "Enter the password : ";
            cin >> c.password;
            cout << "do you want to give full acsses ? y/n: ";
            char s;
            cin >> s;
            if (s == 'y' || s == 'Y') {
                c.acsses = -1;
            }
            else {
                CheckWhenCanYouAcsees(c);
            }
        }
    }
    AddToFileAfterEdet(v, "user ubdate sucseesfully...!");
}

void ubdate(const string& n) {
    vector<clientUser> v;
    fstream MyFile;
    MyFile.open(FileNameOfUser, ios::in);
    if (MyFile.is_open()) {
        string line;
        while (getline(MyFile, line)) {
            v.push_back(ConvertVectorToclientUser(ConvertLineToVector(line)));
        }
        MyFile.close();
    }
    UbdateTheClientUser(v, n);
}

void printTheUserDetails(const string n) {
    vector<clientUser> v;
    fstream MyFile;
    MyFile.open(FileNameOfUser, ios::in);
    if (MyFile.is_open()) {
        string line;
        while (getline(MyFile, line)) {
            v.push_back(ConvertVectorToclientUser(ConvertLineToVector(line)));
        }
        MyFile.close();
    }
    cout << "Are you sure need to ubdate this user : y/n ? ";
    char c;
    cin >> c;
    if (c == 'y' || c == 'Y') {
        ubdate(n);
    }
    printDetailsUser(n, v);
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void FindUser() {
    cout << string(50, '=') << endl;
    cout << "\t \t Find User Screen " << endl;
    cout << string(50, '=') << endl;
    cout << "please Enter username ? ";
    string n;
    getline(cin >> ws, n);
    while (!CheckTheName(n) || n == "") {
        cout << "enter the rigth name : ";
        getline(cin >> ws, n);
    }
    vector<clientUser> v = EnterTheVectorClientUser();
    printDetailsUser(n, v);
}

void UbdateUser() {
    cout << string(50, '=') << endl;
    cout << "\t \t Ubdate User Screen " << endl;
    cout << string(50, '=') << endl;
    cout << "please enter username ? ";
    string n;
    getline(cin >> ws, n);
    while (!CheckTheName(n) || n == "") {
        cout << "enter the rigth name : ";
        getline(cin >> ws, n);
    }
    printTheUserDetails(n);
}

void ChooseTheNo() {
    int n;
    if (!(cin >> n)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << " Invalid input " << endl;
        return;
    }
    switch (n) {
    case(1): system("cls"); ListUser(); break;
    case(2): system("cls"); AddNewUser(); break;
    case(3): system("cls"); DeleteUser(); break;
    case(4): system("cls"); UbdateUser(); break;
    case(5): system("cls"); FindUser(); break;
    case(6): system("cls"); MainMenue(); break;
    default:
        cout << " The number enter is error...! " << endl;
    }
}

void printOfMenueOfUsers() {
    cout << string(50, '=') << endl;
    cout << left << "\t \t Manage Users Menue Screen " << endl;
    cout << string(50, '=') << endl;
    cout << "\t \t [1] list User. \n";
    cout << "\t \t [2] Add New User. \n";
    cout << "\t \t [3] Delete User. \n";
    cout << "\t \t [4] Ubdate User. \n";
    cout << "\t \t [5] Find User. \n";
    cout << "\t \t [6] Main Menue. \n";
    cout << string(50, '=') << endl;
    cout << "Choose what do you want to do ?[1-6] ?";
    ChooseTheNo();
}

void ManageUsers() {
    printOfMenueOfUsers();
}

void LogOut() {
    Login();
    return;
}

string enumToString(Acsess a) {
    if (a == Acsess::pre_showClientList) return "ShowTheClient";
    if (a == Acsess::pre_AddNewClient) return "AddNewClient";
    if (a == Acsess::pre_DeleteClient) return "DeleteClient";
    if (a == Acsess::pre_UpdateClient) return "UpdateClient";
    if (a == Acsess::pre_FindClient) return "FindClient";
    if (a == Acsess::pre_Transcation) return "Transcation";
    if (a == Acsess::pre_ManageUsers) return "ManageUsers";
    return "";
}

void printNoAcsess() {
    cout << string(50, '=') << endl;
    cout << "Acsees Denied \n you dont have permission to do this, \n please conate your Admin." << endl;
    cout << string(50, '=') << endl;
    goBack();
}

bool checkAllAcsess(const string& s) {
    vector<clientUser> vv;
    fstream MyFile;
    MyFile.open(FileNameOfUser, ios::in);
    if (MyFile.is_open()) {
        string line;
        while (getline(MyFile, line)) {
            vv.push_back(ConvertVectorToclientUser(ConvertLineToVector(line)));
        }
        MyFile.close();
    }
    for (const clientUser& c : vv) {
        if (c.acsses == -1) return true;
        else {
            for (const Acsess& a : c.v) {
                if (enumToString(a) == s) return true;
            }
        }
    }
    return false;
}

void Bank() {
    cout << "======================================================" << endl;
    cout << "                   Main Menue Screen                  " << endl;
    cout << "======================================================" << endl;
    cout << "     " << "[1] show Client List " << endl;
    cout << "     " << "[2] Add New Client " << endl;
    cout << "     " << "[3] Delete Client " << endl;
    cout << "     " << "[4] Update Client " << endl;
    cout << "     " << "[5] Find Client " << endl;
    cout << "     " << "[6] Transcation " << endl;
    cout << "     " << "[7] Manage Users " << endl;
    cout << "     " << "[8] Exit " << endl;
    cout << "====================================================" << endl;
    cout << "Choose the Number what do you want ? " << endl;
    int no;
    if (!(cin >> no)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input\n";
        return;
    }
    system("cls");
    switch (no) {
    case 1:
        if (checkAllAcsess("ShowTheClient")) ShowTheClient();
        else printNoAcsess();
        break;
    case 2:
        if (checkAllAcsess("AddNewClient")) AddNewClient();
        else printNoAcsess();
        break;
    case 3:
        if (checkAllAcsess("DeleteClient")) DeleteClient();
        else printNoAcsess();
        break;
    case 4:
        if (checkAllAcsess("UpdateClient")) UpdateClient();
        else printNoAcsess();
        break;
    case 5:
        if (checkAllAcsess("FindClient")) FindClient();
        else printNoAcsess();
        break;
    case 6:
        if (checkAllAcsess("Transcation")) {
            system("cls");
            Transcation();
        }
        else printNoAcsess();
        break;
    case 7:
        if (checkAllAcsess("ManageUsers")) {
            system("cls");
            ManageUsers();
        }
        else printNoAcsess();
        break;
    case 8:
        LogOut();
        break;
    default:
        cout << " The number enter is error...! " << endl;
        break;
    }
}

bool CheckThePassword(const string& pass, const string& name) {
    vector<clientUser> v = EnterTheVectorClientUser();
    for (const clientUser& c : v) {
        if (c.name == name && c.password == pass) {
            return true;
        }
    }
    return false;
}

void Login() {
    cout << string(50, '=') << endl;
    cout << "\t \t Login Screen " << endl;
    cout << string(50, '=') << endl;
    cout << "please Enter username ? ";
    string name;
    getline(cin >> ws, name);
    cout << "please Enter password ? ";
    string pass;
    getline(cin >> ws, pass);
    while (!CheckTheName(name) || !CheckThePassword(pass, name)) {
        cout << " Invlaid UserName/Password...! " << endl;
        cout << "please Enter username ? ";
        getline(cin >> ws, name);
        cout << "please Enter password ? ";
        getline(cin >> ws, pass);
    }
    system("cls");
    Bank();
}


int main() {
    Login();
    return 0;
}
