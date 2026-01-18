#pragma once
#include <iostream>
#include"clsInputValidate.h"
#include"clsScreen.h"
#include"clsUsersListScreen.h"
#include"clsAddNewUserScreen.h"
#include"clsDeleteUserScreen.h"
#include "clsUpdateUserScreen.h"
#include"clsFindUserScreen.h"

class clsManageUsers :protected clsScreen

{
private:

	enum enCurrenty
	{
		eListCurrenty = 1, eAddNewUsers = 2,
		eDeleteUsers = 3, eUpdateUsers = 4,
		eFindUsers = 5, eMMainMenue = 6,

	};


	static short ReadManageUsersOption()
	{
		short ReadM = 0;
		cout << setw(37) << left << " " << "Choose what do you want to do ? [1 to 6] ? ";
		ReadM = clsInputValidate::ReadShortNumberBetween(1, 6);

		return ReadM;
	}

	static void _GoToBackManageUsersnMenue()
	{
		cout << "\n\nPress an key to go back to Manage Users Secrren...";
		system("pause>0");
		ShowManageUsersScrren();
	}

	static void _ShowListUsersSecrren()
	{
		/*cout << "\nList Users Secreen will be here...";*/
		clsUsersListScreen::ShowUsersList();
		
	}

	static void _ShowAddNewUsersScreen()
	{
		/*cout << "\nAdd New Users Secreen will be here...";*/
		clsAddNewUserScreen::ShowAddNewUserScreen();

	}

	static void _ShowDeleteUserScrren()
	{
		//cout << "\nDelete Users Secreen will be here...";
		clsDeleteUserScreen::ShowDeleteUserScreen();

	}

	static void _ShowUpdateUserScreen()
	{
		//cout << "\nUpdate Users Secreen will be here...";
		clsUpdateUserScreen::ShowUpdateUSerScreen();

	}

	static void _ShowFindUserScreen()
	{
		//cout << "\nFind Users Secreen will be here...";
		clsFindUserScreen::ShowFindUserScreen();

	}


	static void _PermormManageUsersOptaion(enCurrenty ManageUsers)
	{
		switch (ManageUsers)
		{
		case enCurrenty::eListCurrenty:
		{
			system("cls");
			_ShowListUsersSecrren();
			_GoToBackManageUsersnMenue();
			break;
		}

		case enCurrenty::eAddNewUsers:
		{
			system("cls");
			_ShowAddNewUsersScreen();
			_GoToBackManageUsersnMenue();
			break;
		}

		case enCurrenty::eDeleteUsers:
		{
			system("cls");
			_ShowDeleteUserScrren();
			_GoToBackManageUsersnMenue();
			break;
		}

		case enCurrenty::eUpdateUsers:
		{
			system("cls");
			_ShowUpdateUserScreen();
			_GoToBackManageUsersnMenue();
			break;
		}

		case enCurrenty::eFindUsers:
		{
			system("cls");
			_ShowFindUserScreen();
			_GoToBackManageUsersnMenue();
			break;
		}

		case enCurrenty::eMMainMenue:
		{
			system("cls");
		}
		}
	}


public:

	
	static void ShowManageUsersScrren()
	{
		if (!_CheckAccsseRight(clsUser::enMainMenuePermissions::pManageUser))
		{
			return;
		}

		system("cls");
		_DrawScreenHeader("Manage Users Secreen");
		cout << setw(37) << left<<" " << "==================================================\n";
		cout << setw(37) << left << " " << "\t\tManage Users Menue\n";
		cout << setw(37) << left << " " << "==================================================\n";
		cout << setw(37) << left << " " << "\t[1]  List Users.\n";
		cout << setw(37) << left << " " << "\t[2] Add New Users.\n";
		cout << setw(37) << left << " " << "\t[3] Delete Users.\n";
		cout << setw(37) << left << " " << "\t[4] Update Users.\n";
		cout << setw(37) << left << " " << "\t[5] Find Users.\n";
		cout << setw(37) << left << " " << "\t[6] Main Menue.\n";
		cout << setw(37) << left << " " << "==================================================\n";

		_PermormManageUsersOptaion(enCurrenty(ReadManageUsersOption()));

	}
};

