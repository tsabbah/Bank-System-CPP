#include<iostream> 
#include<iomanip> 
#include<fstream> 
#include<string> 
#include<vector> 


using namespace std; 
 
void Bank();
const string FileName = "BankFile.txt";

struct client {
	string AccountNumber;
	string Name;
	string phone;
	string pincode;
	double AccountBalance;

};

void goBack() {

	cout << "\n \n press any key to go back to Main Menue......." << endl;

	cin.ignore();
	cin.get();
	system("cls");
	Bank();

}

vector<string> ConvertLineToVector(string s,string delime="#//#") {
	vector<string>vv;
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

client ConvertVectorToClient(vector<string>v) {
	client c;
	c.AccountNumber = v[0];
	c.Name = v[1];
	c.phone = v[2];
	c.pincode = v[3];
	c.AccountBalance = (stod) (v[4]);

	return c;
}

void printTheClient(vector<client>v) {

	system("cls");

	cout <<"\n\n"<< setw(50) << "Client List (" << v.size() << ") Clients (S). \n" << endl;
	cout << string(95, '=') << "\n\n";


	cout << string(95, '-') << "\n";

	cout << "| " << left<< setw(20)  << "AccountNumber" 
		 << "| " << left << setw(15) << " Phone "
		 << "| " << left << setw(20) << " Client Name "
		 << "| " << left << setw(15) << " Pincode " 
	     << "| " << left << setw(15) << " Balance " <<"|" << endl;
	
	cout << string(95, '-') << "\n";

	for (client c : v) {
		cout<< "| " << left << setw(20) << c.AccountNumber 
			<< "| " << left << setw(15) << c.phone
			<< "| " << left << setw(20) << c.Name 
			<< "| " << left << setw(15) << c.pincode 
			<< "| " << left << setw(15) << c.AccountBalance << "|" << endl;
	}

	cout << string(95, '-') << "\n";

}

vector<client> FileInVector() {

	vector<client>v;
	fstream MyFile;
	MyFile.open(FileName, ios::in);
	if (MyFile.is_open()) {
		string line;
		while (getline(MyFile, line)) {
			v.push_back(ConvertVectorToClient(ConvertLineToVector(line)));
		}
	}

	return v;
}

void ShowTheClient() {

	printTheClient(FileInVector());
	goBack();
}

string converClientToLine(client c,string delime="#//#") {
	string s;
	s += c.AccountNumber + delime;
	s += c.Name + delime;
	s += c.phone + delime;
	s += c.pincode + delime;
	s += to_string(c.AccountBalance) + delime;

	return s.substr(0, s.length() - delime.length());
}

bool cheakTheAccountNumber(string s) {

	vector<client>v;
	bool b = true;

	fstream MyFile;
	MyFile.open(FileName, ios::in);
	if (MyFile.is_open()) {

		

		if (MyFile.peek() != EOF) {
			string line;
			while (getline(MyFile, line)) {
				v.push_back(ConvertVectorToClient(ConvertLineToVector(line)));
			}
			MyFile.close();
		}

		else {
			return true;
		}
			for (client c : v) {
				if (c.AccountNumber == s) {
					b = false;
					return b;
				}
			}			
	}
	MyFile.close();

	return b;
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
	
		fstream MyFile;
		MyFile.open(FileName, ios::out | ios::app);
		if (MyFile.is_open()) {
			MyFile << converClientToLine(r) << endl;
			MyFile.close();

		}
		cout << "Client adedd sucssesfully, do you need to add more : (Y,N) ? ";
		 cin >> x;
	} 
	while (x == 'y' || x == 'Y');

	goBack();

}


void printTheClient(client c) {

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

			vector<client>v;
			v = FileInVector();

			vector<client>v2;

			for (client c : v) {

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
				for (client c : v2) {
					MyFile << converClientToLine(c) << endl;
				}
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
	
	vector<client>v;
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

					fstream MyFile;
					MyFile.open(FileName, ios::out);
					if (MyFile.is_open()) {
						for (client cs : v) {
							MyFile << converClientToLine(cs) << endl;
						}
						MyFile.close();
					}
				}
				goBack();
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

	vector<client>v;
	v = FileInVector();

	for (client c : v) {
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

	vector<client>v;

	while (cheakTheAccountNumber(s)) {
		cout << "Client with [" << s << "] does not Exist :) \n please enter Another Account Nymber : ";
		getline(cin, s);
	}

	v = FileInVector();
	for (client &c : v) {
		if (c.AccountNumber == s) {
			printTheClient(c);

			cout << "please enter deposit amount? ";
			double b;
			cin >> b;

			cout << "Are you sure you want perform this transcation y/n ? ";
			char ch;
			cin >> ch;

			if (ch == 'y' || ch == 'Y') {
				c.AccountBalance += b;
			}

			break;
		}
	}

	fstream MyFile;
	MyFile.open(FileName, ios::out);
	if (MyFile.is_open()) {
		for (client &c : v) {
			MyFile << converClientToLine(c) << endl;
		}
		MyFile.close();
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
		getline(cin, s);
	}

	vector<client>v = FileInVector();
	for (client &c : v) {
		if (c.AccountNumber == s) {
			printTheClient(c);

			cout << "please enter WithDraw amount? ";
			double b;
			cin >> b;
			while (c.AccountBalance < b) {
				cout << "the amount not enough! \n please enter the number again : ";
				cin >> b;
			}

			cout << "Are you sure you want perform this transcation y/n ? ";
			char ch;
			cin >> ch;

			if (ch == 'y' || ch == 'Y') {
				c.AccountBalance = c.AccountBalance - b;
			}

			break;
		}
	}


	fstream MyFile;
	MyFile.open(FileName, ios::out);
	if (MyFile.is_open()) {
		for (client &c : v) {
			MyFile << converClientToLine(c) << endl;
			
		}
		MyFile.close();
	}
	

}




void TotalBalance() {

	vector<client>v = FileInVector();

	cout <<"\n"<< setw(50) << " Balance List (" << v.size() << ") Client (s) \n" << endl;
	cout << string(95, '_') << endl;


	cout << "| " << left << setw(15)  << "Account Number"
		 << "| " << left << setw(20) << "Client Name"
		 << "| " << left << setw(20) << "Balance" << endl;

	cout << string(95, '_') << endl;

	for (client c : v) {


		cout << "| " << left << setw(15)  << c.AccountNumber
			 << "| " << left << setw(20)  << c.Name
			 << "| " << left << setw(20)  << c.AccountBalance << endl;

	}

	cout << "\n \n press any key to go back to Main Menue......." << endl;

	cin.ignore();
	cin.get();
	system("cls");
	
}




void MainMenue() {
	
	goBack();

}





void Transcation() {
	cout << string(90, '=') << endl;
	cout << setw(45) << "Transcation Menue Screen" << endl;
	cout << string(90, '=') << endl;

	cout << "\t \t [1] Deposit. \n \t \t [2] WithDraw. \n \t \t [3] Total Balance. \n \t \t [4] Main Menue. \n";

	cout << string(90, '=') << endl;

	cout << "Choose what do you want ? [1-4] ? " << endl;
	int x; cin >> x;
	
	switch (x) {

	case 1: system("cls"), Deposit(), system("cls"), Transcation();
		break;

	case 2: system("cls"),  WithDraw() ,system("cls"), Transcation();
		break;

	case 3:system("cls"), TotalBalance(), Transcation(); 
		break;

	case 4:MainMenue();
		break;






	}

}




void Exist() {

	system("cls");

	cout << "---------------------------------" << endl;
	cout << setw(25) << "Program End :) " << endl;
	cout << "---------------------------------\n\n" << endl;

	return;
}



void Bank() {

	

	cout << "======================================================" << endl;
	cout << "                   Main Menue Screen                  " << endl;
	cout << "======================================================" << endl;

	cout  <<"     " << "[1] show Client List " <<endl;
	cout << "     " << "[2] Add New Client " << endl;
	cout << "     " << "[3] Delete Client " << endl;
	cout << "     " << "[4] Update Client " << endl;
	cout << "     " << "[5] Find Client " << endl;
	cout << "     " << "[6] Transcation " << endl;
	cout << "     " << "[7] Exit " << endl;
	cout << "====================================================" << endl;
	cout << "Choose the Number what do you want ? " << endl;

	int no;
	cin >> no;
	switch (no) {

	case 1:ShowTheClient();
		break;

	case 2:AddNewClient();
		break;

	case(3):DeleteClient();
		break;

	case(4):UpdateClient();
		break;

	case(5):FindClient();
		break;

	case(6): system("cls") , Transcation();
		break;

	case(7):Exist();
		break;

	}
}




int main() {

	Bank();

	return 0;

}
