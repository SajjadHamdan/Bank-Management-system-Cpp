#pragma once
#include<iostream>
#include<iomanip>
#include"clsScreen.h"
#include"clsBankClient.h";
#include"clsInputValidate.h"
class clsTransferScreen:protected clsScreen
{

private:

    static void _PrintClient(clsBankClient Client)
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFull Name   : " << Client.FullName();
        cout << "\nPhone       : " << Client.Phone;
        cout << "\nAcc. Number : " << Client.AccountNumber();
        cout << "\nBalance     : " << Client.AccountBalance;
        cout << "\n___________________\n";

    }

    static string _ReadAccountNumber()
    {
        string AccountNumber = "";
        cout << "\nPlease enter AccountNumber To Transfer From? ";
        AccountNumber = clsInputValidate::ReadString();
        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nClient with [" << AccountNumber << "] does not exist.\n";
            AccountNumber = clsInputValidate::ReadString();
        }

        return AccountNumber;
    }

    static float _ReadAmount(clsBankClient SourcClient)
    {
        float Amount;

        cout << "Enter Transfer Amount? ";
        Amount = clsInputValidate::ReadFloatNumber();

        while (Amount>SourcClient.AccountBalance)
        {
            cout << "Amount Exceeds  the  available  Balance, Enter Amount Agin ";
            Amount = clsInputValidate::ReadFloatNumber();

        }

        return Amount;
    }


public:

	static void ShowTransferScreen()
	{
		_DrawScreenHeader("\tTransfer Screen");

        string AccountNumber1 = _ReadAccountNumber();
        clsBankClient SourcClient = clsBankClient::Find(AccountNumber1);
        _PrintClient(SourcClient); 
       

        clsBankClient DestnationCLient = clsBankClient::Find(_ReadAccountNumber());
        _PrintClient(DestnationCLient);

        float Amount =_ReadAmount(SourcClient);

        cout << "\nAre you sure you want to perform this transaction? ";
        char Answer = 'n';
        cin >> Answer;

        if (Answer=='Y'||Answer=='y')
        {

            if (SourcClient.Transfer(Amount, DestnationCLient))
            {
                cout << "\nAmount Transfer Successfully.\n";
                cout << "\nNew Balance Is: ";
            }
            else
            {
                cout << "\nTransfer Failed \n";
            }
       

        }
        _PrintClient(SourcClient);
        _PrintClient(DestnationCLient);

	}

};

