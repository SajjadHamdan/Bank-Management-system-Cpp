#pragma once
#include<iostream>
#include<iomanip>
#include"clsScreen.h"
#include"clsCurrency.h"
#include"clsInputValidate.h"
class clsUpdateCurrencyRateScreen :protected clsScreen
{
private:

    static void _PrintCurrency(clsCurrency Currency)
    {
        cout << "\nCurrency Card:";
        cout << "\n___________________";
        cout << "\nfCountry        : " << Currency.Country();
        cout << "\nCurrency Code   : " << Currency.CurrencyCode();
        cout << "\nCurrency Name   : " << Currency.CurrencyName();
        cout << "\nRate            : " << Currency.Rate();

        cout << "\n___________________\n";
    }

    static short ReadUpdateRate()
    {
        cout << "\nEnter New Rate: ";
       return  (clsInputValidate::ReadFloatNumber());
    }

public:


    static void ShowUpdateRateScreen()
    {
        if (!_CheckAccsseRight(clsUser::enMainMenuePermissions::pUpdateClient))
        {
            return;
        }
        _DrawScreenHeader("\tUpdate Rate Screen");

        string CurrencyCode = "";

        cout << "\nPlease Enter Courency Code: ";
        CurrencyCode = clsInputValidate::ReadString();

        while (!clsCurrency::IsCurrencyExist(CurrencyCode))
        {
            cout << "\nCourrency Code is not found, choose another one: ";
            CurrencyCode = clsInputValidate::ReadString();
        }

        clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);

        _PrintCurrency(Currency);

        cout << "\nAre you sure you want to update this Rate y/n? ";

        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {

            cout << "\n\nUpdate  Rate:";
            cout << "\n____________________\n";


            
            Currency.UpdateRate(ReadUpdateRate());
            cout << "\nCurrency Rate Updat Successful \n";
             _PrintCurrency(Currency);


            

        }

    }
};

