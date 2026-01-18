#pragma once
#include<iostream>
#include<iomanip>
#include"clsBankClient.h"
#include"clsScreen.h"

class clsTransferLogScreen:protected clsScreen
{
private:

    static void PrintTransferRegisterRecordLine(clsBankClient::stTransferLog TransferRegisterRecord)
    {

        cout << setw(8) << left << "" << "| " << setw(25) << left << TransferRegisterRecord.DateTime;
        cout << "| " << setw(10) << left << TransferRegisterRecord.SAccountNumber;
        cout << "| " << setw(10) << left << TransferRegisterRecord.DAcountNumber;
        cout << "| " << setw(10) << left << TransferRegisterRecord.AmountTransfer;
        cout << "| " << setw(10) << left << TransferRegisterRecord.SBalance;
        cout << "| " << setw(10) << left << TransferRegisterRecord.DBalance;
        cout << "| " << setw(10) << left << TransferRegisterRecord.UserNams;
    }

public:
    static void ShowTransferLogScreen()
    {
        

        vector <clsBankClient::stTransferLog> vTransferLogRecord =clsBankClient::GetTransferLog();

        string Title = "\tTransfer Register List Screen";
        string SubTitle = "\t\t(" + to_string(vTransferLogRecord.size()) + ") Record(s).";

        _DrawScreenHeader(Title, SubTitle);

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        cout <<   "\t| " << left << setw(25) << "Date/Time";
        cout << "| " << left << setw(10) << "S.Number";
        cout << "| " << left << setw(10) << "D.Number";
        cout << "| " << left << setw(10) << "Transfer";
        cout << "| " << left << setw(10) << "S.Balance";
        cout << "| " << left << setw(10) << "D.Balance";
        cout << "| " << left << setw(10) << "UserName";
        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        if (vTransferLogRecord.size() == 0)
            cout << "\t\t\t\tNo Logins Available In the System!";
        else

            for (clsBankClient::stTransferLog Record : vTransferLogRecord)
            {

                PrintTransferRegisterRecordLine(Record);
                cout << endl;
            }

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

    }
};

