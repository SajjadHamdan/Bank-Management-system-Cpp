#pragma once
#include<iostream>
#include<iomanip>
#include"clsScreen.h"
#include"clsCurrency.h"
#include"clsInputValidate.h"
class clsFindCurrencyScreen:protected clsScreen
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

public:

    static void ShowFindCurrencyScreen()
    {
        /*
        if (!_CheckAccsseRight(clsUser::enMainMenuePermissions::pFindClient))
        {
            return;
        }*/
        _DrawScreenHeader("\tFind Client Screen");


        short Answer = 0;
        
        cout << "\nFind by : [1]Code or [2] Ccuntry? ";

        Answer = clsInputValidate::ReadShortNumberBetween(1, 2);

        if (Answer == 1)
        {
            string CurrencyCode;
            cout << "\nPlease Enter Currency Code: ";
            CurrencyCode = clsInputValidate::ReadString();
            while (!clsCurrency::IsCurrencyExist(CurrencyCode))
            {
                cout << "\nCurrency cod is not found, choose another one: ";
                CurrencyCode = clsInputValidate::ReadString();
            }

            clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);

            if (!Currency.IsEmpty())
            {
                cout << "\nCurrency Found :-)\n";
            }
            else
            {
                cout << "\nCurrency Was not Found :-(\n";
            }

            _PrintCurrency(Currency);
        }

        else
        {
            string CurrencyCountry;
            cout << "\nPlease Enter Currency Country: ";
            CurrencyCountry = clsInputValidate::ReadString();
            /*while (!clsCurrency::IsCurrencyExist(CurrencyCountry))
            {
                cout << "\nCurrency Country is not found, choose another one: ";
                CurrencyCountry = clsInputValidate::ReadString();
            }*/

            clsCurrency Currency = clsCurrency::FindByCountry(CurrencyCountry);

            if (!Currency.IsEmpty())
            {
                cout << "\nCountry Found :-)\n";
            }
            else
            {
                cout << "\nCCountry Was not Found :-(\n";
            }

            _PrintCurrency(Currency);
        }
        

    }

};

