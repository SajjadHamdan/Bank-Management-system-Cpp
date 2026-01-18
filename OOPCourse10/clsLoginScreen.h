#pragma once
#include<iostream>
#include<iomanip>
#include"clsScreen.h"
#include"Global.h"
#include"clsMainScreen.h"

class clsLoginScreen :protected clsScreen
{
private:
	static bool _Login()
	{
		bool LoginFaild = false;
		string UserName, Password;
		short FaildLoginCount = 0;

		do
		{

			if (LoginFaild)
			{
				FaildLoginCount++;
				cout << "\n Invlaid UserName/Password!\n";
				cout << "You have " << 3 - FaildLoginCount << " Trial(s) to login \n\n";
				
			}
			if (FaildLoginCount == 3)
			{
				cout << "You are locked after 3 failed trials\n\n";
				return false;
			}

			cout << "\nEnter UserName ";
			cin >> UserName;

			cout << "\nEnter Password ";
			cin >> Password;

			CurrentUser = clsUser::Find(UserName, Password);
			LoginFaild = CurrentUser.IsEmpty();
			

			

		} while (LoginFaild);
		
		CurrentUser.RegisterLogin();
		clsMainScreen::ShowMainMenue();
		return true;
	}



public:


	static bool ShowLogginScreen()
	{

		system("cls");
		_DrawScreenHeader("\t  Login Screen");
		return _Login();

	}

};

