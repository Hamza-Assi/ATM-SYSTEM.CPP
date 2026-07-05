#include<iostream>
#include<string>
#include<vector>
#include<iomanip>
#include<cctype>
#include<fstream>

using namespace std;

const string ClientsFileName = "Clients.txt";

void Login();
void ShowMainMenue();
void ShowQuickWithDrawScreen();
void ShowNormalWithDrawScreen();

enum enMainMenueOptions
{
	enQuickWithdraw = 1,
	enNormalWithDraw = 2,
	enDeposit = 3,
	enCheckBalance = 4,
	enExit = 5
};

struct sClient
{
	string AccountNumber = "";
	string PinCode = "";
	string Name = "";
	string Phone = "";
	double AccountBalance = 0;
	bool MarkToDelete = false;
};
sClient CurrentClient;

vector <string> SplitString(string S1, string Delim)
{
	vector <string> vString;
	short Pos = 0;
	string sWord;

	while ((Pos = S1.find(Delim)) != std::string::npos)
	{
		sWord = S1.substr(0, Pos);
		if (sWord != "")
		{
			vString.push_back(sWord);
		}
		S1.erase(0, Pos + Delim.length());
	}
	if (S1 != "");
	vString.push_back(S1);

	return vString;
}
sClient ConvertLineToRecord(string Line, string Delim = "#//#")
{
	sClient Clinet;
	vector <string> vClientData;

	vClientData = SplitString(Line, Delim);

	Clinet.AccountNumber = vClientData[0];
	Clinet.PinCode = vClientData[1];
	Clinet.Name = vClientData[2];
	Clinet.Phone = vClientData[3];
	Clinet.AccountBalance = stod(vClientData[4]);

	return Clinet;


}
string ConvertRecordToLine(sClient Client, string Seperator = "#//#")
{

	string stClientRecord = "";

	stClientRecord += Client.AccountNumber + Seperator;
	stClientRecord += Client.PinCode + Seperator;
	stClientRecord += Client.Name + Seperator;
	stClientRecord += Client.Phone + Seperator;
	stClientRecord += to_string(Client.AccountBalance);

	return stClientRecord;

}
vector <sClient> LoadClientsDataFromFile(string FileName)
{
	vector <sClient> vClients;
	fstream MyFile;
	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{
		sClient Client;
		string Line;
		while (getline(MyFile, Line))
		{
			Client = ConvertLineToRecord(Line);
			vClients.push_back(Client);
		}
		MyFile.close();
	}
	return vClients;
}
vector <sClient> SaveClientsDataToFile(string FileName, vector <sClient> vClients)
{

	fstream MyFile;
	MyFile.open(FileName, ios::out);//overwrite

	string DataLine;

	if (MyFile.is_open())
	{

		for (sClient C : vClients)
		{

			if (C.MarkToDelete == false)
			{
				//we only write records that are not marked for delete.  
				DataLine = ConvertRecordToLine(C);
				MyFile << DataLine << endl;

			}

		}

		MyFile.close();

	}

	return vClients;

}

bool FindClientByAccountNumberAndPinCode(string AccountNumber, string PinCode, sClient& Clinet)
{
	vector <sClient> vClients= LoadClientsDataFromFile(ClientsFileName);

	for (sClient& C : vClients)
	{
		if (C.AccountNumber == AccountNumber && C.PinCode == PinCode)
		{
			Clinet = C;
			return true;
		}
	}
	return false;
}

short ReadMainMenueOption()
{
	short Option;
	cout << "Choose Number [1 To 5] ? ";
	cin >> Option;
	return Option;
}

void GoBackToMainMenue()
{
	ShowMainMenue();
}

short ReadQuickWithDrawOption()
{
	short Option = 0;
	cout << "\nChoose What to Do [1 To 9] ? ";
	cin >> Option;
	return Option;
}

bool DepositBalanceToClinetByAccountNumber(string AccountNumber, double Amount, vector <sClient>& vClinets)
{
	char Answer = 'n';

	cout << "\nAre you sure you want perfrom this transaction Y/N ? ";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		for (sClient& C : vClinets)
		{
			if (C.AccountNumber == AccountNumber)
			{
				C.AccountBalance += Amount;
				SaveClientsDataToFile(ClientsFileName, vClinets);
				cout << "\n\nDone Successfully. New balance is: " << C.AccountBalance;
				//system("pause>0");
				return true;
			}
		}
		return false;
	}
}

short GetQuickWithDrawAmount(short QuickWithDrawOption)
{
	switch (QuickWithDrawOption)
	{
	case 1:
		return 20;
	case 2:
		return 50;
	case 3:
		return 100;
	case 4:
		return 200;
	case 5:
		return 400;
	case 6:
		return 600;
	case 7:
		return 800;
	case 8:
		return 1000;
	default:
		return 0;
	}
}

void PerformQuickWithDrawOption(short QuickWithDrawOption)
{
	if (QuickWithDrawOption == 9)
	{
		return;
	}

	short WithDrawBalance = GetQuickWithDrawAmount(QuickWithDrawOption);

	if (WithDrawBalance > CurrentClient.AccountBalance)
	{
		cout << "\nThe Amount exceeds your balance,\nMake another WithDraw !\n";
		cout << "Press anykey to contiune...";
		system("pause>0");
		ShowQuickWithDrawScreen();
		return;
	}

	vector <sClient> vClinets = LoadClientsDataFromFile(ClientsFileName);
	DepositBalanceToClinetByAccountNumber(CurrentClient.AccountNumber, WithDrawBalance * -1, vClinets);
	CurrentClient.AccountBalance -= WithDrawBalance;
	cout << "\nPress Any key to Go Back...";
	system("pause>0");


}

void ShowQuickWithDrawScreen()
{
	system("cls");
	cout << "===========================================\n";
	cout << "\t\tQucik Withdraw\n";
	cout << "===========================================\n";
	cout << "\t[1] 20\t\t[2] 50\n";
	cout << "\t[3] 100\t\t[4] 200\n";
	cout << "\t[5] 400\t\t[6] 600\n";
	cout << "\t[7] 800\t\t[8] 1000\n";
	cout << "\t[9] Exit\n";
	cout << "===========================================\n";
	cout << "Your Balance is " << CurrentClient.AccountBalance << endl;

	PerformQuickWithDrawOption(ReadQuickWithDrawOption());

}

int ReadWithDrawAmount()
{
	int Amount = 0;
	cout << "Enter WithDraw Amount Must be Multiple of 5's ? ";
	cin >> Amount;

	while (Amount % 5 != 0)
	{
		cout << "\nEnter Another Amount ? ";
		cin >> Amount;
	}

	return Amount;
}

void PerfromNormalWithdrawOption()
{
	int WithDrawBalance = ReadWithDrawAmount();
	if (WithDrawBalance > CurrentClient.AccountBalance)
	{
		cout << "\nThe Amount exceeds your balance,\nEnter Another Amount.\n";
		cout << "Press Anykey to continue...";
		system("pause>0");
		ShowNormalWithDrawScreen();
		return;
	}

	vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
	DepositBalanceToClinetByAccountNumber(CurrentClient.AccountNumber, WithDrawBalance * -1, vClients);
	CurrentClient.AccountBalance -= WithDrawBalance;

	cout << "\nPress Any key to Go Back...";
	system("pause>0");

}

void ShowNormalWithDrawScreen()
{
	system("cls");
	cout << "===========================================\n";
	cout << "\tNormal Withdraw Screen\n";
	cout << "===========================================\n";
	cout << "Your Balance is : " << CurrentClient.AccountBalance << endl;
	PerfromNormalWithdrawOption();
}

int ReadDepositAmount()
{
	int Amount = 0;
	do
	{
		cout << "Enter Deposit Amount (Positive Amount) ? ";
		cin >> Amount;

	} while (Amount < 0);

	return Amount;
}

void PerformDepositOption()
{
	int DepositAmount = ReadDepositAmount();
	vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
	DepositBalanceToClinetByAccountNumber(CurrentClient.AccountNumber, DepositAmount, vClients);
	CurrentClient.AccountBalance += DepositAmount;
}

void ShowDepositScreen()
{
	system("cls");
	cout << "===========================================\n";
	cout << "\t\tDeposit Screen\n";
	cout << "===========================================\n";
	PerformDepositOption();

}

void ShowCheckBalanceScreen()
{
	system("cls");
	cout << "===========================================\n";
	cout << "\tCheck Balance Screen\n";
	cout << "===========================================\n";
	cout << "Your Balance is : " << CurrentClient.AccountBalance << endl;

	cout << "\nPress Any Key to Go Back...";
	system("pause>0");
}

void PerformMainMenueOption(enMainMenueOptions MainMenueOptions)
{
	switch (MainMenueOptions)
	{
	case enMainMenueOptions::enQuickWithdraw:
	{
		system("cls");
		ShowQuickWithDrawScreen();
		GoBackToMainMenue();
		break;
	}

	case enMainMenueOptions::enNormalWithDraw:
	{
		system("cls");
		ShowNormalWithDrawScreen();
		GoBackToMainMenue();
		break;
	}

	case enMainMenueOptions::enDeposit:
	{
		system("cls");
		ShowDepositScreen();
		GoBackToMainMenue();
		break;
	}

	case enMainMenueOptions::enCheckBalance:
	{
		system("cls");
		ShowCheckBalanceScreen();
		GoBackToMainMenue();
		break;
	}

	case enMainMenueOptions::enExit:
	{
		system("cls");
		Login();
		break;
	}

	}
}

void ShowMainMenue()
{
	system("cls");
	cout << "===========================================\n";
	cout << "\t\tATM Main Menue Screen\n";
	cout << "===========================================\n";
	cout << "\t[1] Quick Withdraw.\n";
	cout << "\t[2] Normal Withdraw.\n";
	cout << "\t[3] Deposit\n";
	cout << "\t[4] Check Balance.\n";
	cout << "\t[5] Logout.\n";
	cout << "===========================================\n";

	PerformMainMenueOption((enMainMenueOptions)ReadMainMenueOption()); 

}

bool LoadClientInfo(string AccountNumber, string PinCode)
{
	if (FindClientByAccountNumberAndPinCode(AccountNumber, PinCode, CurrentClient))
		return true;
	else
		return false;
}

void Login()
{
	bool LoginFaild = false;
	string AccountNumber, Pincode;

	do
	{
		system("cls");
		cout << "-------------------------------------\n";
		cout << "\tLogin Screen\n";
		cout << "-------------------------------------\n";

		if (LoginFaild)
		{
			cout << "Ivalid Account Number OR PIN Code,\nTry Again\n\n";
		}
		cout << "Enter Account Number ? ";
		cin >> AccountNumber;

		cout << "Enter PIN Code ? ";
		cin >> Pincode;

		LoginFaild = !LoadClientInfo(AccountNumber, Pincode);

	} while (LoginFaild);

	ShowMainMenue();
}

int main()
{
	Login();

	system("pause>0");
	return 0;
}