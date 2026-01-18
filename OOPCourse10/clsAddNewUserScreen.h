#pragma once
#include<iostream>
#include<iomanip>
#include"clsUser.h"
#include"clsScreen.h"


class clsAddNewUserScreen:protected clsScreen
{
private:
    static void _ReadUserInfo(clsUser& User)
    {
        cout << "\nEnter FirstName: ";
        User.FirstName = clsInputValidate::ReadString();

        cout << "\nEnter LastName: ";
        User.LastName = clsInputValidate::ReadString();

        cout << "\nEnter Email: ";
        User.Email = clsInputValidate::ReadString();

        cout << "\nEnter Phone: ";
        User.Phone = clsInputValidate::ReadString();

        cout << "\nEnter Passwored: ";
        User.Passwored= clsInputValidate::ReadString();

        cout << "\nEnter Permission: ";
        User.Permission = _ReadpermissionsToSet();
    }

    static void _PrintUser(clsUser User)
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << User.FirstName;
        cout << "\nLastName    : " << User.LastName;
        cout << "\nFull Name   : " << User.FullName();
        cout << "\nEmail       : " << User.Email;
        cout << "\nPhone       : " << User.Phone;
        cout << "\nAcc. Number : " << User.UserName;
        cout << "\nPassword    : " << User.Passwored;
        cout << "\nBalance     : " << User.Permission;
        cout << "\n___________________\n";

    }

   static int _ReadpermissionsToSet()
    {
        int permissions = 0;
        char Answer = 'n';

        cout << "Do you want to give full acces Y/N? ";
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y')
        {
            return -1;
        }

        cout << "Do you want to give acces to: ";

        cout << "Show Client Lest y/n? ";
        cin >> Answer;
        if (Answer == 'Y' || Answer == 'y')
        {
            permissions += clsUser::enMainMenuePermissions::pListClients;
        }

        cout << "Add Nwe Client  y/n? ";
        cin >> Answer;
        if (Answer == 'Y' || Answer == 'y')
        {
            permissions += clsUser::enMainMenuePermissions::pAddNewClient;
        }

        cout << "Delet Client  y/n? ";
        cin >> Answer;
        if (Answer == 'Y' || Answer == 'y')
        {
            permissions += clsUser::enMainMenuePermissions::pDeletClinet;
        }

        cout << "Update Client  y/n? ";
        cin >> Answer;
        if (Answer == 'Y' || Answer == 'y')
        {
            permissions += clsUser::enMainMenuePermissions::pUpdateClient;
        }

        cout << "Find Client  y/n? ";
        cin >> Answer;
        if (Answer == 'Y' || Answer == 'y')
        {
            permissions += clsUser::enMainMenuePermissions::pFindClient;
        }

        cout << "Transaction Client  y/n ?";
        cin >> Answer;
        if (Answer == 'Y' || Answer == 'y')
        {
            permissions += clsUser::enMainMenuePermissions::pTransaction;
        }

        cout << "Manager User Client Lest y/n ?";
        cin >> Answer;
        if (Answer == 'Y' || Answer == 'y')
        {
            permissions += clsUser::enMainMenuePermissions::pManageUser;
        }

        cout << "Show Login  y/n ?";
        cin >> Answer;
        if (Answer == 'Y' || Answer == 'y')
        {
            permissions += clsUser::enMainMenuePermissions::pLogin;
        }

        return permissions;
    }

public:

    static void ShowAddNewUserScreen()
    {

        _DrawScreenHeader("\t  Add New User Screen");

        string UserName = "";

        cout << "\nPlease Enter UserName: ";
        UserName = clsInputValidate::ReadString();
        while (clsUser::IsUserExist(UserName))
        {
            cout << "\nAccount Number Is Already Used, Choose another one: ";
            UserName = clsInputValidate::ReadString();
        }

        clsUser NewUser = clsUser::GetAddNewUserObject(UserName);


        _ReadUserInfo(NewUser);
        

        clsUser::enSaveResults SaveResult;

        SaveResult = NewUser.Save();

        switch (SaveResult)
        {
        case  clsUser::enSaveResults::svSucceeded:
        {
            cout << "\nAccount Addeded Successfully :-)\n";
            _PrintUser(NewUser);
            break;
        }
        case clsUser::enSaveResults::svFaildEmptyObject:
        {
            cout << "\nError account was not saved because it's Empty";
            break;

        }
        case clsUser::enSaveResults::svFaildAccountNumberExists:
        {
            cout << "\nError account was not saved because account number is used!\n";
            break;

        }
        }
    }
};

