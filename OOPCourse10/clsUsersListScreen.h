#pragma once
#include <iostream>
#include<iomanip>
#include"clsScreen.h"
#include"clsUser.h"
using namespace std;

class clsUsersListScreen :protected clsScreen
{
private:
    static void _PrintUserRecordLine(clsUser User)
    {

        cout << setw(8) << left << "" << "| " << setw(15) << left << User.UserName;
        cout << "| " << setw(20) << left << User.FullName();
        cout << "| " << setw(12) << left << User.Phone;
        cout << "| " << setw(20) << left << User.Email;
        cout << "| " << setw(10) << left << User.Passwored;
        cout << "| " << setw(12) << left << User.Permission;

    }

public:


    static void ShowUsersList()
    {


        vector <clsUser> vUser = clsUser::GetUsersList();
        string Title = "\t  User List Screen";
        string SubTitle = "\t    (" + to_string(vUser.size()) + ") User(s).";

        _DrawScreenHeader(Title, SubTitle);


        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        cout << setw(8) << left << "" << "| " << left << setw(15) << "UserName";
        cout << "| " << left << setw(20) << "User Name";
        cout << "| " << left << setw(12) << "Phone";
        cout << "| " << left << setw(20) << "Email";
        cout << "| " << left << setw(10) << "Password";
        cout << "| " << left << setw(12) << "Permission";
        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        if (vUser.size() == 0)
            cout << "\t\t\t\tNo Clients Available In the System!";
        else

            for (clsUser U : vUser)
            {

                _PrintUserRecordLine(U);
                cout << endl;
            }

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

    }

};

