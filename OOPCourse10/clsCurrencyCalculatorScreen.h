#pragma once
#include<iostream>
#include<iomanip>
#include"clsScreen.h"
#include"clsCurrency.h"
#include"clsInputValidate.h"
class clsCurrencyCalculatorScreen :protected clsScreen
{


private:


    static void _PrintCurrency(clsCurrency Currency, string Titale= "Currency Card:")
    {
        cout << endl << Titale << endl;
        cout << "\n___________________";
        cout << "\nfCountry        : " << Currency.Country();
        cout << "\nCurrency Code   : " << Currency.CurrencyCode();
        cout << "\nCurrency Name   : " << Currency.CurrencyName();
        cout << "\nRate            : " << Currency.Rate();

        cout << "\n___________________\n";
    }

   static clsCurrency _GetCurrancy(string Massage)
   {

       cout << Massage << endl;
      string CurrencyCode = clsInputValidate::ReadString();
       while (!clsCurrency::IsCurrencyExist(CurrencyCode))
       {
           cout << "\nCurrency cod is not found, choose another one: ";
           CurrencyCode = clsInputValidate::ReadString();
       }
       clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);

       return Currency;
   }



  static float _ReadAmount()
  {
      float Amount;
      cout << "\nPleas Enter Amount? ";
      cin>> Amount;
      return Amount;
  }
    

  static void _printClaculatorResult(float Amount, clsCurrency CurrencyFrom, clsCurrency CurrencyTo)
  {
      _PrintCurrency(CurrencyFrom, "Convert From");

      float AmountToUSD = CurrencyFrom.ConvertToUSD(Amount);

      cout << Amount << " " << CurrencyFrom.CurrencyCode() << " = " << AmountToUSD << "USD\n";

      if (CurrencyTo.CurrencyCode() == "USD")
      {
          return;
      }

      cout << "\nConvert From USD to :\n";

      _PrintCurrency(CurrencyTo, " TO");

      float AmmountInCurrencyTo = CurrencyFrom.ConvertToOtherCurrency(Amount, CurrencyTo);
      cout << Amount << " " << CurrencyFrom.CurrencyCode() << " = " << AmmountInCurrencyTo << CurrencyTo.CurrencyCode() << endl;

  }



public:

    static void ShowCUrrencyCalculatorScreen()
    {

        char Continue = 'y';

        while (Continue=='Y'||Continue=='y')
        {
            system("cls");

            _DrawScreenHeader("Currency Calculator Screen");

            clsCurrency CurrencyFrom = _GetCurrancy("Pleas enter currancy1 code");
            clsCurrency CurrencyTo = _GetCurrancy("Pleas enter currancy2 code");
            float Amount = _ReadAmount();

            _printClaculatorResult(Amount, CurrencyFrom, CurrencyTo);

            cout << "\n Do you want to perferm another calculator ? Y/N? ";
            cin >> Continue;

        }
    }
};

