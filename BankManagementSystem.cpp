#include <iostream>
#include <ctime>
#include <string>
#include <vector>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iomanip>
using namespace std;
const string ClientFileName = "DataClient.text";

void ShowMainMenue();
void ShowTransactionsMenue();
struct sClientData
{
    string AccountNumber;
    string PineCode;
    string Name;
    string Phone;
    double AcountBalance;
    bool MarkForModulation = false;

};

string ReadAccountNumber()
{
    string s1;
    cout << "\nPlease enter a Account Number to search for?\n";
    cin >> s1;
    return s1;
}

vector<string> SplitString(string s1, string delim)
{
    vector<string> vword;


    short pos = 0;
    string sword;

    while ((pos = s1.find(delim)) != string::npos)
    {
        sword = s1.substr(0, pos);

        if (sword != "")
        {
            vword.push_back(sword);   // ← هنا الحل
        }

        s1.erase(0, pos + delim.length());
    }

    if (s1 != "")
    {
        vword.push_back(s1);   // إضافة آخر كلمة
    }


    return vword;
}
sClientData ConvertLineToRecord(string s1, string delim = "#//#")
{
    sClientData client;
    vector<string>vword = SplitString(s1, delim);

    if (vword.size() < 5)
    {
        cout << "Invalid line format: " << s1 << endl;
        return client; // يرجع كائن فارغ
    }

    client.AccountNumber = vword[0];
    client.PineCode = vword[1];
    client.Name = vword[2];
    client.Phone = vword[3];
    client.AcountBalance = stod(vword[4]);


    return client;
}
string ConvertRecordToString(sClientData client, string delim = "#//#")
{
    string Srecord = "";

    Srecord += client.AccountNumber + delim;
    Srecord += client.PineCode + delim;
    Srecord += client.Name + delim;
    Srecord += client.Phone + delim;
    Srecord += to_string(client.AcountBalance);

    return Srecord;
}

vector<sClientData> LoadlientFromFileToVector(string FileLine)
{
    vector < sClientData> vClient;
    fstream myfile;
    myfile.open(FileLine, ios::in);

    if (myfile.is_open())
    {
        string line;
        sClientData client;
        while (getline(myfile, line))
        {
            if (line != "")
            {
                client = ConvertLineToRecord(line);
                vClient.push_back(client);
            }
        }

        myfile.close();
    }
    return vClient;
}
vector<sClientData> SaveVectorToFile(string FileLine, vector<sClientData> vClient)
{
    fstream myfile;
    myfile.open(FileLine, ios::out);
    string delin;
    if (myfile.is_open())
    {
        for (sClientData& c : vClient)
        {

            if (c.MarkForModulation == false)
            {
                delin = ConvertRecordToString(c);
                myfile << delin << endl;
            }

        }

        myfile.close();
    }
    return vClient;
}



void PrintClientToShow(sClientData client)
{
    cout << "|" << setw(15) << left << client.AccountNumber;
    cout << "|" << setw(15) << left << client.PineCode;
    cout << "|" << setw(25) << left << client.Name;
    cout << "|" << setw(15) << left << client.Phone;
    cout << "|" << setw(15) << left << client.AcountBalance;

}
void ShowAllClientList()
{
    vector < sClientData> vClient = LoadlientFromFileToVector(ClientFileName);

    cout << "\t\t\t\t\t\t Client List (" << vClient.size() << ")\n\n\n";
    cout << right << setw(30) << "  DataClient :";
    cout << "\n______________________________________________________________________________________________________________________\n";

    cout << "|" << left << setw(15) << " AccountNumber";
    cout << "|" << left << setw(15) << "PineCode";
    cout << "|" << left << setw(25) << "Name";
    cout << "|" << left << setw(15) << " Phone";
    cout << "|" << left << setw(15) << "AcountBalance";
    cout << "\n______________________________________________________________________________________________________________________\n";

    for (sClientData client : vClient)
    {
        PrintClientToShow(client);
        cout << endl;
    }
    cout << "\n______________________________________________________________________________________________________________________\n";

}

void PrintClientRecord(sClientData client)
{
    cout << "\n" << right << setw(30) << "  DataClient :";
    cout << "\n_______________________________________\n";
    cout << "AccountNumber:" << setw(15) << left << client.AccountNumber << endl;
    cout << "PineCode:" << setw(15) << left << client.PineCode << endl;
    cout << "Name:" << setw(25) << left << client.Name << endl;
    cout << "Phone:" << setw(15) << left << client.Phone << endl;
    cout << "AcountBalance:" << setw(15) << left << client.AcountBalance << endl;

}


void PrintBalaClientToShow(sClientData client)
{
    cout << "|" << setw(25) << left << client.AccountNumber;

    cout << "|" << setw(35) << left << client.Name;

    cout << "|" << setw(25) << left << client.AcountBalance;

}


sClientData ChangeClientRecord(string& AccountNumber)
{
    sClientData sRecord;
    do {
        sRecord.AccountNumber = AccountNumber;
        cout << "\nEnter Pine Code:";
        getline(cin >> ws, sRecord.PineCode);
        cout << "\nEnter Name:";
        getline(cin, sRecord.Name);
        cout << "\nEnter Phone:";
        getline(cin, sRecord.Phone);
        cout << "\nEnter AcountBalance :";
        cin >> sRecord.AcountBalance;


    } while (sRecord.AccountNumber != AccountNumber);
    return sRecord;
}
bool IsAddNewClientByAccountNumber(string& AccountNumber, vector<sClientData>& vClient)
{
    for (sClientData& c : vClient)
    {

        if (c.AccountNumber == AccountNumber)
        {
            return false;
        }
    }

    return true;
}
void AddNewClientByAccountNumber(vector<sClientData>& vClient)
{
    vClient = LoadlientFromFileToVector(ClientFileName);
    string AccountNumber;
    char Answer = 'Y';

    do
    {

        do {
            cout << "\nPlease Enter Account Number: ";
            cin >> AccountNumber;

            if (!IsAddNewClientByAccountNumber(AccountNumber, vClient))
            {
                cout << "\nPleas Enter Number Agin\n";

            }




        } while (!IsAddNewClientByAccountNumber(AccountNumber, vClient));

        sClientData NewClient;
        NewClient = ChangeClientRecord(AccountNumber);

        vClient.push_back(NewClient);

        SaveVectorToFile(ClientFileName, vClient);

        cout << "\nClient Added Successfully.\n";

        cout << "\nDo You Want To Add Another Client? Y/N: ";
        cin >> Answer;

    } while (toupper(Answer) == 'Y');

    cout << "\n\nAdded Client In List   . . .";

    system("pause>0");
}

bool FindAccountNumberClientData(sClientData& client, vector < sClientData>& vClient, string& AccountNumber)
{

    for (sClientData& c : vClient)
    {
        if (c.AccountNumber == AccountNumber)
        {
            client = c;
            return true;
        }


    }

    return false;

}
void DeleteClientByAccountNumber(string& AccountNumber, vector<sClientData>& vClient)
{
    sClientData client;

    char Answer = 'n';
    if (FindAccountNumberClientData(client, vClient, AccountNumber))

    {
        PrintClientRecord(client);

        cout << "Are you sur went delet Client??[y/Y]\n";
        cin >> Answer;
        if (Answer == 'Y' || Answer == 'y')
        {
            for (sClientData& c : vClient)
            {
                if (c.AccountNumber == AccountNumber)
                    c.MarkForModulation = true;

            }


            SaveVectorToFile(ClientFileName, vClient);
            vClient = LoadlientFromFileToVector(ClientFileName);
            cout << "\n\nClient Delet Successfully. . . \n";


        }

    }
    else
    {
        cout << "\nNot Find Account Number . . .\n";
        system("pause>0");
    }

}

bool UpdateClientByAccountNumber(string AccountNumber, vector<sClientData>& vClient)
{
    sClientData client;
    char Answer = 'n';
    if (FindAccountNumberClientData(client, vClient, AccountNumber))

    {
        PrintClientRecord(client);

        cout << "\n Are you sur went UpDate Client??[y/Y]\n";
        cin >> Answer;
        if (Answer == 'Y' || Answer == 'y')
        {
            for (sClientData& c : vClient)
            {
                if (c.AccountNumber == AccountNumber)
                {
                    c = ChangeClientRecord(AccountNumber);
                    break;
                }
            }
            SaveVectorToFile(ClientFileName, vClient);


            return true;


        }
        else
        {
            cout << "\nNot Find Account Number . . .";
            system("pause>0");
            return false;
        }


    }
}

bool DepositClientByAccountNumber(string AccountNumber, vector<sClientData>& vClient)
{
    sClientData client;
    char Answer = 'n';
    double DepositAmount = 0;
    if (FindAccountNumberClientData(client, vClient, AccountNumber))

    {
        PrintClientRecord(client);
        cout << "\n Pleas Enter Deposit Amount?? :";
        cin >> DepositAmount;

        cout << "\n Are you sur went perFo Client??[y/Y]\n";
        cin >> Answer;
        if (Answer == 'Y' || Answer == 'y')
        {
            for (sClientData& c : vClient)
            {
                if (c.AccountNumber == AccountNumber)
                {
                    c.AcountBalance += DepositAmount;
                    break;
                }
            }
            SaveVectorToFile(ClientFileName, vClient);


            return true;


        }
    }
    else
    {
        cout << "\nNot Find Account Number . . .";
        system("pause>0");
        return false;
    }



}
double TotalBalAnces( vector<sClientData> vClient)
{
    double totalBalnces = 0;
    for (sClientData& c : vClient)
    {
        totalBalnces += c.AcountBalance;
    }
    return totalBalnces;
}

void ShowTotalBalancesClientList()
{
    vector < sClientData> vClient = LoadlientFromFileToVector(ClientFileName);

    cout << "\t\t\t\t\t\t Client List (" << vClient.size() << ")\n\n\n";

    cout << "\n______________________________________________________________________________________________________________________\n";

    cout << "|" << left << setw(25) << " AccountNumber";
    cout << "|" << left << setw(35) << "Name";
    cout << "|" << left << setw(35) << "AcountBalance";
    cout << "\n______________________________________________________________________________________________________________________\n";

    for (sClientData client : vClient)
    {
        PrintBalaClientToShow(client);
        cout << endl;
    }
    cout << "\n______________________________________________________________________________________________________________________\n";

    cout << "\t\t\t\t\t\t Total Balances =" <<TotalBalAnces(vClient) << "\n\n\n";
}

bool IsWithDrawAmount(double WithdrawAmount, string AccountNumber, vector<sClientData> vClient)
{
    for (sClientData& c : vClient)
    {
        if (c.AccountNumber == AccountNumber)
        {

            if (c.AcountBalance < WithdrawAmount)
            {
                return false;
            }
        }
    }
    return true;
}
double ReadWithDraw(string AccountNumber,vector<sClientData> vClient)
{
    double WithdrawAmount = 0;
    cout << "\n Pleas Enter Withdraw Amount?? :";
    cin >> WithdrawAmount;
    while (!IsWithDrawAmount (WithdrawAmount,AccountNumber,vClient))
    {
        cout << "\n Agin::::Pleas Enter Withdraw Amount?? :";
        cin >> WithdrawAmount;

    }
    return WithdrawAmount;
}
bool WithDrawClientByAccountNumber(string AccountNumber, vector<sClientData>& vClient)
{
    sClientData client;
    char Answer = 'n';
   
    if (FindAccountNumberClientData(client, vClient, AccountNumber))

    {
        PrintClientRecord(client);
       

        double WithdrawAmount = ReadWithDraw(AccountNumber,vClient);
        cout << "\n Are you sur went perFo Client??[y/Y]\n";
        cin >> Answer;
        if (Answer == 'Y' || Answer == 'y')
        {
            for (sClientData& c : vClient)
            {
                if (c.AccountNumber == AccountNumber)
                {
                    c.AcountBalance -= WithdrawAmount;
                    break;
                }
            }
            SaveVectorToFile(ClientFileName, vClient);


            return true;


        }
    }
        else
        {
            cout << "\nNot Find Account Number . . .";
            system("pause>0");
            return false;
        }


    
}
bool IsAccountNumber(string FileLine, string AccountNumber)
{
    vector < sClientData> vClient;
    fstream myfile;
    myfile.open(FileLine, ios::in);

    if (myfile.is_open())
    {
        string line;
        sClientData client;
        while (getline(myfile, line))
        {

            if (client.AccountNumber == AccountNumber)
            {
                return true;
                myfile.close();
            }
            vClient.push_back(client);

        }
        myfile.close();

    }
    return false;
}
void ShowFindClientByAccountNumber()
{
    cout << "\n====================================================================================================================\n";
    cout << "\t\t\tFind Client:";
    cout << "\n====================================================================================================================\n";

    vector<sClientData>vClient = LoadlientFromFileToVector(ClientFileName);;
    string AccountNumber = ReadAccountNumber();
    sClientData client;


    if (FindAccountNumberClientData(client, vClient, AccountNumber))

    {
        PrintClientRecord(client);
    }

    else
    {
        cout << "\n No Find Is Account Number \n ";
    }
}
void ShowUpdateClientByAccountNumber()
{
    cout << "\n====================================================================================================================\n";
    cout << "\t\t\tUpdate Client:";
    cout << "\n====================================================================================================================\n";
    vector<sClientData>vClient = LoadlientFromFileToVector(ClientFileName);;
    string AccountNumber = ReadAccountNumber();
    UpdateClientByAccountNumber(AccountNumber, vClient);
}

void ShowDeleteClientByAccountNumber()
{
    cout << "\n====================================================================================================================\n";
    cout << "\t\t\tDelet Client:";
    cout << "\n====================================================================================================================\n";
    vector<sClientData>vClient = LoadlientFromFileToVector(ClientFileName);;
    string AccountNumber = ReadAccountNumber();
    DeleteClientByAccountNumber(AccountNumber, vClient);
}
void ShowDeponistBalancesByAccountNumber()
{
    cout << "\n====================================================================================================================\n";
    cout << "\t\t\tDeponist Balances:";
    cout << "\n====================================================================================================================\n";
    vector<sClientData>vClient = LoadlientFromFileToVector(ClientFileName);;
    string AccountNumber = ReadAccountNumber();
   DepositClientByAccountNumber(AccountNumber, vClient);
}
void ShowWithdrawtBalancesByAccountNumber()
{
    cout << "\n====================================================================================================================\n";
    cout << "\t\t\tWithdraw Balances:";
    cout << "\n====================================================================================================================\n";
    vector<sClientData>vClient = LoadlientFromFileToVector(ClientFileName);;
    string AccountNumber = ReadAccountNumber();
    WithDrawClientByAccountNumber(AccountNumber, vClient);
}
sClientData ReadNewClient()
{
    sClientData sRecord;

    cout << "\nEnter Account Number :";
    getline(cin >> ws, sRecord.AccountNumber);
    while (IsAccountNumber(ClientFileName, sRecord.AccountNumber))
    {
        cout << "\nAgin::::Pleas Enter Account Number :";
        getline(cin >> ws, sRecord.AccountNumber);

    }  cout << "\nEnter Pine Code:";
    getline(cin >> ws, sRecord.PineCode);
    cout << "\nEnter Name:";
    getline(cin, sRecord.Name);
    cout << "\nEnter Phone:";
    getline(cin, sRecord.Phone);
    cout << "\nEnter AcountBalance :";
    cin >> sRecord.AcountBalance;

    return sRecord;

}

void AddDataLineToFile(string fileName, string s1)
{
    fstream myFile;
    myFile.open(fileName, ios::out | ios::app);
    if (myFile.is_open())
    {
        myFile << s1 << endl;
    }
}
void AddNewClient()
{
    sClientData client;
    client = ReadNewClient();
    AddDataLineToFile(ClientFileName, ConvertRecordToString(client));
}
void AddNewClients()
{




    char Answer = 'Y';

    do
    {
        AddNewClient();

        cout << "\nClient Added Successfully...\n";

        cout << "\nDo You Want To Add Another Client? Y/N: ";
        cin >> Answer;

    } while (toupper(Answer) == 'Y');




}

void ShowAddNewClient()
{
    {

        cout << "\n====================================================================================================================\n";
        cout << "\t\t\t\t\tAdd New Client :";
        cout << "\n====================================================================================================================\n";
        AddNewClients();
    }

}
bool FindClientByAccountNumber(string AccountNumber, vector<sClientData>& vClient)
{
    sClientData client;

    if (FindAccountNumberClientData(client, vClient, AccountNumber))

    {
        PrintClientRecord(client);

    }
    else
    {
        cout << "\nNot Find Account Number . . .";
        system("pause>0");
        return false;
    }


}
void ShowEndScreen()
{

    cout << "\n====================================================================================================================\n";
    cout << "\t\t\tThe End Pragram:-)";
    cout << "\n====================================================================================================================\n";
}void GobackToTransactions()
{

    cout << "\t\t\t\t\tPress Any kay To Go back To Transactions Menue . . . ";
    system("pause>0");
}
void GobackToMainMenue()
{

    cout << "\t\t\t\t\tPress Any kay To Go back To Main Menue . . . ";
    system("pause>0");
}
enum enTransactions
{
   Deposit = 1, Withdraw = 2,
   TotalBalances = 3, MainMenue = 4,
   


};
enum enMainMenueOption
{
    enList = 1, enAddNew = 2,
    enDeleteClient = 3, enUpDate = 4,
    enFindClient = 5, eTransactions = 6, enExit = 7


};
void PreformMainMenueOption(enMainMenueOption MainMenueOption)
{
    switch (MainMenueOption)
    {
    case enMainMenueOption::enList:
        system("cls");
        ShowAllClientList();
        GobackToMainMenue();
        ShowMainMenue();
        break;
    case enMainMenueOption::enAddNew:
        system("cls");
        ShowAddNewClient();
        GobackToMainMenue();
        ShowMainMenue();
        break;
    case enMainMenueOption::enDeleteClient:
        system("cls");
        ShowDeleteClientByAccountNumber();
        GobackToMainMenue();
        ShowMainMenue();
        break;

    case enMainMenueOption::enUpDate:
        system("cls");
        ShowUpdateClientByAccountNumber();
        GobackToMainMenue();
        ShowMainMenue();
        break;
    case enMainMenueOption::enFindClient:
        system("cls");
        ShowFindClientByAccountNumber();
        GobackToMainMenue();
        ShowMainMenue();
        break;
    case enMainMenueOption::eTransactions:
        system("cls");
        ShowTransactionsMenue();
       
        break;
    case enMainMenueOption::enExit:
        system("cls");
        ShowEndScreen();
        break;
    }
}
    void PreformTransactionsOption(enTransactions TransactionsOption)
    { 
        switch (TransactionsOption)
        {
            case enTransactions::Deposit:
                system("cls");
                ShowDeponistBalancesByAccountNumber();
                GobackToTransactions();
                ShowTransactionsMenue();

           
          
            break;
            case enTransactions::Withdraw:
                system("cls");
                ShowWithdrawtBalancesByAccountNumber();
                GobackToTransactions();
                ShowTransactionsMenue();
                break;
                case enTransactions::TotalBalances:
                system("cls");
                ShowTotalBalancesClientList();
                GobackToTransactions();
                ShowTransactionsMenue();
                break;

                case enTransactions::MainMenue:
                system("cls");
                ShowMainMenue();
                break;
          
           
        }
    }


short ReadChoosForMenueOption(short num1, short num2)
{
    short choos;
    cout << "\n\npleas enter choos?["<<num1<<"_"<<num2<<"]" << endl;
    cin >> choos;
    return choos;
}
void ShowMainMenue()
{
    
        system("cls");
        cout << "\n====================================================================================================================\n";
        cout << "\t\t\t\t\t\tMain Menue Screen";
        cout << "\n====================================================================================================================\n";
        cout << "\n[1] Show Client List \n";
        cout << "\n[2] Add New Client \n";
        cout << "\n[3] Delete Client \n";
        cout << "\n[4] UpDate Client Info \n";
        cout << "\n[5] Find Client \n";
        cout << "\n[6]Transactions \n";
        cout << "\n[7] Exit \n";
        cout << "\n====================================================================================================================\n";
        PreformMainMenueOption((enMainMenueOption)ReadChoosForMenueOption(1,7));
    
  
}
void ShowTransactionsMenue()
{

    system("cls");
    cout << "\n====================================================================================================================\n";
    cout << "\t\t\t\t\t\tTransactions Menue Screen";
    cout << "\n====================================================================================================================\n";
    cout << "\n[1] Deposit \n";
    cout << "\n[2] Withdraw \n";
    cout << "\n[3] Total Balances \n";
    cout << "\n[4] Main Menue \n";
  
    cout << "\n====================================================================================================================\n";
    PreformTransactionsOption((enTransactions)ReadChoosForMenueOption(1,4));


}
int main()
{

    ShowMainMenue();
    system("pause>0");
}



/*bu had houd part1
#include <iostream>
#include <ctime>
#include <string>
#include <vector>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iomanip>
using namespace std;
const string ClientFileName = "DataClient.text";

void ShowMainMenue();
struct sClientData
{
    string AccountNumber;
    string PineCode;
    string Name;
    string Phone;
    double AcountBalance;
    bool MarkForModulation = false;

};

string ReadAccountNumber()
{
    string s1;
    cout << "\nPlease enter a Account Number to search for?\n";
    cin >> s1;
    return s1;
}

vector<string> SplitString(string s1, string delim)
{
    vector<string> vword;


    short pos = 0;
    string sword;

    while ((pos = s1.find(delim)) != string::npos)
    {
        sword = s1.substr(0, pos);

        if (sword != "")
        {
            vword.push_back(sword);   // ← هنا الحل
        }

        s1.erase(0, pos + delim.length());
    }

    if (s1 != "")
    {
        vword.push_back(s1);   // إضافة آخر كلمة
    }


    return vword;
}
sClientData ConvertLineToRecord(string s1, string delim = "#//#")
{
    sClientData client;
    vector<string>vword = SplitString(s1, delim);

    if (vword.size() < 5)
    {
        cout << "Invalid line format: " << s1 << endl;
        return client; // يرجع كائن فارغ
    }

    client.AccountNumber = vword[0];
    client.PineCode = vword[1];
    client.Name = vword[2];
    client.Phone = vword[3];
    client.AcountBalance = stod(vword[4]);


    return client;
}
string ConvertRecordToString(sClientData client, string delim = "#//#")
{
    string Srecord = "";

    Srecord += client.AccountNumber + delim;
    Srecord += client.PineCode + delim;
    Srecord += client.Name + delim;
    Srecord += client.Phone + delim;
    Srecord += to_string(client.AcountBalance);

    return Srecord;
}

vector<sClientData> LoadlientFromFileToVector(string FileLine)
{
    vector < sClientData> vClient;
    fstream myfile;
    myfile.open(FileLine, ios::in);

    if (myfile.is_open())
    {
        string line;
        sClientData client;
        while (getline(myfile, line))
        {
            if (line != "")
            {
                client = ConvertLineToRecord(line);
                vClient.push_back(client);
            }
        }

        myfile.close();
    }
    return vClient;
}
vector<sClientData> SaveVectorToFile(string FileLine, vector<sClientData> vClient)
{
    fstream myfile;
    myfile.open(FileLine, ios::out);
    string delin;
    if (myfile.is_open())
    {
        for (sClientData& c : vClient)
        {

            if (c.MarkForModulation == false)
            {
                delin = ConvertRecordToString(c);
                myfile << delin << endl;
            }

        }

        myfile.close();
    }
    return vClient;
}



void PrintClientToShow(sClientData client)
{
    cout << "|" << setw(15) << left << client.AccountNumber;
    cout << "|" << setw(15) << left << client.PineCode;
    cout << "|" << setw(25) << left << client.Name;
    cout << "|" << setw(15) << left << client.Phone;
    cout << "|" << setw(15) << left << client.AcountBalance;

}
void ShowAllClientList()
{
    vector < sClientData> vClient = LoadlientFromFileToVector(ClientFileName);

    cout << "\t\t\t\t\t\t Client List (" << vClient.size() << ")\n\n\n";
    cout << right << setw(30) << "  DataClient :";
    cout << "\n______________________________________________________________________________________________________________________\n";

    cout << "|" << left << setw(15) << " AccountNumber";
    cout << "|" << left << setw(15) << "PineCode";
    cout << "|" << left << setw(25) << "Name";
    cout << "|" << left << setw(15) << " Phone";
    cout << "|" << left << setw(15) << "AcountBalance";
    cout << "\n______________________________________________________________________________________________________________________\n";

    for (sClientData client : vClient)
    {
        PrintClientToShow(client);
        cout << endl;
    }
    cout << "\n______________________________________________________________________________________________________________________\n";

  

   
}
void PrintClientRecord(sClientData client)
{
    cout << "\n" << right << setw(30) << "  DataClient :";
    cout << "\n_______________________________________\n";
    cout << "AccountNumber:" << setw(15) << left << client.AccountNumber << endl;
    cout << "PineCode:" << setw(15) << left << client.PineCode << endl;
    cout << "Name:" << setw(25) << left << client.Name << endl;
    cout << "Phone:" << setw(15) << left << client.Phone << endl;
    cout << "AcountBalance:" << setw(15) << left << client.AcountBalance << endl;

}
sClientData ChangeClientRecord(string& AccountNumber)
{
    sClientData sRecord;
    do {
        sRecord.AccountNumber = AccountNumber;
        cout << "\nEnter Pine Code:";
        getline(cin >> ws, sRecord.PineCode);
        cout << "\nEnter Name:";
        getline(cin, sRecord.Name);
        cout << "\nEnter Phone:";
        getline(cin, sRecord.Phone);
        cout << "\nEnter AcountBalance :";
        cin >> sRecord.AcountBalance;


    } while (sRecord.AccountNumber != AccountNumber);
    return sRecord;
}
bool IsAddNewClientByAccountNumber(string& AccountNumber, vector<sClientData>& vClient)
{
    for (sClientData& c : vClient)
    {

        if (c.AccountNumber == AccountNumber)
        {
            return false;
        }
    }

    return true;
}
void AddNewClientByAccountNumber(vector<sClientData>& vClient)
{
    vClient = LoadlientFromFileToVector(ClientFileName);
    string AccountNumber;
    char Answer = 'Y';

    do
    {

        do {
            cout << "\nPlease Enter Account Number: ";
            cin >> AccountNumber;

            if (!IsAddNewClientByAccountNumber(AccountNumber, vClient))
            {
                cout << "\nPleas Enter Number Agin\n";

            }




        } while (!IsAddNewClientByAccountNumber(AccountNumber, vClient));

        sClientData NewClient;
        NewClient = ChangeClientRecord(AccountNumber);

        vClient.push_back(NewClient);

        SaveVectorToFile(ClientFileName, vClient);

        cout << "\nClient Added Successfully.\n";

        cout << "\nDo You Want To Add Another Client? Y/N: ";
        cin >> Answer;

    } while (toupper(Answer) == 'Y');

    cout << "\n\nAdded Client In List   . . .";

    system("pause>0");
}

bool FindAccountNumberClientData(sClientData& client, vector < sClientData>& vClient, string& AccountNumber)
{

    for (sClientData& c : vClient)
    {
        if (c.AccountNumber == AccountNumber)
        {
            client = c;
            return true;
        }


    }

    return false;

}
void DeleteClientByAccountNumber(string& AccountNumber, vector<sClientData>& vClient)
{
    sClientData client;

    char Answer = 'n';
    if (FindAccountNumberClientData(client, vClient, AccountNumber))

    {
        PrintClientRecord(client);

        cout << "Are you sur went delet Client??[y/Y]\n";
        cin >> Answer;
        if (Answer == 'Y' || Answer == 'y')
        {
            for (sClientData& c : vClient)
            {
                if (c.AccountNumber == AccountNumber)
                    c.MarkForModulation = true;

            }


            SaveVectorToFile(ClientFileName, vClient);
            vClient = LoadlientFromFileToVector(ClientFileName);
            cout << "\n\nClient Delet Successfully. . . \n";
         

        }

    }
    else
    {
        cout << "\nNot Find Account Number . . .\n";
        system("pause>0");
    }

}

bool UpdateClientByAccountNumber(string AccountNumber, vector<sClientData>& vClient)
{
    sClientData client;
    char Answer = 'n';
    if (FindAccountNumberClientData(client, vClient, AccountNumber))

    {
        PrintClientRecord(client);

        cout << "\n Are you sur went UpDate Client??[y/Y]\n";
        cin >> Answer;
        if (Answer == 'Y' || Answer == 'y')
        {
            for (sClientData& c : vClient)
            {
                if (c.AccountNumber == AccountNumber)
                {
                    c = ChangeClientRecord(AccountNumber);
                    break;
                }
            }
            SaveVectorToFile(ClientFileName, vClient);

           
            return true;


        }
        else
        {
            cout << "\nNot Find Account Number . . .";
            system("pause>0");
            return false;
        }


    }
}

bool IsAccountNumber(string FileLine, string AccountNumber)
{
    vector < sClientData> vClient;
    fstream myfile;
    myfile.open(FileLine, ios::in);

    if (myfile.is_open())
    {
        string line;
        sClientData client;
        while (getline(myfile, line))
        {

            if (client.AccountNumber == AccountNumber)
            {
                return true;
                myfile.close();
            }
            vClient.push_back(client);

        }
        myfile.close();

    }
    return false;
}
void ShowFindClientByAccountNumber()
{

    vector<sClientData>vClient = LoadlientFromFileToVector(ClientFileName);;
    string AccountNumber = ReadAccountNumber();
        sClientData client;


    if (FindAccountNumberClientData(client, vClient, AccountNumber))

    {
        PrintClientRecord(client);
    }

    else
    {
        cout << "\n No Find Is Account Number \n ";
    }
}
void ShowUpdateClientByAccountNumber()
{
    vector<sClientData>vClient = LoadlientFromFileToVector(ClientFileName);;
    string AccountNumber = ReadAccountNumber();
    UpdateClientByAccountNumber(AccountNumber, vClient);
}

void ShowDeleteClientByAccountNumber() 
{
    vector<sClientData>vClient = LoadlientFromFileToVector(ClientFileName);;
    string AccountNumber = ReadAccountNumber();
    DeleteClientByAccountNumber(AccountNumber, vClient);
}
sClientData ReadNewClient()
{
    sClientData sRecord;
    
    cout << "\nEnter Account Number :";
    getline(cin >>ws, sRecord.AccountNumber);
    while (IsAccountNumber(ClientFileName, sRecord.AccountNumber))
    {
        cout << "\nAgin::::Pleas Enter Account Number :";
        getline(cin>>ws, sRecord.AccountNumber);

    }  cout << "\nEnter Pine Code:";
        getline(cin >> ws, sRecord.PineCode);
        cout << "\nEnter Name:";
        getline(cin, sRecord.Name);
        cout << "\nEnter Phone:";
        getline(cin, sRecord.Phone);
        cout << "\nEnter AcountBalance :";
        cin >> sRecord.AcountBalance;

        return sRecord;
  
}

void AddDataLineToFile(string fileName, string s1)
{
    fstream myFile;
    myFile.open(fileName, ios::out | ios::app);
    if (myFile.is_open())
    {
        myFile << s1 << endl;
    }
}
void AddNewClient()
{
    sClientData client;
    client = ReadNewClient();
    AddDataLineToFile(ClientFileName, ConvertRecordToString(client));
}
void AddNewClients()
{
   
   
  
       
        char Answer = 'Y';

        do
        {
            AddNewClient();
            
            cout << "\nClient Added Successfully...\n";

            cout << "\nDo You Want To Add Another Client? Y/N: ";
            cin >> Answer;

        } while (toupper(Answer) == 'Y');

      

       
}

void ShowAddNewClient()
{
    {

        cout << "\n====================================================================================================================\n";
        cout << "\t\t\t\t\tAdd New Client :";
        cout << "\n====================================================================================================================\n";
        AddNewClients();
    }

}
bool FindClientByAccountNumber(string AccountNumber, vector<sClientData>& vClient)
{
    sClientData client;

    if (FindAccountNumberClientData(client, vClient, AccountNumber))

    {
        PrintClientRecord(client);

    }
    else
    {
        cout << "\nNot Find Account Number . . .";
        system("pause>0");
        return false;
    }


}
void ShowEndScreen()
{
   
    cout << "\n====================================================================================================================\n";
    cout << "\t\t\tThe End Pragram:-)";
    cout << "\n====================================================================================================================\n";
}
void GobackToMainMenue()
{

    cout << "\t\t\t\t\tPress Any kay To Go back To Main Menue . . . ";
    system("pause>0");
}
enum enMainMenueOption
{
    enList = 1, enAddNew = 2,
    enDeleteClient = 3, enUpDate = 4,
    enFindClient = 5, enExit = 6


};
void PreformMainMenueOption(enMainMenueOption MainMenueOption)
{
    switch (MainMen

            case enMainMenueOption::enAddNew:
                system("cls");
                ShowAddNewClient();
                GobackToMainMenue();
                ShowMainMenue();
            break;
     case enMainMenueOption::enDeleteClient:
            system("cls");
            ShowDeleteClientByAccountNumber();
            GobackToMainMenue();
            ShowMainMenue();
            break;

    case enMainMenueOption::enUpDate:
        system("cls");
        ShowUpdateClientByAccountNumber();
        GobackToMainMenue();
        ShowMainMenue();
        break;
    case enMainMenueOption::enFindClient:
        system("cls");
        ShowFindClientByAccountNumber();
        GobackToMainMenue();
        ShowMainMenue();
        break;
    case enMainMenueOption::enExit:
        system("cls");
        ShowEndScreen();
        break;
    }
}
short ReadMainMenueOption()
{
    short choos;
    cout << "\n\npleas enter choos?[1_6]" << endl;
    cin >> choos;
    return choos;
}
void ShowMainMenue()
{
    system("cls");
    cout << "\n====================================================================================================================\n";
    cout << "\t\t\t\t\t\tMain Menue Screen";
    cout << "\n====================================================================================================================\n";
    cout << "\n[1] Show Client List \n";
    cout << "\n[2] Add New Client \n";
    cout << "\n[3] Delete Client \n";
    cout << "\n[4] UpDate Client Info \n";
    cout << "\n[5] Find Client \n";
    cout << "\n[6] Exit \n";
    cout << "\n====================================================================================================================\n";
    PreformMainMenueOption((enMainMenueOption)ReadMainMenueOption());
}
int main()
{

    ShowMainMenue();
}
    
   


/*7--- my solt
#include <iostream>
#include <ctime>
#include <string>
#include <vector>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iomanip>
using namespace std;
const string ClientFileName = "DataClient.text";
struct sClientData
{
    string AccountNumber;
    string PineCode;
    string Name;
    string Phone;
    double AcountBalance;
    bool MarkForModulation = false;

};

string ReadNumber()
{
   string s1;
    cout << "\nPlease enter a number to search for?\n";
    cin >> s1;
    return s1;
}

vector<string> SplitString(string s1, string delim)
{
    vector<string> vword;


    short pos = 0;
    string sword;

    while ((pos = s1.find(delim)) != string::npos)
    {
        sword = s1.substr(0, pos);

        if (sword != "")
        {
            vword.push_back(sword);   // ← هنا الحل
        }

        s1.erase(0, pos + delim.length());
    }

    if (s1 != "")
    {
        vword.push_back(s1);   // إضافة آخر كلمة
    }


    return vword;
}
sClientData ConvertLineToRecord(string s1, string delim = "#//#")
{
    sClientData client;
    vector<string>vword = SplitString(s1, delim);

    if (vword.size() < 5)
    {
        cout << "Invalid line format: " << s1 << endl;
        return client; // يرجع كائن فارغ
    }

    client.AccountNumber = vword[0];
    client.PineCode = vword[1];
    client.Name = vword[2];
    client.Phone = vword[3];
    client.AcountBalance = stod(vword[4]);


    return client;
}
string ConvertRecordToString(sClientData client, string delim = "#//#")
{
    string Srecord = "";

    Srecord += client.AccountNumber + delim;
    Srecord += client.PineCode + delim;
    Srecord += client.Name + delim;
    Srecord += client.Phone + delim;
    Srecord += to_string(client.AcountBalance);

    return Srecord;
}

vector<sClientData> LoadlientFromFileToVector(string FileLine)
{
    vector < sClientData> vClient;
    fstream myfile;
    myfile.open(FileLine, ios::in);

    if (myfile.is_open())
    {
        string line;
        sClientData client;
        while (getline(myfile, line))
        {
            if (line != "")
            {
                client = ConvertLineToRecord(line);
                vClient.push_back(client);
            }
        }

        myfile.close();
    }
    return vClient;
}
vector<sClientData> SaveVectorToFile(string FileLine, vector<sClientData> vClient)
{
    fstream myfile;
    myfile.open(FileLine, ios::out);
    string delin;
    if (myfile.is_open())
    {
        for (sClientData& c : vClient)
        {

            if (c.MarkForModulation == false)
            {
                delin = ConvertRecordToString(c);
                myfile << delin << endl;
            }

        }

        myfile.close();
    }
    return vClient;
}



void PrintClientToShow(sClientData client)
{
    cout << "|" << setw(15) << left << client.AccountNumber;
    cout << "|" << setw(15) << left << client.PineCode;
    cout << "|" << setw(25) << left << client.Name;
    cout << "|" << setw(15) << left << client.Phone;
    cout << "|" << setw(15) << left << client.AcountBalance;

}
void ShowClientList(vector < sClientData>& vClient)
{
    vClient = LoadlientFromFileToVector(ClientFileName);

    cout << "\t\t\t\t\t\t Client List (" << vClient.size() << ")\n\n\n";
    cout << right << setw(30) << "  DataClient :";
    cout << "\n______________________________________________________________________________________________________________________\n";
   
    cout << "|" << left << setw(15) << " AccountNumber";
    cout << "|" << left << setw(15) << "PineCode";
    cout << "|" << left << setw(25) << "Name";
    cout << "|" << left << setw(15) << " Phone";
    cout << "|" << left << setw(15) << "AcountBalance";
    cout << "\n______________________________________________________________________________________________________________________\n";

    for (sClientData client : vClient)
    {
        PrintClientToShow(client);
        cout << endl;
    }
    cout << "\n______________________________________________________________________________________________________________________\n";

    cout << "\n\nShow Client List   . . .";

    system("pause>0");
}
void PrintClientRecord(sClientData client)
{
    cout << "\n" << right << setw(30) << "  DataClient :";
    cout << "\n_______________________________________\n";
    cout << "AccountNumber:" << setw(15) << left << client.AccountNumber << endl;
    cout << "PineCode:" << setw(15) << left << client.PineCode << endl;
    cout << "Name:" << setw(25) << left << client.Name << endl;
    cout << "Phone:" << setw(15) << left << client.Phone << endl;
    cout << "AcountBalance:" << setw(15) << left << client.AcountBalance << endl;

}
sClientData ChangeClientRecord(string& AccountNumber)
{
    sClientData sRecord;
    do {
        sRecord.AccountNumber = AccountNumber;
        cout << "\nEnter Pine Code:";
        getline(cin>>ws, sRecord.PineCode);
        cout << "\nEnter Name:";
        getline(cin, sRecord.Name);
        cout << "\nEnter Phone:";
        getline(cin, sRecord.Phone);
        cout << "\nEnter AcountBalance :";
        cin >> sRecord.AcountBalance;


    } while (sRecord.AccountNumber != AccountNumber);
    return sRecord;
}
bool IsAddNewClientByAccountNumber(string& AccountNumber, vector<sClientData>& vClient)
{
    for (sClientData& c : vClient)
    {

        if (c.AccountNumber == AccountNumber)
        {
            return false;
        }
    }

    return true;
}
void AddNewClientByAccountNumber( vector<sClientData>& vClient)
{
    vClient = LoadlientFromFileToVector(ClientFileName);
    string AccountNumber;
    char Answer = 'Y';

    do
    {
        
        do {
            cout << "\nPlease Enter Account Number: ";
            cin >> AccountNumber;

            if (!IsAddNewClientByAccountNumber(AccountNumber, vClient))
            {cout << "\nPleas Enter Number Agin\n";
               
            }
           
                
            

        } while (!IsAddNewClientByAccountNumber(AccountNumber, vClient));

        sClientData NewClient;
        NewClient = ChangeClientRecord(AccountNumber);

        vClient.push_back(NewClient);

        SaveVectorToFile(ClientFileName, vClient);

        cout << "\nClient Added Successfully.\n";

        cout << "\nDo You Want To Add Another Client? Y/N: ";
        cin >> Answer;

    } while (toupper(Answer) == 'Y');

    cout << "\n\nAdded Client In List   . . .";

    system("pause>0");
}

bool FindAccountNumberClientData(sClientData& client, vector < sClientData>& vClient, string& AccountNumber)
{

    for (sClientData& c : vClient)
    {
        if (c.AccountNumber == AccountNumber)
        {
            client = c;
            return true;
        }


    }

    return false;

}
void DeleteClientByAccountNumber(string &AccountNumber , vector<sClientData>& vClient)
{
    sClientData client;
   
    char Answer = 'n';
    if (FindAccountNumberClientData(client, vClient, AccountNumber))

    {
        PrintClientRecord(client);

        cout << "Are you sur went delet Client??\n";
        cin >> Answer;
        if (Answer == 'Y' || Answer == 'y')
        {
            for (sClientData& c : vClient)
            {
                if (c.AccountNumber == AccountNumber)
                    c.MarkForModulation = true;
               
           }


            SaveVectorToFile(ClientFileName, vClient);
            vClient = LoadlientFromFileToVector(ClientFileName);
            cout << "\n\nClient Delet Successfully. . . ";
            system("pause>0");
            
        }

    }
    else
    {
        cout << "\nNot Find Account Number . . ."; 
        system("pause>0");
    }
  
    }

bool UpdateClientByAccountNumber(string AccountNumber, vector<sClientData>& vClient)
{
    sClientData client;
    char Answer = 'n';
    if (FindAccountNumberClientData(client, vClient, AccountNumber))

    {
        PrintClientRecord(client);

        cout << "\n Are you sur went UpDate Client??\n";
        cin >> Answer;
        if (Answer == 'Y' || Answer == 'y')
        {
            for (sClientData& c : vClient)
            {
                if (c.AccountNumber == AccountNumber)
                {
                    c = ChangeClientRecord(AccountNumber);
                    break;
                }
            }
            SaveVectorToFile(ClientFileName, vClient);

            cout << "\n\nClient UpDate Successfully . . .";
            system("pause>0");
            return true;


        }
        else
        {
            cout << "\nNot Find Account Number . . .";
            system("pause>0");
            return false;
        }


    }
}

bool FindClientByAccountNumber(string AccountNumber, vector<sClientData>& vClient)
{
    sClientData client;
   
    if (FindAccountNumberClientData(client, vClient, AccountNumber))

    {
        PrintClientRecord(client);

              }
        else
        {
            cout << "\nNot Find Account Number . . .";
            system("pause>0");
            return false;
        }


    }

int main()
{
    vector<sClientData>  vClient;
    sClientData client;
    int choos = 0;
    string AccountNumber;
   
    while (true) { system("cls");
    cout << "\n====================================================================================================================\n";
    cout << "\t\t\t\t\t\tMain Menue Screen";
    cout << "\n====================================================================================================================\n";
    cout << "\n[1] Show Client List \n";
    cout << "\n[2] Add New Client \n";
    cout << "\n[3] Delete Client \n";
    cout << "\n[4] UpDate Client Info \n";
    cout << "\n[5] Find Client \n";
    cout << "\n[6] Exit \n";
    cout << "\n====================================================================================================================\n";
  
        cout << "\n\npleas enter choos?[1_6]" << endl;
    cin >> choos;
       
        switch (choos)
        {
        case 1:
            system("cls");
            ShowClientList(vClient);
            break;

        case 2:
            system("cls");
            AddNewClientByAccountNumber(vClient);
            break;
        case 3:
        {
            system("cls");
            vector < sClientData> vClient;
            vClient = LoadlientFromFileToVector(ClientFileName);
            sClientData client;
           
            cout << "pleas Enter Account Number ??";
            cin >> AccountNumber;
            DeleteClientByAccountNumber(AccountNumber, vClient);
           
        
        }
        break;

        case 4:
        {
            system("cls");
            vector < sClientData> vClient;
            vClient = LoadlientFromFileToVector(ClientFileName);
            sClientData client;

            cout << "pleas Enter Account Number ??";
            cin >> AccountNumber;
           UpdateClientByAccountNumber(AccountNumber, vClient);


        }
        break;

        case 5:
        {
            system("cls");
            vector < sClientData> vClient;
            vClient = LoadlientFromFileToVector(ClientFileName);
            sClientData client;

            cout << "pleas Enter Account Number ??";
            cin >> AccountNumber;
            FindClientByAccountNumber(AccountNumber, vClient);


        }
        break;
       case 6:
        return 0;
        break;
        }

       
    } system("pause>0");
}
*/