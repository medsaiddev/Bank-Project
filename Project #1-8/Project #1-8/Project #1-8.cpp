#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <fstream>

using namespace std;
//use
const string ClientsFileName = "Clients.txt";

const string UsersFileName = "Users.txt";
//use
enum enMenue { eShowClients = 1, eAddClient = 2, eDeleteClient = 3, eUpdateClient = 4, eFindClient = 5, eTransactions = 6, eManageUsers = 7, eLogout = 8 };
//use
enum enTransactions { eDeposit = 1, eWithdraw = 2, eTotalBalance = 3, eMainMenue = 4 };
//use
enum enManageUsers { eListUsers = 1, eAddUser = 2, eDeleteUser = 3, eUpdateUser = 4, eFindUser = 5, eMainMenueScreen = 6 };
//use
enum enMainMenuePermissions { pAll = -1, pListeClients = 1, pAddNewClient = 2, pDeleteClient = 4, pUpdateClient = 8, pFindClient = 16, pTransactions = 32, pManageUsers = 64 };
//use
void ShowMainMenue();
//use
void Login();
//use
void ShowManageUsersMenue();
void ShowTransactionsScreen();
//use
struct sClient
{
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance;
    bool MarkForDelete = false;
};

struct sUser
{
    string UserName;
    string Password;
    int Permissions;
    bool MarkForDelete = false;
};

sUser CurrentUser;

void ShowAccessDeniedMessage()
{
    cout << "\n------------------------------------\n";
    cout << "Access Denied, \nYou dont Have Permission To Do this,\nPlease Conact Your Admin.";   
    cout << "\n------------------------------------\n";
}
//use
bool CheckAccessPermission(enMainMenuePermissions Permission)
{
    if (Permission == pAll)
        return true;
    if ((CurrentUser.Permissions & Permission) == Permission)
        return true;
    else
        return false;
}
//use
vector <string> SplitString(string S1, string delim)
{
    vector <string> vString;
    short pos = 0;
    string sWord = "";
    while ((pos = S1.find(delim)) != std::string::npos)
    {
        sWord = S1.substr(0, pos);
        if (sWord != "")
        {
            vString.push_back(sWord);
        }
        S1.erase(0, pos + delim.length());
    }
    if (S1 != "")
        vString.push_back(S1);
    return vString;
}
//use
string ReadClientAccountNumber()
{
    string AccountNumber = "";
    cout << "\nPlease Enter Account Number? ";
    cin >> AccountNumber;
    return AccountNumber;
}
//use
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
//use
sClient ConvertLineToRecord(string Line, string Seperator = "#//#")
{
    vector <string> vRecord;
    vRecord = SplitString(Line, Seperator);

    sClient Client;

    Client.AccountNumber = vRecord[0];
    Client.PinCode = vRecord[1];
    Client.Name = vRecord[2];
    Client.Phone = vRecord[3];
    Client.AccountBalance = stod(vRecord[4]);

    return Client;
}
//use
vector <sClient> LoadClientsDataFromFile(string FileName)
{
    vector <sClient> vClients;
    fstream MyFile;
    MyFile.open(ClientsFileName, ios::in);
    if (MyFile.is_open())
    {
        string Line = "";
        sClient Client;
        while (getline(MyFile, Line))
        {
            Client = ConvertLineToRecord(Line);
            vClients.push_back(Client);
        }

        MyFile.close();
    }
    return vClients;
}
//use
void AddDataLineToFile(string FileName, string strDataLine)
{
    fstream MyFile;

    MyFile.open(FileName, ios::out | ios::app);

    if (MyFile.is_open())
    {
        MyFile << strDataLine << endl;
        MyFile.close();
    }
}
//use
vector <sClient> SaveClientsDataToFile(string FileName, vector <sClient>& vClient)
{
    fstream MyFile;

    MyFile.open(FileName, ios::out);

    string DataLine = "";

    if (MyFile.is_open())
    {
        for (sClient& c : vClient)
        {
            if (c.MarkForDelete == false)
                MyFile << ConvertRecordToLine(c) << endl;
        }
        MyFile.close();
    }
    return vClient;
}
//use
bool ClientExistByAccountNumber(string AccountNumber, string FileName)
{
    fstream MyFile;
    string Line = "";
    sClient Client;
    MyFile.open(FileName, ios::in);
    if (MyFile.is_open())
    {
        while (getline(MyFile, Line))
        {
            Client = ConvertLineToRecord(Line);
            if (Client.AccountNumber == AccountNumber)
            {
                MyFile.close();
                return true;
            }
        }
    }
    MyFile.close();
    return false;
}
//use
sClient ReadNewClient()
{
    vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);

    sClient Client;


    cout << "\nEnter Account Number? ";
    getline(cin >> ws, Client.AccountNumber);

    while (ClientExistByAccountNumber(Client.AccountNumber, ClientsFileName))
    {
        cout << "\nClient With [" << Client.AccountNumber << "] already exists, Enter another Account Number ";
        getline(cin >> ws, Client.AccountNumber);
    }
    cout << "\nEnter PinCode ? ";
    getline(cin, Client.PinCode);
    cout << "\nEnter Name ? ";
    getline(cin, Client.Name);
    cout << "\nEnter Phone ? ";
    getline(cin, Client.Phone);
    cout << "\nEnter AccountBalance ? ";
    cin >> Client.AccountBalance;

    return Client;
}
//use
void AddNewClient()
{
    sClient Client;
    Client = ReadNewClient();
    AddDataLineToFile(ClientsFileName, ConvertRecordToLine(Client));
}
//use
void AddNewClients()
{
    sClient Client;
    char AddMore = 'n';

    cout << "Adding New Client:\n\n";
    do
    {
        AddNewClient();

        cout << "\nClient Added successfully, do you want to Add More clients? Y/N? ";
        cin >> AddMore;

    } while (toupper(AddMore) == 'Y');

}
//use
void GoBackToMainMenue()
{
    cout << "\n\nPress any key to go back to Menue...";
    system("pause>0");
    ShowMainMenue();
}
//use
void GoBackToTransactionsMenue()
{
    cout << "\n\nPress any key to go back to Transactions Menue...";
    system("pause>0");
    ShowTransactionsScreen();
}
//use
void AddNewClientsScreen()
{
    if (!CheckAccessPermission(pAddNewClient))
    {
        ShowAccessDeniedMessage();
        return;
    }

    cout << "---------------------------------------------\n";
    cout << "           Add New Clients Screen\n";
    cout << "---------------------------------------------\n";

    AddNewClients();
}
//use
void PrintClientCard(sClient Client)
{
    cout << "\n\nThe Following are the client details :\n\n";
    cout << "----------------------------------------\n";
    cout << "Account Number  : " << Client.AccountNumber << endl;
    cout << "Pin Code        : " << Client.PinCode << endl;
    cout << "Name            : " << Client.Name << endl;
    cout << "Phone           : " << Client.Phone << endl;
    cout << "Account Balance : " << Client.AccountBalance << endl;
    cout << "----------------------------------------";
}
//usea
bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector <sClient>& vClient)
{
    for (sClient& c : vClient)
    {
        if (c.AccountNumber == AccountNumber)
        {
            c.MarkForDelete = true;
            return true;
        }
    }
    return false;
}
//use
sClient ChangeClientRecord(string AccountNumber)
{
    sClient Client;

    Client.AccountNumber = AccountNumber;

    cout << "\n\nPin Code        : ";
    getline(cin >> ws, Client.PinCode);

    cout << "Name            : ";
    getline(cin, Client.Name);

    cout << "Phone           : ";
    getline(cin, Client.Phone);

    cout << "Account Balance : ";
    cin >> Client.AccountBalance;

    return Client;
}
//use
bool FindClientByAccountNumber(string AccountNumber, vector <sClient>& vClient, sClient& Client)
{

    for (sClient& c : vClient)
    {
        if (c.AccountNumber == AccountNumber)
        {
            Client = c;
            return true;
        }
    }
    return false;
}
//use
bool DeleteClientByAccountNumber(string AccountNumber, vector <sClient>& vClient)
{
    sClient Client;
    char Answer = 'n';

    if (FindClientByAccountNumber(AccountNumber, vClient, Client))
    {
        PrintClientCard(Client);

        cout << "\n\nAre you sure you want delete this client ? Y/N ";
        cin >> Answer;
        if (toupper(Answer) == 'Y')
        {
            MarkClientForDeleteByAccountNumber(AccountNumber, vClient);
            SaveClientsDataToFile(ClientsFileName, vClient);

            // refresh vector data
            vClient = LoadClientsDataFromFile(ClientsFileName);

            cout << "\n\nClient Deleted Successfully.";
            return true;
        }
        return false;
    }
    else
    {
        cout << "\n\nClient With Account Number (" << AccountNumber << ") Not Found!\n";
        return false;
    }
}
//use
void ShowDeleteClientScreen()
{
    if (!CheckAccessPermission(pDeleteClient))
    {
        ShowAccessDeniedMessage();
        return;
    }

    cout << "---------------------------------------------\n";
    cout << "            Delete Client Screen\n";
    cout << "---------------------------------------------\n";

    vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    string AccountNumber = ReadClientAccountNumber();
    DeleteClientByAccountNumber(AccountNumber, vClients);
}
//use
bool UpdateClientByAccountNumber(string AccountNumber, vector <sClient>& vClient)
{
    sClient Client;
    char Answer = 'n';

    if (FindClientByAccountNumber(AccountNumber, vClient, Client))
    {
        PrintClientCard(Client);

        cout << "\n\nAre you sure you want to update this client ? ";
        cin >> Answer;
        if (toupper(Answer) == 'Y')
        {
            for (sClient& c : vClient)
            {
                if (c.AccountNumber == AccountNumber)
                {
                    c = ChangeClientRecord(AccountNumber);
                    break;
                }
            }

            SaveClientsDataToFile(ClientsFileName, vClient);

            cout << "\n\nClient updated Successfully.";
            return true;
        }
        return false;
    }
    else
    {
        cout << "\n\nClient With Account Number (" << AccountNumber << ") Not Found!\n";
        return false;
    }
}
//use
void SowUpdateClientScreen()
{
    if (!CheckAccessPermission(pUpdateClient))
    {
        ShowAccessDeniedMessage();
        return;
    }

    cout << "---------------------------------------------\n";
    cout << "         Update Client Info Screen\n";
    cout << "---------------------------------------------\n";

    vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    string AccountNumber = ReadClientAccountNumber();
    UpdateClientByAccountNumber(AccountNumber, vClients);

}
//use
bool FindClient(string AccountNumber, vector <sClient>& vClient)
{
    sClient Client;
    if (FindClientByAccountNumber(AccountNumber, vClient, Client))
    {
        PrintClientCard(Client);
        return true;
    }
    else
    {
        cout << "\n\nClient With Account Number (" << AccountNumber << ") Not Found!\n";
        return false;
    }
}
//use
void ShowFindClientScreen()
{
    if (!CheckAccessPermission(pFindClient))
    {
        ShowAccessDeniedMessage();
        return;
    }


    cout << "---------------------------------------------\n";
    cout << "            Find Client Screen\n";
    cout << "---------------------------------------------\n";

    vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    string AccountNumber = ReadClientAccountNumber();
    FindClient(AccountNumber, vClients);
}
//use
void PrintClientRecord(sClient vClients)
{
    cout << "| " << left << setw(15) << vClients.AccountNumber;
    cout << "| " << left << setw(10) << vClients.PinCode;
    cout << "| " << left << setw(40) << vClients.Name;
    cout << "| " << left << setw(12) << vClients.Phone;
    cout << "| " << left << setw(12) << vClients.AccountBalance << endl;
}
//use
void ShowAllClientsScreen()
{
    if (!CheckAccessPermission(pListeClients))
    {
        ShowAccessDeniedMessage();
        return;
    }

    vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);

    cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s)." << endl;
    cout << "---------------------------------------------------------------------";
    cout << "---------------------------" << endl;
    cout << "| " << left << setw(15) << "Account Number";
    cout << "| " << left << setw(10) << "Pin Code";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Phone";
    cout << "| " << left << setw(12) << "Balance" << endl;
    cout << "---------------------------------------------------------------------";
    cout << "---------------------------" << endl;
    for (sClient& Client : vClients)
        PrintClientRecord(Client);
    cout << "---------------------------------------------------------------------";
    cout << "---------------------------" << endl;
}
//use
short ReadMainMenueOption()
{
    short Option = 0;
    cout << "Choose What do you want to do? [1 To 8]? ";
    cin >> Option;
    return Option;
}
//use
bool DepositBalanceToClientByAccountnumber(int DepositAmount, string AccountNumber, vector <sClient>& vClient)
{

    char Answer = 'n';

    cout << "\n\nare you sure you want perform this Transactions? y/n? ";
    cin >> Answer;
    if (toupper(Answer) == 'Y')
    {
        for (sClient& c : vClient)
        {
            if (c.AccountNumber == AccountNumber)
            {
                c.AccountBalance += DepositAmount;
                SaveClientsDataToFile(ClientsFileName, vClient);
                cout << "\n\nDone Successfully, New Balance = " << c.AccountBalance << endl;
                return true;
            }
        }
        return false;
    }
}
//use
void ShowDepositScreen()
{
    cout << "---------------------------------------------\n";
    cout << "              Deposit Screen\n";
    cout << "---------------------------------------------\n";

    vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    sClient Client;
    string AccountNumber = "";
    AccountNumber = ReadClientAccountNumber();

    while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
    {
        cout << "\nClient With [" << AccountNumber << "] does not exist." << endl;
        AccountNumber = ReadClientAccountNumber();
    }

    PrintClientCard(Client);

    int DepositAmount = 0;
    cout << "\n\nPlease Enter Deposit amount? ";
    cin >> DepositAmount;

    DepositBalanceToClientByAccountnumber(DepositAmount, AccountNumber, vClients);
}
//use
void PrintClientBalanceData(sClient Client)
{
    cout << "| " << left << setw(25) << Client.AccountNumber;
    cout << "| " << left << setw(40) << Client.Name;
    cout << "| " << left << setw(24) << Client.AccountBalance << endl;
}
//use
void ShowTotalBalanceScreen()
{
    vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    int TotalBalances = 0;

    cout << "\n\t\t\t\t\tBalances List (" << vClients.size() << ") Client(s)." << endl;
    cout << "---------------------------------------------------------------------";
    cout << "---------------------------" << endl;
    cout << "| " << left << setw(25) << "Account Number";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(24) << "Balance" << endl;
    cout << "---------------------------------------------------------------------";
    cout << "---------------------------" << endl;

    for (sClient& Client : vClients)
    {
        PrintClientBalanceData(Client);
        TotalBalances += Client.AccountBalance;
    }

    cout << "---------------------------------------------------------------------";
    cout << "---------------------------" << endl;
    cout << "\n\t\t\t\t\tTotal Balances = " << TotalBalances << endl;
}
//use
void ShowWithdrawScreen()
{
    cout << "---------------------------------------------\n";
    cout << "              Withdraw Screen\n";
    cout << "---------------------------------------------\n";

    vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    string AccountNumber = "";
    sClient Client;
    AccountNumber = ReadClientAccountNumber();

    while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
    {
        cout << "\nClient With [" << AccountNumber << "] does not exist." << endl;
        AccountNumber = ReadClientAccountNumber();
    }

    PrintClientCard(Client);

    int WithdrawAmount = 0;
    cout << "\n\nPlease Enter WithdrawAmount amount? ";
    cin >> WithdrawAmount;

    while (WithdrawAmount > Client.AccountBalance)
    {
        cout << "\nAmount Exceeds the Balance, you can withdraw up to : " << Client.AccountBalance << endl;
        cout << "Please Enter another Amount? ";
        cin >> WithdrawAmount;
    }

    DepositBalanceToClientByAccountnumber(WithdrawAmount * -1, AccountNumber, vClients);
}
//use
short ReadTransactionsMenueOption()
{
    short Option = 0;
    cout << "Choose What do you want to do? [1 To 4]? ";
    cin >> Option;
    return Option;
}
//use
void PerformTransactionsMenueOption(enTransactions TransactionsMenueOption)
{
    switch (TransactionsMenueOption)
    {
    case enTransactions::eDeposit:
    {
        system("cls");
        ShowDepositScreen();
        GoBackToTransactionsMenue();
        break;
    }
    case enTransactions::eWithdraw:
    {
        system("cls");
        ShowWithdrawScreen();
        GoBackToTransactionsMenue();
        break;
    }
    case enTransactions::eTotalBalance:
    {
        system("cls");
        ShowTotalBalanceScreen();
        GoBackToTransactionsMenue();
        break;
    }
    case enTransactions::eMainMenue:
    {
        ShowMainMenue();
    }
    }
}
//use
void ShowTransactionsScreen()
{
    if (!CheckAccessPermission(pTransactions))
    {
        ShowAccessDeniedMessage();
        return;
    }

    system("cls");
    cout << "\n=============================================\n";
    cout << "          Transactions Menue Screen\n";
    cout << "=============================================\n";
    cout << "            [1] Deposit.\n";
    cout << "            [2] Withdraw.\n";
    cout << "            [3] Total Balance.\n";
    cout << "            [4] Main Menue.\n";
    cout << "=============================================\n";
    PerformTransactionsMenueOption((enTransactions)ReadTransactionsMenueOption());
}
//use
void AccessDenied()
{
    cout << "-------------------------------------" << endl;
    cout << "Access Denied," << endl;
    cout << "You dont Have Permissions To Do this," << endl;
    cout << "Please Contact Your Admin." << endl;
    cout << "-------------------------------------" << endl;
}
//use
void PerformMainMenueOption(enMenue MainMenueOption)
{
    switch (MainMenueOption)
    {
    case enMenue::eShowClients:
        system("cls");
        ShowAllClientsScreen();
        GoBackToMainMenue();
        break;
    case enMenue::eAddClient:
        system("cls");
        AddNewClientsScreen();
        GoBackToMainMenue();
        break;
    case enMenue::eDeleteClient:
        system("cls");
        ShowDeleteClientScreen();
        GoBackToMainMenue();
        break;
    case enMenue::eUpdateClient:
        system("cls");
        SowUpdateClientScreen();
        GoBackToMainMenue();
        break;
    case enMenue::eFindClient:
        system("cls");
        ShowFindClientScreen();
        GoBackToMainMenue();
        break;
    case enMenue::eTransactions:
        system("cls");
        ShowTransactionsScreen();
        break;
    case enMenue::eManageUsers:
        system("cls");
        ShowManageUsersMenue();
        break;
    case enMenue::eLogout:
        system("cls");
        //ShowProgrameEnds();
        Login();
        break;
    }
}
//use
void ShowMainMenue()
{
    system("cls");
    cout << "=============================================\n";
    cout << "               Main Menue Screen\n";
    cout << "=============================================\n";
    cout << "            [1] Show Client List.\n";
    cout << "            [2] Add New Client.\n";
    cout << "            [3] Delete Client.\n";
    cout << "            [4] Update Client Info.\n";
    cout << "            [5] Find Client.\n";
    cout << "            [6] Transactions.\n";
    cout << "            [7] Manage Users.\n";
    cout << "            [8] Logout.\n";
    cout << "=============================================\n";
    PerformMainMenueOption((enMenue)ReadMainMenueOption());
}







///////////----------------------------------------------------------------------------------------






int ReadPermissionsToSet();

sUser ConvertLineToUserRecord(string Line, string Seperator = "#//#")
{
    vector <string> vRecord;
    vRecord = SplitString(Line, Seperator);

    sUser User;

    User.UserName = vRecord[0];
    User.Password = vRecord[1];
    User.Permissions = stoi(vRecord[2]);

    return User;
}

vector <sUser> LoadUsersDataFromFile(string FileName)
{
    vector <sUser> vUsers;
    fstream MyFile;
    MyFile.open(FileName, ios::in);
    if (MyFile.is_open())
    {
        string Line = "";
        sUser User;
        while (getline(MyFile, Line))
        {
            User = ConvertLineToUserRecord(Line);
            vUsers.push_back(User);
        }

        MyFile.close();
    }
    return vUsers;
}

void GoBackToManageUsersMenue()
{
    cout << "\n\nPress any key to go back to Manage Users Menue...";
    system("pause>0");
    ShowManageUsersMenue();
}

string ConvertUserRecordToLine(sUser User, string Seperator = "#//#")
{
    string stUserRecord = "";

    stUserRecord += User.UserName + Seperator;
    stUserRecord += User.Password + Seperator;
    stUserRecord += to_string(User.Permissions);

    return stUserRecord;
}

vector <sUser> SaveUsersDataToFile(string FileName, vector <sUser>& vUsers)
{
    fstream MyFile;

    MyFile.open(FileName, ios::out);

    string DataLine = "";

    if (MyFile.is_open())
    {
        for (sUser& c : vUsers)
        {
            if (c.MarkForDelete == false)
                MyFile << ConvertUserRecordToLine(c) << endl;
        }
        MyFile.close();
    }
    return vUsers;
}

void PrintUserCard(sUser User)
{
    cout << "\n\nThe Following are the User details :\n\n";
    cout << "----------------------------------------\n";
    cout << "Username    : " << User.UserName << endl;
    cout << "Password    : " << User.Password << endl;
    cout << "Permissions : " << User.Permissions << endl;
    cout << "----------------------------------------";
}

bool FindUserByUserName(string UserName, vector <sUser>& vUsers, sUser& User)
{

    for (sUser& c : vUsers)
    {
        if (c.UserName == UserName)
        {
            User = c;
            return true;
        }
    }
    return false;
}

string ReadUserUserName()
{
    string UserName = "";
    cout << "\nPlease Enter Username? ";
    cin >> UserName;
    return UserName;
}








bool FindUser(string UserName, vector <sUser>& vUsers)
{
    sUser User;
    if (FindUserByUserName(UserName, vUsers, User))
    {
        PrintUserCard(User);
        return true;
    }
    else
    {
        cout << "\n\nUser With Usename (" << UserName << ") Not Found!\n";
        return false;
    }
}

void ShowFindUserScreen()
{

    cout << "---------------------------------------------\n";
    cout << "            Find User Screen\n";
    cout << "---------------------------------------------\n";

    vector <sUser> vUsers = LoadUsersDataFromFile(UsersFileName);
    string UserName = ReadUserUserName();
    FindUser(UserName, vUsers);
}








sUser ChangeUserRecord(string UserName)
{
    sUser User;

    User.UserName = UserName;

    cout << "\n\nEnter Password? ";
    cin >> User.Password;

    User.Permissions = ReadPermissionsToSet();

    return User;
}

bool UpdateUserByUserName(string UserName, vector <sUser>& vUsers)
{
    sUser User;
    char Answer = 'n';

    if (FindUserByUserName(UserName, vUsers, User))
    {
        PrintUserCard(User);

        cout << "\n\nAre you sure you want to update this User ? ";
        cin >> Answer;
        if (toupper(Answer) == 'Y')
        {
            for (sUser& c : vUsers)
            {
                if (c.UserName == UserName)
                {
                    c = ChangeUserRecord(UserName);
                    break;
                }
            }

            SaveUsersDataToFile(UsersFileName, vUsers);

            cout << "\n\nUser updated Successfully.";
            return true;
        }
        return false;
    }
    else
    {
        cout << "\n\nUser With Username (" << UserName << ") Not Found!\n";
        return false;
    }
}

void ShowUpdateUserScreen()
{

    cout << "---------------------------------------------\n";
    cout << "         Update User Info Screen\n";
    cout << "---------------------------------------------\n";

    vector <sUser> vUsers = LoadUsersDataFromFile(UsersFileName);
    string UserName = ReadUserUserName();
    UpdateUserByUserName(UserName, vUsers);

}






bool MarkUserForDeleteByUserName(string UserName, vector <sUser>& vUsers)
{
    for (sUser& c : vUsers)
    {
        if (c.UserName == UserName)
        {
            c.MarkForDelete = true;
            return true;
        }
    }
    return false;
}

bool DeleteUserByUserName(string UserName, vector <sUser>& vUsers)
{
    sUser User;
    char Answer = 'n';

    if (FindUserByUserName(UserName, vUsers, User))
    {
        PrintUserCard(User);

        cout << "\n\nAre you sure you want delete this User ? Y/N ";
        cin >> Answer;
        if (toupper(Answer) == 'Y')
        {
            MarkUserForDeleteByUserName(UserName, vUsers);
            SaveUsersDataToFile(UsersFileName, vUsers);

            // refresh vector data
            vUsers = LoadUsersDataFromFile(UsersFileName);

            cout << "\n\nUser Deleted Successfully.";
            return true;
        }
        return false;
    }
    else
    {
        cout << "\n\nUser With Username (" << UserName << ") Not Found!\n";
        return false;
    }
}

void ShowDeleteUserScreen()
{

    cout << "---------------------------------------------\n";
    cout << "            Delete User Screen\n";
    cout << "---------------------------------------------\n";

    vector <sUser> vUsers = LoadUsersDataFromFile(UsersFileName);
    string UserName = ReadUserUserName();
    DeleteUserByUserName(UserName, vUsers);
}








int ReadPermissionsToSet()
{

    char Answer = 'n';

    int Permissions = 0;

    cout << "Do you want to give full access? y/n? ";
    cin >> Answer;

    if (toupper(Answer) == 'Y')
    {
        return -1;
    }
     cout << "\nDo you want to give access to :\n";

     cout << "\nShow Client List? y/n? ";
     cin >> Answer;

     if (toupper(Answer) == 'Y')
     {
         Permissions += enMainMenuePermissions::pListeClients;
     }

     cout << "\nAdd New Client? y/n? ";
     cin >> Answer;

     if (toupper(Answer) == 'Y')
     {
         Permissions += enMainMenuePermissions::pAddNewClient;
     }

     cout << "\nDelete Client? y/n? ";
     cin >> Answer;

     if (toupper(Answer) == 'Y')
     {
         Permissions += enMainMenuePermissions::pDeleteClient;
     }

     cout << "\nUpdate Client? y/n? ";
     cin >> Answer;

     if (toupper(Answer) == 'Y')
     {
         Permissions += enMainMenuePermissions::pUpdateClient;
     }

     cout << "\nFind Client? y/n? ";
     cin >> Answer;

     if (toupper(Answer) == 'Y')
     {
         Permissions += enMainMenuePermissions::pFindClient;
     }

     cout << "\nTransactions? y/n? ";
     cin >> Answer;

     if (toupper(Answer) == 'Y')
     {
         Permissions += enMainMenuePermissions::pTransactions;
     }

     cout << "\nManage Users? y/n? ";
     cin >> Answer;

     if (toupper(Answer) == 'Y')
     {
         Permissions += enMainMenuePermissions::pManageUsers;
     }

    return Permissions;
}

bool UserExistByUserName(string UserName, string FileName)
{
    fstream MyFile;
    string Line = "";
    sUser User;
    MyFile.open(FileName, ios::in);
    if (MyFile.is_open())
    {
        while (getline(MyFile, Line))
        {
            User = ConvertLineToUserRecord(Line);
            if (User.UserName == UserName)
            {
                MyFile.close();
                return true;
            }
        }
    }
    MyFile.close();
    return false;
}

sUser ReadNewUser()
{
    sUser User;

    cout << "Enter Username? ";
    getline(cin >> ws, User.UserName);

    while (UserExistByUserName(User.UserName, UsersFileName))
    {
        cout << "\nUser With [" << User.UserName << "] already exists, Enter another Username ";
        getline(cin >> ws, User.UserName);
    }

    cout << "Enter Password? ";
    getline(cin , User.Password);

    User.Permissions = ReadPermissionsToSet();

    return User;
}

void AddNewUser()
{
    sUser User;
    User = ReadNewUser();
    AddDataLineToFile(UsersFileName, ConvertUserRecordToLine(User));
}

void AddNewUsers()
{

    char AddMore = 'n';

    cout << "Adding New User:\n\n";
    do
    {
        AddNewUser();

        cout << "\nUser Added successfully, do you want to Add More Users? Y/N? ";
        cin >> AddMore;

    } while (toupper(AddMore) == 'Y');
}

void AddNewUsersScreen()
{
    cout << "---------------------------------------------\n";
    cout << "           Add New User Screen\n";
    cout << "---------------------------------------------\n";

    AddNewUsers();
}



void PrintUserRecord(sUser User)
{
    cout << "| " << left << setw(25) << User.UserName;
    cout << "| " << left << setw(10) << User.Password;
    cout << "| " << left << setw(40) << User.Permissions << endl;
}

void ShowListUsersScreen()
{
    vector <sUser> vUsers = LoadUsersDataFromFile(UsersFileName);

    cout << "\n\t\t\t\t\tClient List (" << vUsers.size() << ") Client(s)." << endl;
    cout << "---------------------------------------------------------------------";
    cout << "---------------------------" << endl;
    cout << "| " << left << setw(15) << "User Name";
    cout << "| " << left << setw(10) << "PassWord";
    cout << "| " << left << setw(40) << "Permissions" << endl;
    cout << "---------------------------------------------------------------------";
    cout << "---------------------------" << endl;

    if (vUsers.size() == 0)
    {
        cout << "\t\t\tNo Users Available In The System!";
    }
    else
    {
        for (sUser& User : vUsers)
            PrintUserRecord(User);
        cout << "---------------------------------------------------------------------";
        cout << "---------------------------" << endl;
    }
    
}



//use
short ReadManageUsersMenueOption()
{
    short Option = 0;
    cout << "Choose What do you want to do? [1 To 6]? ";
    cin >> Option;
    return Option;
}
//use
void PerformManageUsersMenueOption(enManageUsers ManageUsersMenueOption)
{
    switch (ManageUsersMenueOption)
    {
    case enManageUsers::eListUsers:
    {
        system("cls");
        ShowListUsersScreen();
        GoBackToManageUsersMenue();
        break;
    }
    case enManageUsers::eAddUser:
    {
        system("cls");
        AddNewUsersScreen();
        GoBackToManageUsersMenue();
        break;
    }
    case enManageUsers::eDeleteUser:
    {
        system("cls");
        ShowDeleteUserScreen();
        GoBackToManageUsersMenue();
        break;
    }
    case enManageUsers::eUpdateUser:
    {
        system("cls");
        ShowUpdateUserScreen();
        GoBackToManageUsersMenue();
        break;
    }
    case enManageUsers::eFindUser:
    {
        system("cls");
        ShowFindUserScreen();
        GoBackToManageUsersMenue();
        break;
    }
    case enManageUsers::eMainMenueScreen:
    {
        system("cls");
        ShowMainMenue();
        break;
    }
    }
}
//use
void ShowManageUsersMenue()
{
    if (!CheckAccessPermission(pManageUsers))
    {
        ShowAccessDeniedMessage();
        return;
    }

    system("cls");
    cout << "=============================================\n";
    cout << "           Manage Users Menue Screen\n";
    cout << "=============================================\n";
    cout << "            [1] List Users.\n";
    cout << "            [2] Add New User.\n";
    cout << "            [3] Delete User.\n";
    cout << "            [4] Update User.\n";
    cout << "            [5] Find User.\n";
    cout << "            [6] Main Menue.\n";
    cout << "=============================================\n";
    PerformManageUsersMenueOption((enManageUsers)ReadManageUsersMenueOption());
}



bool FindUserByUsernameAndPassWord(string Username, string PassWord, sUser& User)
{
    vector <sUser> vUsers = LoadUsersDataFromFile(UsersFileName);

    for (sUser& c : vUsers)
    {
        if (c.UserName == Username && c.Password == PassWord)
        {
            User = c;
            return true;
        }
    }
    return false;
}

bool LoadUserInfo(string UserName, string PassWord)
{
    if (FindUserByUsernameAndPassWord(UserName, PassWord, CurrentUser))
    {
        return true;
    }
    else
    {
        return false;
    }
}

void Login()
{
    
    bool LoginFail = false;

    string UserName = "", Password = "";

    do
    {
        cout << "\n=============================================\n";
        cout << "             Login Screen\n";
        cout << "=============================================\n";

        if (LoginFail)
        {
            cout << "Invalid UserName/PassWord!" << endl;
        }

        cout << "Enter Username? ";
        cin >> UserName;
        cout << "Enter Username? ";
        cin >> Password;

        LoginFail = !LoadUserInfo(UserName, Password);

    } while (LoginFail);

    ShowMainMenue();
}

int main()
{
    Login();
    system("pause>0");
}
