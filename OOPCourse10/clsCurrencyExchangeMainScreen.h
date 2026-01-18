#pragma once
#include<iostream>
#include<iomanip>
#include"clsScreen.h"
#include"clsInputValidate.h"
#include "clsCurrency.h"
#include"clsCurrenciesListScreen.h"
#include"clsFindCurrencyScreen.h"
#include"clsUpdateCurrencyRateScreen.h"
#include "clsCurrencyCalculatorScreen.h"

class clsCurrencyExchangeMainScreen :protected clsScreen
{

private:

	enum enCureency
	{
		eListCurrency = 1, eFindCurrency = 2,
		 eUpdateUsers = 3, eCurrencyCalculator = 4, 
		 eMMainMenue = 5,

	};


	static short ReadCurrencyOption()
	{
		short ReadM = 0;
		cout << setw(37) << left << " " << "Choose what do you want to do ? [1 to 5] ? ";
		ReadM = clsInputValidate::ReadShortNumberBetween(1, 5);

		return ReadM;
	}

	static void _GoToBackCurrencyMenue()
	{
		cout << "\n\nPress an key to go back to Manage Users Secrren...";
		system("pause>0");
		ShowCurrencyExtchangeScrren();
	}


	static void _ShowListCurrencySecrren()
	{
		//cout << "\nList Currency Secreen will be here...";
		clsCurrenciesListScreen::ShowCurrenciesList();
	}

	static void _ShowFindCurrencyScreen()
	{
		//cout << "\nFind Currency Secreen will be here...";
		clsFindCurrencyScreen::ShowFindCurrencyScreen();
	}

	
	static void _ShowUpdateCurrencyScreen()
	{
		//cout << "\nUpdate Currency Secreen will be here...";
		clsUpdateCurrencyRateScreen::ShowUpdateRateScreen();

	}

	static void _ShowCurrencyCalculator()
	{
		//cout << "\nCurrency Calculator Secreen will be here...";
		clsCurrencyCalculatorScreen::ShowCUrrencyCalculatorScreen();

	}


	static void _PermormCurrencyOptaion(enCureency ManageUsers)
	{
		switch (ManageUsers)
		{
		case enCureency::eListCurrency:
		{
			system("cls");
			_ShowListCurrencySecrren();
			_GoToBackCurrencyMenue();
			break;
		}

		case enCureency::eFindCurrency:
		{
			system("cls");
			_ShowFindCurrencyScreen();
			_GoToBackCurrencyMenue();
			break;
		}

		case enCureency::eUpdateUsers:
		{
			system("cls");
			_ShowUpdateCurrencyScreen();
			_GoToBackCurrencyMenue();
			break;
		}

		case enCureency::eCurrencyCalculator:
		{
			system("cls");
			_ShowCurrencyCalculator();
			_GoToBackCurrencyMenue();
			break;
		}

		case enCureency::eMMainMenue:
		{
			system("cls");
		}
		}
	}


public:


	static void ShowCurrencyExtchangeScrren()
	{
		/*
		if (!_CheckAccsseRight(clsUser::enMainMenuePermissions::pManageUser))
		{
			return;
		}*/

		system("cls");
		_DrawScreenHeader("Currency Secreen");
		cout << setw(37) << left << " " << "==================================================\n";
		cout << setw(37) << left << " " << "\t\tCurrency Menue\n";
		cout << setw(37) << left << " " << "==================================================\n";
		cout << setw(37) << left << " " << "\t[1]  List Currencies.\n";
		cout << setw(37) << left << " " << "\t[2] Find Currency.\n";
		cout << setw(37) << left << " " << "\t[3] Update Cuerrncy.\n";
		cout << setw(37) << left << " " << "\t[4] Currency Calculator .\n";
		cout << setw(37) << left << " " << "\t[5] Main Menue.\n";
		cout << setw(37) << left << " " << "==================================================\n";

		_PermormCurrencyOptaion(enCureency(ReadCurrencyOption()));

	}
};

