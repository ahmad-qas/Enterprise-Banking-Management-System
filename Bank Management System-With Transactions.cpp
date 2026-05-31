#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include<iomanip>
#include <cmath>

using namespace std;

string const FileName = "BankRecords.txt";

string const UsersData = "UsersFile.txt";


void StartProgm();
bool DeleteUser();
void FindTheUser();
bool UpdateTheUser();
void AddUsers();

enum enUserChoices { Show = 1, Add = 2, Delete = 4, Update = 8, Find = 16, Transaction = 32, ManageUsers = 64,
    Logout=128
};

enum enTransaction { Deposit = 1, Withdraw = 2, TotalBalances = 3, BackToMainMenu = 4 };


enum enManageUsers { enListUsers = 1, enAddUser = 2, enDeleteUser = 3, enUpdateUser=4, enFindUser=5, enMainMenue = 6 };


// Client Structure
struct stClient
{
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double Balance;
    bool MarkToDelete = false;
};


struct stUser
{
    string UserName;
    string password;
    int permission = 0;
    bool MarkForDelete = false;
};

void PerfomrMainMenueAction(enUserChoices answer, stUser User);

void PerfomrManageUsersScreen(enManageUsers answer, stUser User);

void ShowUsersList();
void ManageUsersOperations(stUser User);



enUserChoices ReadUserChoice()
{
    int answer;
    cout << "Choose what do you want to do? [1 to 6]? ";
    cin >> answer;
    answer = pow(2,answer-1);
    return (enUserChoices)answer;
}



void PrintFunctionLebel(string lebel)
{
    cout << "\n-------------------------------------------------\n";
    cout << "\t\t" << lebel << endl;
    cout << "-------------------------------------------------\n";
}


void ShowMainScreen()
{
    system("cls");
    cout << "======================================================\n";
    cout << "\t\t\tMain Menue Screen\n";
    cout << "======================================================\n";
    cout << "\t[1] Show Client List.\n";
    cout << "\t[2] Add New Client.\n";
    cout << "\t[3] Delete Client.\n";
    cout << "\t[4] Update Client Info.\n";
    cout << "\t[5] Find Client.\n";
    cout << "\t[6] Transaction.\n";
    cout << "\t[7] Manage Users.\n";
    cout << "\t[8] Logout.\n";
    cout << "======================================================\n";
}
vector<stClient> UploadDataFromFileToVector();


bool CheckIfAccountNumberExists(string SearchAccounNumber)
{
    vector<stClient> AllClients = UploadDataFromFileToVector();
    for (stClient Client : AllClients)
    {
        if (Client.AccountNumber == SearchAccounNumber) return true;
    }
    return false;

}

// read client data
stClient ReadClient()
{
    stClient Client;
    cout << "Enter Account Number  ";
    getline(cin >> ws, Client.AccountNumber);
    while (CheckIfAccountNumberExists(Client.AccountNumber))
    {
        cout << "\nClient with Account Number " << Client.AccountNumber << " already exists!, enter another account Number ";
        getline(cin >> ws, Client.AccountNumber);
    }
    cout << "Enter Pincode  ";
    getline(cin, Client.PinCode);
    cout << "Enter Client Name  ";
    getline(cin, Client.Name);
    cout << "Enter Phone  ";
    getline(cin, Client.Phone);
    cout << "Enter Balance  ";
    cin >> Client.Balance;

    return Client;
}

//Convert the Client Structure to String Line
string ConvertRecordToString(stClient Client, string separator = "#//#")
{
    string ClientasString;
    ClientasString = Client.AccountNumber + separator;
    ClientasString += Client.PinCode + separator;
    ClientasString += Client.Name + separator;
    ClientasString += Client.Phone + separator;
    ClientasString += to_string(Client.Balance);
    return ClientasString;
}

//Add new Client to Bank File
void AddNewClient()
{
    system("cls");
    PrintFunctionLebel("Add Client Screen");
    fstream MyFile;
    string ClientString;
    stClient Client;
    //Read new Client Data
    Client = ReadClient();
    ClientString = ConvertRecordToString(Client);
    MyFile.open(FileName, ios::out | ios::app);
    if (MyFile.is_open())
    {
        MyFile << ClientString << endl;
        MyFile.close();
    }
}


// add new clients
void AddClients()
{
    PrintFunctionLebel("Add Client Screen");
    char answer = 'y';
    do
    {
        AddNewClient();
        cout << "\n\nDo you want to add more clients? ";
        cin >> answer;
    } while (toupper(answer) == 'Y');
}

//k888#//#8888#//#Ahmad Kasem#//#88888888#//#88.000000


vector<string> SplitString(string line, string seperator = "#//#")
{
    int index = 0;
    string word;
    vector<string> SplitedText;
    while ((index = line.find(seperator)) != string::npos)
    {
        word = line.substr(0, index);
        SplitedText.push_back(word);
        line.erase(0, index + seperator.length());
    }
    if (line != "") SplitedText.push_back(line);
    return SplitedText;
}

// function to convert vector to client structure
stClient ConvertVectorToRecord(vector<string> ClientVector)
{
    stClient Client;
    Client.AccountNumber = ClientVector[0];
    Client.PinCode = ClientVector[1];
    Client.Name = ClientVector[2];
    Client.Phone = ClientVector[3];
    Client.Balance = stod(ClientVector[4]);
    return Client;
}

// function which prints Client Record
void PrintClientRecord(stClient Client)
{
    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(15) << left << Client.PinCode;
    cout << "| " << setw(15) << left << Client.Name;
    cout << "| " << setw(15) << left << Client.Phone;
    cout << "| " << setw(15) << left << Client.Balance;
}


void PrintHeaders()
{
    cout << "------------------------------------------------------------------------------------------------" << endl;
    cout << "| " << setw(15) << left << "Account Number";
    cout << "| " << setw(15) << left << "PinCode";
    cout << "| " << setw(15) << left << "Client Name";
    cout << "| " << setw(15) << left << "Phone Number";
    cout << "| " << setw(15) << left << "Account Balance";
    cout << "\n------------------------------------------------------------------------------------------------" << endl;
}



//upload data from file and save them in vector
vector<stClient> UploadDataFromFileToVector()
{
    vector<stClient> AllClients;
    stClient Client;
    vector<string> SplittedText;
    fstream MyFile;
    MyFile.open(FileName, ios::in);
    if (MyFile.is_open())
    {
        string line;
        while (getline(MyFile, line))
        {
            SplittedText = SplitString(line);
            Client = ConvertVectorToRecord(SplittedText);
            AllClients.push_back(Client);
        }
        MyFile.close();
    }
    return AllClients;
}


//print records(client structures) 
void ShowDataOfAllClients()
{
    vector<stClient> AllClients;
    AllClients = UploadDataFromFileToVector();
    cout << "\t\t\tClient List(" << AllClients.size() << ") Client(s)." << endl;
    PrintHeaders();
    for (stClient Client : AllClients)
    {
        PrintClientRecord(Client);
        cout << endl;
    }
    cout << "------------------------------------------------------------------------------------------------" << endl;

}

//print the infos of the client
void PrintClientCard(stClient Client)
{
    cout << "\nThe following are the client details:\n";
    cout << "------------------------------\n";
    cout << "Account Number: " << Client.AccountNumber;
    cout << "\nPin Code: " << Client.PinCode;
    cout << "\nName: " << Client.Name;
    cout << "\nPhone: " << Client.Phone;
    cout << "\nAccount Balance: " << Client.Balance;
    cout << "\n------------------------------\n";
}

//function checks if a client with specific account number exists
bool MarkClientForDelete(vector<stClient>& AllClients, string AccountNumber, stClient& Client)
{
    for (stClient& lClient : AllClients)
    {
        if (lClient.AccountNumber == AccountNumber)
        {
            Client = lClient;
            lClient.MarkToDelete = true;
            return true;
        }
    }
    return false;
}



//function which upload data from vector to file
void UploadDataFromVectorToFile(vector<stClient> AllClients)
{
    string line;
    fstream MyFile;
    MyFile.open(FileName, ios::out);
    if (MyFile.is_open())
    {
        for (stClient Client : AllClients)
        {
            if (Client.MarkToDelete == false)
            {
                line = ConvertRecordToString(Client);
                MyFile << line << endl;
            }
        }
        MyFile.close();
    }
}


bool FindByAccountNumber(vector<stClient> AllClients, string AccountNumber, stClient& Client)
{
    for (stClient lClient : AllClients)
    {
        if (lClient.AccountNumber == AccountNumber)
        {
            Client = lClient;
            return true;
        }
    }
    return false;
}


//find client in bankrecords
void FindClient()
{
    PrintFunctionLebel("Find Client Screen");
    stClient Client;
    vector<stClient> AllClients;
    AllClients = UploadDataFromFileToVector();
    string AccountNumber;
    cout << "Please enter AccountNumber? ";
    cin >> AccountNumber;
    if (FindByAccountNumber(AllClients, AccountNumber, Client))
    {
        PrintClientCard(Client);
    }
    else
    {
        cout << "the client with " << AccountNumber << " does not exist" << endl;
    }
}



//remove client from Bankrecords file
void DeleteClient()
{
    char answer = 'n';
    stClient Client;
    string SearchedAccountNumber;
    vector<stClient> AllClients;
    AllClients = UploadDataFromFileToVector();
    PrintFunctionLebel("Delete Client Screen");
    cout << "\nPlease enter AccountNumber? ";
    cin >> SearchedAccountNumber;
    if (MarkClientForDelete(AllClients, SearchedAccountNumber, Client))
    {
        PrintClientCard(Client);
        cout << "\n\nAre u sure you want to delete this client? y/n ? ";
        cin >> answer;
        if (toupper(answer) == 'Y')
        {
            UploadDataFromVectorToFile(AllClients);
            AllClients = UploadDataFromFileToVector();
            cout << "Client deleted Successfully!";
        }
    }
    else
    {
        cout << "Client with (" << SearchedAccountNumber << ") Account Number is NOT found";
    }
}

//ask for new client infos and assign them to client attributes
void AskNewClientInformation(stClient& Client)
{
    cout << "Enter Pincode ";
    getline(cin >> ws, Client.PinCode);
    cout << "Enter Client Name ";
    getline(cin, Client.Name);
    cout << "Enter Phone ";
    getline(cin, Client.Phone);
    cout << "Enter Balance ";
    cin >> Client.Balance;
}




//check if a client with specific account number
bool CheckIfClientExist(vector<stClient> AllClients, string SearchedAccountNumber, stClient& Client)
{
    for (stClient sClient : AllClients)
    {
        if (sClient.AccountNumber == SearchedAccountNumber)
        {
            Client = sClient;
            return true;
        }
    }
    return false;
}

//changes client information in Bankrecords (but it remains his accountnumber)
void UpdateClient()
{
    PrintFunctionLebel("Update Client Screen");
    char answer = 'n';
    stClient Client;
    vector<stClient> AllClients;
    AllClients = UploadDataFromFileToVector();
    string ToUpdateAccountNumber;
    cout << "\nPlease enter AccountNumber? ";
    cin >> ToUpdateAccountNumber;

    if (CheckIfClientExist(AllClients, ToUpdateAccountNumber, Client))
    {
        PrintClientCard(Client);
        cout << "\n\nAre u sure you want to update this client? y/n ? ";
        cin >> answer;
        if (toupper(answer) == 'Y')
        {
            for (stClient& lClient : AllClients)
            {
                if (lClient.AccountNumber == ToUpdateAccountNumber)
                {
                    AskNewClientInformation(lClient);
                    UploadDataFromVectorToFile(AllClients);
                    cout << "Client updated successfully!\n";
                }
            }
        }
    }
    else
    {
        cout << "Client with (" << ToUpdateAccountNumber << ") Account Number is NOT found";
    }
}

//function which lets the user go back to the main menu (through indirect recursion)
void GoBackToMainMenu(stUser User)
{
    cout << "\n\nPress any key to go back to main menu!...";
    system("pause>0");
    system("cls");
    ShowMainScreen();
    PerfomrMainMenueAction((enUserChoices)ReadUserChoice(), User);
}

//function is used by Deposit and Withdraw Balance to update client balance information
void UpdateClientBalance(string AccountNumber, short IncreaseOrDecreaseBalanceTo)
{
    vector<stClient> AllClients = UploadDataFromFileToVector();
    for (stClient& Client : AllClients)
    {
        if (Client.AccountNumber == AccountNumber)
        {
            Client.Balance += IncreaseOrDecreaseBalanceTo;
            UploadDataFromVectorToFile(AllClients);
            break;
        }
    }
}

//increases the balance of the client
bool DepositBalance()
{
    char answer = 'y';
    short deposit = 0;
    stClient Client;
    vector<stClient> AllClients = UploadDataFromFileToVector();
    string AccountNumber;
    PrintFunctionLebel("        Deposit Screen");
    cout << "Enter Account Number! ";
    cin >> AccountNumber;
    if (CheckIfClientExist(AllClients, AccountNumber, Client))
    {
        cout << "\nthe following are the client details: \n";
        PrintClientCard(Client);
        cout << "\nPlease enter Deposit amount? ";
        cin >> deposit;
        cout << "Are you sure you want perform this transaction? y/n ? ";
        cin >> answer;
        if (toupper(answer) == 'Y')
        {
            UpdateClientBalance(AccountNumber, deposit);
            cout << "\nClient updated successfully!\n";
            cout << "\nYour New Balance is [" << deposit + Client.Balance << "]!";
            return true;
        }
        else
        {
            return false;
        }
    }
    else
    {
        cout << "\nClient does't exist!\n";
        return false;
    }
}


//decreases the balance of the client

bool WithdrawBalance()
{
    char answer = 'y';
    short withdraw = 0;
    stClient Client;
    vector<stClient> AllClients = UploadDataFromFileToVector();
    string AccountNumber;
    PrintFunctionLebel("        Withdraw Screen");
    cout << "Enter Account Number! ";
    cin >> AccountNumber;
    if (CheckIfClientExist(AllClients, AccountNumber, Client))
    {
        PrintClientCard(Client);
        cout << "\nPlease enter Withdraw amount? ";
        cin >> withdraw;
        while (withdraw > Client.Balance)
        {
            cout << "\nthe withdraw amount exeeds the Account Balance!\n ";
            cout << "\nPlease enter Withdraw amount? ";
            cin >> withdraw;
        }
        cout << "Are you sure you want perform this transaction? y/n ? ";
        cin >> answer;
        if (toupper(answer) == 'Y')
        {
            UpdateClientBalance(AccountNumber, -1 * withdraw);
            cout << "Client updated successfully!";
            cout << "\nYour New Balance is [" << Client.Balance - withdraw << "]!";
            return true;
        }
        else
        {
            return false;
        }
    }
    else
    {
        cout << "\nClient does't exist!\n";
        return false;
    }
}



void PrintClientBalance(stClient Client)
{
    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(25) << left << Client.Name;
    cout << "| " << setw(15) << left << Client.Balance;
}


//shows all balances of the clients
void ShowBalancesList()
{
    int balances = 0;
    vector<stClient> AllClients = UploadDataFromFileToVector();
    cout << "Balances List (" << AllClients.size() << "Client(s)\n";
    cout << "------------------------------------------------------------------------------------------------" << endl;
    cout << "| " << setw(15) << left << "Account Number";
    cout << "| " << setw(25) << left << "Client Name";
    cout << "| " << setw(15) << left << "Account Balance";
    cout << "\n------------------------------------------------------------------------------------------------" << endl;
    for (stClient Client : AllClients)
    {
        balances += Client.Balance;
        PrintClientBalance(Client);
        cout << endl;
    }
    cout << "------------------------------------------------------------------------------------------------" << endl;
    cout << "               Total Balances = " << balances;
}

void ShowTransactionScreen(stUser User);

//go back from withdraw/deposit to transaction menu
void GoBackToTransactionMenu(stUser User)
{
    cout << "\n\nPress any key to go back to Transaction menu!...";
    system("pause>0");
    system("cls");
    ShowTransactionScreen(User);
}

//functions performs all transaction options
void PerformTransActionMenu(enTransaction Choice, stUser User)
{
    switch (Choice)
    {
    case enTransaction::Deposit:
        system("cls");
        DepositBalance();
        GoBackToTransactionMenu(User);
    case enTransaction::Withdraw:
        system("cls");
        WithdrawBalance();
        GoBackToTransactionMenu(User);
    case enTransaction::TotalBalances:
        system("cls");
        ShowBalancesList();
        GoBackToTransactionMenu(User);
    case enTransaction::BackToMainMenu:
        system("cls");
        ShowMainScreen();
        PerfomrMainMenueAction((enUserChoices)ReadUserChoice(), User);
    }
}

short ReadTransActionChoice()
{
    short TransActionChoice;
    cout << "Choose what do you want to do ? [1-4]? ";
    cin >> TransActionChoice;
    return TransActionChoice;

}

// shows transaction screen
void ShowTransactionScreen(stUser User)
{
    cout << "======================================================\n";
    cout << "\t\t\tTransaction Menue Screen\n";
    cout << "======================================================\n";
    cout << "\t[1] Deposit.\n";
    cout << "\t[2] Withdraw.\n";
    cout << "\t[3] Total Balances.\n";
    cout << "\t[4] Main Menue.\n";
    cout << "======================================================\n";
    PerformTransActionMenu((enTransaction)ReadTransActionChoice(),  User);
}

//checks user permission
bool CheckUserPermission(stUser User, enUserChoices Choice)
{
    if (Choice == enUserChoices::Logout) return true;
    if (User.permission == -1) return true;
    else
    {
        return (User.permission & Choice) != 0;
    }
}

enManageUsers ReadManageUsersChoice()
{
    short ManageUserChoice;
    cout << "choose what do you want to do? [1-6]? ";
    cin >> ManageUserChoice;
    return (enManageUsers)ManageUserChoice;
}

void ShowManageUsersScreen()
{
    cout << "======================================================\n";
    cout << "\t\t\tManage Users Menue Screen Screen\n";
    cout << "======================================================\n";
    cout << "\t[1] List Users.\n";
    cout << "\t[2] Add New User.\n";
    cout << "\t[3] Delete User.\n";
    cout << "\t[4] Update User.\n";
    cout << "\t[5] Find User.\n";
    cout << "\t[6] Main Menue.\n";
    cout << "======================================================\n";
}

void GoBackToMangeUsersScreen(stUser User)
{
    cout << "\n\nPress any key to go back to manage users menu!...";
    system("pause>0");
    system("cls");
    ManageUsersOperations(User);
}

void ManageUsersOperations(stUser User)
{
    ShowManageUsersScreen();
    PerfomrManageUsersScreen(ReadManageUsersChoice(), User);
}

//function processes the options of ManageUser
void PerfomrManageUsersScreen(enManageUsers answer,stUser User)
{
    switch (answer) {
    case enManageUsers::enListUsers:
        system("cls");
        ShowUsersList();
        GoBackToMangeUsersScreen(User);
    case enManageUsers::enAddUser:
        system("cls");
        AddUsers();
        GoBackToMangeUsersScreen(User);
    case enManageUsers::enDeleteUser:
        system("cls");
        DeleteUser();
        GoBackToMangeUsersScreen(User);
    case enManageUsers::enUpdateUser:
        system("cls");
        UpdateTheUser();
        GoBackToMangeUsersScreen(User);
    case enManageUsers::enFindUser:
        system("cls");
        FindTheUser();
        GoBackToMangeUsersScreen(User);
    case enManageUsers::enMainMenue:
        system("cls");
        ShowMainScreen();
        PerfomrMainMenueAction((enUserChoices)ReadUserChoice(), User);
    default:
        break;
    }
}


//function which performs the options of Maain Menu
void PerfomrMainMenueAction(enUserChoices answer, stUser User)
{
    while (!CheckUserPermission(User, answer))
    {
        system("cls");
        cout << "\n---------------------------------";
        cout << "\nAccess denied!,";
        cout << "\nyou do't have the permission!";
        cout << "\nPlease Contact your Admin.";
        cout << "\n---------------------------------";
        GoBackToMainMenu(User);
    }
    switch (answer) {
    case enUserChoices::Show:
        system("cls");
        ShowDataOfAllClients();
        GoBackToMainMenu(User);
    case enUserChoices::Add:
        system("cls");
        AddClients();
        GoBackToMainMenu(User);
    case enUserChoices::Delete:
        system("cls");
        DeleteClient();
        GoBackToMainMenu(User);
    case enUserChoices::Update:
        system("cls");
        UpdateClient();
        GoBackToMainMenu(User);
    case enUserChoices::Find:
        system("cls");
        FindClient();
        GoBackToMainMenu(User);
    case enUserChoices::Transaction:
        system("cls");
        ShowTransactionScreen(User);
        GoBackToMainMenu(User);
    case enUserChoices::ManageUsers:
        system("cls");
        ManageUsersOperations(User);
        break;
    case enUserChoices::Logout:
        system("cls");
        StartProgm();
        break;
    default:
        break;
    }
}




stUser ConvertVectorToUser(vector<string> UserVector)
{
    stUser User;
    User.UserName = UserVector[0];
    User.password = UserVector[1];
    User.permission = stoi(UserVector[2]);
    return User;
}

//upload data from file and save them in vector
// place of UploadDataFromUserFileToVector

vector<stUser> UploadDataFromUserFileToVector()
{
    vector<stUser> AllUsers;
    stUser User;
    vector<string> SplittedText;
    fstream MyFile;
    MyFile.open(UsersData, ios::in);
    if (MyFile.is_open())
    {
        string line;
        while (getline(MyFile, line))
        {
            SplittedText = SplitString(line);
            User = ConvertVectorToUser(SplittedText);
            AllUsers.push_back(User);
        }
        MyFile.close();
    }
    return AllUsers;
}

void PrintUserRecord(stUser User)
{
    cout << endl;
    cout << "| " << setw(15) << left << User.UserName;
    cout << "| " << setw(15) << left << User.password;
    cout << "| " << setw(15) << left << User.permission;
}


void PrintUsersListTable()
{
    cout << endl;
    cout << "| " << setw(15) << left << "User Name";
    cout << "| " << setw(15) << left << "Password";
    cout << "| " << setw(15) << left << "Permission";
}

//ShowUsersList place


void ShowUsersList()
{
    vector<stUser> AllUsers = UploadDataFromUserFileToVector();
    cout << "\t\t\tUsers List (" << AllUsers.size() << ") Usres(s)";
    cout << "\n-------------------------------------------------------";
    PrintUsersListTable();
    cout << "\n-------------------------------------------------------";
    for (stUser u : AllUsers)
    {
        PrintUserRecord(u);
    }
    cout << "\n-------------------------------------------------------";
}

//function verfies the the username of the user
bool IsUserNameValid(string UserName)
{
    vector<stUser>  AllUsers = UploadDataFromUserFileToVector();
    for (stUser u : AllUsers)
    {
        if (u.UserName == UserName) return true;
    }
    return false;
}

//function verfies the the password of the user
bool IsPassworValid(string Password, string UserName, stUser & User)
{
    vector<stUser>  AllUsers = UploadDataFromUserFileToVector();
    IsUserNameValid(UserName) ? true : false;
    for (stUser u : AllUsers)
    {
        if (u.UserName == UserName)
        {
            if(u.password == Password)
            {
                User = u;
                return true;
            }
            else { return false; }
        }
    }
    return false;
}

//this function asks for permission and cumulates them through the (|) bitwise or
int AskForUserPermission()
{
    int permission = 0;
    int Number = 0;
    char PermissionChoice;
    stUser User;
    cout << "\n\nDo you want to give full access? y/n ";
    cin >> PermissionChoice;
    if (toupper(PermissionChoice) == 'Y')
    {
        return -1;
    }
    else
    {
        cout << "\nDo want to give access to :";
        cout << "\n\nShow Client List? y/n ? ";
        cin >> PermissionChoice;
        if (toupper(PermissionChoice) == 'Y')
        {
            permission = (enUserChoices::Show | permission);
        }
        cout << "\n\nAdd New Client? y/n ? ";
        cin >> PermissionChoice;
        if (toupper(PermissionChoice) == 'Y')
        {
            permission = (enUserChoices::Add | permission);
        }
        cout << "\n\nDelete Client? y/n ? ";
        cin >> PermissionChoice;
        if (toupper(PermissionChoice) == 'Y')
        {
            permission = (enUserChoices::Delete | permission);
        }
        cout << "\n\nUpdate Client? y/n ? ";
        cin >> PermissionChoice;
        if (toupper(PermissionChoice) == 'Y')
        {
            permission = (enUserChoices::Update | permission);
        }
        cout << "\n\nFind Client? y/n ? ";
        cin >> PermissionChoice;
        if (toupper(PermissionChoice) == 'Y')
        {
            permission = (enUserChoices::Find | permission);
        }
        cout << "\n\nTransaction? y/n ? ";
        cin >> PermissionChoice;
        if (toupper(PermissionChoice) == 'Y')
        {
            permission = (enUserChoices::Transaction | permission);
        }
        cout << "\n\nManage Users? y/n ? ";
        cin >> PermissionChoice;
        if (toupper(PermissionChoice) == 'Y')
        {
            permission = (enUserChoices::ManageUsers | permission);
        }
    }
    return permission;
}

stUser ReadUser()
{
    char PermissionChoice;
    stUser User;
    int permission = 0;
    cout << "Enter User name? ";
    cin >> User.UserName;
    while (IsUserNameValid(User.UserName))
    {
        cout << "\nuser with ["<< User.UserName <<"] already exists! ,enter another username! ";
        cin >> User.UserName;
    }
    cout << "Enter User Password? ";
    cin >> User.password;
    permission = AskForUserPermission();
    User.permission = permission;
    return User;
}

//convert the user structure to string to be able to write it in the file
string ConvertUserToString(stUser User, string separator = "#//#")
{
    string UserString;
    UserString = User.UserName + separator;
    UserString += User.password + separator;
    UserString += to_string(User.permission);
    return UserString;
}


void AddNewUser()
{
    //system("cls");
    fstream MyFile;
    string UserString;
    stUser User;
    //Read new Client Data
    User = ReadUser();
    UserString = ConvertUserToString(User);
    MyFile.open(UsersData, ios::out | ios::app);
    if (MyFile.is_open())
    {
        MyFile << UserString << endl;
        MyFile.close();
    }
}


void AddUsers()
{
    PrintFunctionLebel("Add New User Screen");
    char YesOrNo;
    do
    {
        AddNewUser();
        cout << "\nUser added successfully!, ";
        cout << "do you want to add more users ? y/n? ";
        cin >> YesOrNo;
    } while (toupper(YesOrNo) == 'Y');
}


bool ShowLoginScreen(stUser & User)
{
    string usernmae;
    string password;
    PrintFunctionLebel("Login Screen");
    cout << "Enter username? ";
    cin >> usernmae;
    cout << "Enter password? ";
    cin >> password;
    while (!IsPassworValid(password, usernmae, User))
    {
        system("cls");
        PrintFunctionLebel("Login Screen");
        cout << "invalid username/password!";
        cout << "\nEnter username? ";
        cin >> usernmae;
        cout << "\nEnter password? ";
        cin >> password;
    }
    cout << "login succedded ,welcome to EuroBank!";
    return true;
}


//function to write the updated vector of users to the file
void UploadUsersVectorToFile(vector<stUser> AllUsers)
{
    string line;
    fstream MyFile;
    MyFile.open(UsersData, ios::out);
    if (MyFile.is_open())
    {
        for (stUser user : AllUsers)
        {
            if (user.MarkForDelete == false)
            {
                line = ConvertUserToString(user);
                MyFile << line << endl;
            }
        }
        MyFile.close();
    }
}

//function to mark the user for delete 
void MarkUserToDelete(vector<stUser> & AllUsers, string UserName)
{
    for (stUser & u : AllUsers)
    {
        if (u.UserName == UserName)
        {
            u.MarkForDelete = true;
            break;
        }
    }
}


string AskForUserName()
{
    string UserName;
    cout << "enter the user name! ";
    cin >> UserName;
    return UserName;
}

//loops through the users vector and assigns the found user to user
bool FindUser(vector<stUser> AllUsers,string UserName, stUser & user)
{
    for (stUser u : AllUsers)
    {
        if (u.UserName == UserName)
        {
            user = u;
            return true;
        }
    }
    return false;
}


void PrintTheUserCard(stUser User)
{
    cout << "The following are the user details: ";
    cout << "\n.....................................";
    cout << "\nUsername        :" << User.UserName;
    cout << "\nPassword        :" << User.password;
    cout << "\npermission      :" << User.permission;
    cout << "\n.....................................";
}



// delete the user from UsersFile.txt file 
bool DeleteUser()
{
    PrintFunctionLebel("Delete User Screen");

    stUser User;
    char answer;
    string UserName;
    vector<stUser> AllUsers = UploadDataFromUserFileToVector();
    UserName = AskForUserName();
    if (FindUser(AllUsers, UserName, User))
    {
        PrintTheUserCard(User);
    }
    else
    {
        cout << "the user with user name [" << UserName << "] does't exist!";
        return false;
    }
    cout << "\n\nare you sure u want to delete this user? ";
    cin >> answer;
    if (toupper(answer) == 'Y')
    {
        MarkUserToDelete(AllUsers, UserName);
        UploadUsersVectorToFile(AllUsers);
        cout << "User deleted successfully!";
        return true;
    }
    else
    {
        cout << "process canceled";
        return false;
    }
}





//finds the user based on the username
void FindTheUser()
{
    PrintFunctionLebel("Find User Screen");
    stUser User;
    string UserName;
    vector<stUser>  AllUsers = UploadDataFromUserFileToVector();
    UserName = AskForUserName();
    if(FindUser(AllUsers, UserName, User))
    {
        PrintTheUserCard(User);
    }
    else
    {
        cout << "the user with [" << UserName << "] does't exist";
    }
}


//asks for new user information to update the usr infos
stUser AskForUserNewInformations(string UserName)
{
    stUser User;
    User.UserName = UserName;
    cout << "Enter User Password? ";
    cin >> User.password;
    User.permission = AskForUserPermission();
    return User;
}

//loops through the vector of the user and updates the uer information
bool UpdateUserInfos(vector<stUser> & AllUsers ,stUser UserWithNewInfos,string TargetUserName)
{
    for (stUser & u : AllUsers)
    {
        if (u.UserName == TargetUserName)
        {
            u = UserWithNewInfos;
            return true;
        }
    }
    return false;
}

//updates the information of the User
//it finds the user and asks for the new user information 
//assigns the user with the new information to the old user
//using the (UpdateUserInfos) function
bool UpdateTheUser()
{
    PrintFunctionLebel("Update User Screen");

    char answer;
    string UserName = AskForUserName();
    stUser user;
    stUser UserWithNewInfos;
    vector<stUser>  AllUsers = UploadDataFromUserFileToVector();
    if (FindUser(AllUsers, UserName, user))
    {
        PrintTheUserCard(user);
    }
    else
    {
        cout << "the user with user name [" << UserName << "] does't exist!";
        return false;
    }
    cout << "\n\nare you sure u want to update this user? y/n ? ";
    cin >> answer;
    if (toupper(answer) == 'Y')
    {
        UserWithNewInfos = AskForUserNewInformations(UserName);
        UpdateUserInfos(AllUsers, UserWithNewInfos, UserName);
        UploadUsersVectorToFile(AllUsers);
        cout << "User updated successfully!";
        return true;
    }
    else
    {
        cout << "process canceled";
        return false;
    }
}


void StartProgm()
{
    stUser User;
    ShowLoginScreen(User);
    ShowMainScreen();
    PerfomrMainMenueAction((enUserChoices)ReadUserChoice(), User);
}



int main()
{
    //AddNewUser();
    //StartProgm();
    //ShowUsersList();
    //ShowLoginScreen();
    //DeleteUser();
    //AddNewUser();
    //AddUsers();
    //ShowLoginScreen();
    StartProgm();
    return 0;
}