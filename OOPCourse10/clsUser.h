#pragma once
#include<iostream>
#include<vector>
#include<iomanip>
#include"clsPerson.h"
#include<fstream>
#include"clsInputValidate.h"
#include"Global.h"
#include"clsUtil.h"

using namespace std;

class clsUser: public clsPerson
{
private:
    enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };
    enMode _Mode;

    string _UserName;
    string _Password;
    int _Permissions;
    bool _MarkedForDelete = false;

    static clsUser _ConvertLinetoUserToObject(string Line, string Seperator = "#//#")
    {
        vector<string> vUserData;
        vUserData = clsString::Split(Line, Seperator);

        return clsUser(enMode::UpdateMode, vUserData[0], vUserData[1], vUserData[2],
            vUserData[3], vUserData[4], clsUtil::DecryptText(vUserData[5]), stod(vUserData[6]));

    }


    struct stLoginRegisterRecord;
     static stLoginRegisterRecord _ConvertLoginRegisterLineTorecord(string Line, string Seperator = "#//#")
    {
         stLoginRegisterRecord LoginRegisterRecord;
        vector<string> vLoginRegisterData;
        vLoginRegisterData = clsString::Split(Line, Seperator);

        LoginRegisterRecord.DateTime = vLoginRegisterData[0];
        LoginRegisterRecord.UserName = vLoginRegisterData[1];
        LoginRegisterRecord.Password =  vLoginRegisterData[2];
        LoginRegisterRecord.Permission =stoi(vLoginRegisterData[3]);

         return LoginRegisterRecord;
    }

    static string _ConverUserToObjectToLine(clsUser User, string Seperator = "#//#")
    {

        string stClientRecord = "";
        stClientRecord += User.FirstName + Seperator;
        stClientRecord += User.LastName + Seperator;
        stClientRecord += User.Email + Seperator;
        stClientRecord += User.Phone + Seperator;
        stClientRecord += User.UserName + Seperator;
        stClientRecord +=clsUtil::EncrytptText(User.Passwored) + Seperator;
        stClientRecord += to_string(User.Permission);

        return stClientRecord;

    }

    static  vector <clsUser> _LoadUsersDataFromFile()
    {

        vector <clsUser> vUsers;

        fstream MyFile;
        MyFile.open("Users.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {

            string Line;


            while (getline(MyFile, Line))
            {

               clsUser User = _ConvertLinetoUserToObject(Line);

                vUsers.push_back(User);
            }

            MyFile.close();

        }

        return vUsers;

    }

    static void _SaveUsersDataToFile(vector <clsUser> vUsers)
    {

        fstream MyFile;
        MyFile.open("Users.txt", ios::out);//overwrite

        string DataLine;

        if (MyFile.is_open())
        {

            for (clsUser U : vUsers)
            {
                if (U.MarkedForDeleted() == false)
                {
                    //we only write records that are not marked for delete.  
                    DataLine = _ConverUserToObjectToLine(U);
                    MyFile << DataLine << endl;

                }

            }

            MyFile.close();

        }

    }

    void _Update()
    {
        vector <clsUser> vUsers;
        vUsers = _LoadUsersDataFromFile();

        for (clsUser& U : vUsers)
        {
            if (U.UserName ==UserName)
            {
                U = *this;
                break;
            }

        }

        _SaveUsersDataToFile(vUsers);

    }

    void _AddNew()
    {

        _AddDataLineToFile(_ConverUserToObjectToLine(*this));
    }

    void _AddDataLineToFile(string  stDataLine)
    {
        fstream MyFile;
        MyFile.open("Users.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {

            MyFile << stDataLine << endl;

            MyFile.close();
        }

    }

    static clsUser _GetEmptyUserObject()
    {
        return clsUser(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }

     string PrepareLogInRecord(string Seperator = "#//#")
    {

        string stClientRecord = "";
        stClientRecord = clsDate::GetSystemDateToString() + Seperator;
        stClientRecord += UserName + Seperator;
        stClientRecord += clsUtil::EncrytptText(Passwored) + Seperator;
        stClientRecord += to_string(Permission);

        return stClientRecord;

    }

public:

    enum enMainMenuePermissions {
        eAll = -1, pListClients = 1, pAddNewClient = 2, pDeletClinet = 4,
        pUpdateClient = 8, pFindClient = 16, pTransaction = 32, pManageUser = 64,pLogin=128
    };

    struct stLoginRegisterRecord
    {
        string DateTime;
        string UserName;
        string Password;
        int  Permission;
    };

    clsUser(enMode Mode, string FirstName, string LastName, string Email, 
        string Phone, string UserName, string Password, int Permission) :
        clsPerson(FirstName, LastName, Email, Phone)
    {
        _Mode = Mode;
        _UserName = UserName;
        _Password = Password;
        _Permissions = Permission;

    }

    bool IsEmpty()
    {
        return (_Mode == enMode::EmptyMode);
    }

    bool MarkedForDeleted()
    {
        return _MarkedForDelete;
    }

    string GetUserName()
    {
        return _UserName;
    }

    void SetUserName(string UserName)
    {
        _UserName = UserName;
    }
    __declspec(property(get = GetUserName, put = SetUserName))string UserName;


    void SetPasswored(string Password)
    {
        _Password = Password;
    }

    string GetPasswored()
    {
        return _Password;
    }
    __declspec(property(get = GetPasswored, put = SetPasswored))string Passwored;


    void SetPermission(int Permission)
    {
        _Permissions = Permission;
    }

    int GetPermission()
    {
       return _Permissions;
    }

    __declspec(property(get = GetPermission, put = SetPermission))int Permission;


    static clsUser Find(string UserName)
    {


        fstream MyFile;
        MyFile.open("Users.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsUser User = _ConvertLinetoUserToObject(Line);
                if (User.UserName == UserName)
                {
                    MyFile.close();
                    return User;
                }

            }

            MyFile.close();

        }

        return _GetEmptyUserObject();
    }

    static clsUser Find(string UserName, string Password)
    {



        fstream MyFile;
        MyFile.open("Users.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsUser User = _ConvertLinetoUserToObject(Line);
                if (User.UserName == UserName && User.Passwored == Password)
                {
                    MyFile.close();
                    return User;
                }

            }

            MyFile.close();

        }
        return _GetEmptyUserObject();
    }


    enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1, svFaildAccountNumberExists = 2 };

    enSaveResults Save()
    {

        switch (_Mode)
        {
        case enMode::EmptyMode:
        {
            if (IsEmpty())
            {

                return enSaveResults::svFaildEmptyObject;

            }

        }

        case enMode::UpdateMode:
        {


            _Update();

            return enSaveResults::svSucceeded;

            break;
        }

        case enMode::AddNewMode:
        {
            //This will add new record to file or database
            if (clsUser::IsUserExist(_UserName))
            {
                return enSaveResults::svFaildAccountNumberExists;
            }
            else
            {
                _AddNew();

                //We need to set the mode to update after add new
                _Mode = enMode::UpdateMode;
                return enSaveResults::svSucceeded;
            }

            break;
        }
        }



    }

    static bool IsUserExist(string UserName)
    {

        clsUser User1 = clsUser::Find(UserName);
        return (!User1.IsEmpty());
    }

    bool Delete()
    {
        vector <clsUser> vUser;
        vUser = _LoadUsersDataFromFile();

        for (clsUser& U : vUser)
        {
            if (U.UserName == _UserName)
            {
                U._MarkedForDelete = true;
                break;
            }

        }

       _SaveUsersDataToFile(vUser);

        *this = _GetEmptyUserObject();

        return true;

    }


    static clsUser GetAddNewUserObject(string UserName)
    {
        return clsUser(enMode::AddNewMode, "", "", "", "", UserName, "", 0);
    }

    static vector <clsUser> GetUsersList()
    {
        return _LoadUsersDataFromFile();
    }

    bool CheckAccessPermission(enMainMenuePermissions Permission)
    {
        if (this->Permission == enMainMenuePermissions::eAll)
            return true;

        if ((Permission & this->Permission) == Permission)
            return true;
        else
            return false;

    }

    void RegisterLogin()
    {
       string stDataLine = PrepareLogInRecord();

        fstream MyFile;
        MyFile.open("LoginRegister.txt", ios::out |ios::app);//overwrite

        if (MyFile.is_open())
        {
            //we only write records that are not marked for delete.  
           
            MyFile << stDataLine << endl;

            MyFile.close();

        }
    }

    static vector<stLoginRegisterRecord> GetLoginRehisterList()
    {
        vector<stLoginRegisterRecord>vLoginRegisterRecord;
        fstream MyFile;

        MyFile.open("LoginRegister.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            stLoginRegisterRecord LoginRegisterRecord;
            while (getline(MyFile,Line))
            {
                LoginRegisterRecord = _ConvertLoginRegisterLineTorecord(Line);
                vLoginRegisterRecord.push_back(LoginRegisterRecord);
            }
            MyFile.close();
           
        }

        return vLoginRegisterRecord;
    }
};

