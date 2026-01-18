#pragma once
#include <iostream>
#include"Global.h"
#include"clsUser.h"
#include"clsDate.h"

using namespace std;

class clsScreen
{
protected:
    static void _DrawScreenHeader(string Title, string SubTitle = "")
    {
        cout << "\t\t\t\t\t______________________________________";
        cout << "\n\n\t\t\t\t\t  " << Title;
        if (SubTitle != "")
        {
            cout << "\n\t\t\t\t\t  " << SubTitle;
        }
        cout << "\n\t\t\t\t\t______________________________________\n\n";
        cout << "\t\t\t\t\tUser:" << CurrentUser.UserName;
        cout << "\n\t\t\t\t\t" << clsDate::DateToString(clsDate()) << endl;

       /* clsDate Date = clsDate::GetSystemDate();
        cout << "\n\t\t\t\t\t" << Date.Day << "/" << Date.Month << "/" << Date.Year << endl;;*/

    }
    static bool _CheckAccsseRight(clsUser::enMainMenuePermissions Permissions)
    {

        if(!CurrentUser.CheckAccessPermission(Permissions))
        {
            cout << "\t\t\t\t\t______________________________________";
            cout << "\n\n\t\t\t\t\t Accesse Denied! Contact Your Admin ";
            cout << "\n\t\t\t\t\t______________________________________";


            return false;
        }
        else
        {
            return true;
        }
       
    }


};

