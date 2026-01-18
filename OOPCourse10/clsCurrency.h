#pragma once
#include<iostream>
#include<iomanip>
#include"clsString.h"
#include"clsInputValidate.h"
#include<fstream>
class clsCurrency
{

private:
    enum enMode { EmptyMode = 0, UpdateMode = 1 };
    enMode _Mode;
    string _Country;
    string _CurrencyCode;
    string _CurrencyName;
    float _Rate;

    static clsCurrency _ConvertLineCurrencyToObject(string Line, string Seperator = "#//#")
    {
        vector<string> vCurrencyData;
        vCurrencyData = clsString::Split(Line, Seperator);

        return clsCurrency (enMode::UpdateMode, vCurrencyData[0], vCurrencyData[1], vCurrencyData[2],
               stod(vCurrencyData[3]));

    }

    static string _ConverCurrencyToObjectToLine(clsCurrency Currency, string Seperator = "#//#")
    {

        string stCurrencyRecord = "";
        stCurrencyRecord+= Currency.Country() + Seperator;
        stCurrencyRecord+= Currency.CurrencyCode() + Seperator;
        stCurrencyRecord += Currency.CurrencyName() + Seperator;
        stCurrencyRecord += to_string(Currency.Rate()) ;
       
      
        return stCurrencyRecord;

    }

    static  vector <clsCurrency> _LoadCurrencyDataFromFile()
    {

        vector <clsCurrency> vCurrency;

        fstream MyFile;
        MyFile.open("Currencies.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {

            string Line;


            while (getline(MyFile, Line))
            {

                clsCurrency Currency = _ConvertLineCurrencyToObject(Line);

                vCurrency.push_back(Currency);
            }

            MyFile.close();

        }

        return vCurrency;

    }

    static void _SaveCurrencyDataToFile(vector <clsCurrency> vCurrency)
    {

        fstream MyFile;
        MyFile.open("Currencies.txt", ios::out);//overwrite

        string DataLine;

        if (MyFile.is_open())
        {

            for (clsCurrency C : vCurrency)
            {
               
                    //we only write records that are not marked for delete.  
                    DataLine = _ConverCurrencyToObjectToLine(C);
                    MyFile << DataLine << endl;

                

            }

            MyFile.close();

        }

    }

    void _Update()
    {
        vector <clsCurrency> vCurrency;
        vCurrency = _LoadCurrencyDataFromFile();

        for (clsCurrency& C : vCurrency)
        {
            if (C.CurrencyCode() == CurrencyCode())
            {
                C = *this;
                break;
            }

        }

        _SaveCurrencyDataToFile(vCurrency);

    }

    static clsCurrency _GetEmptyUserObject()
    {
        return clsCurrency(enMode::EmptyMode, "", "", "", 0);
    }






public:

    clsCurrency(enMode Mode, string Country, string CurrencyCode, string CurrencyName, float Rate)
    {
        _Mode = Mode;
        _Country = Country;
        _CurrencyCode = CurrencyCode;
        _CurrencyName = CurrencyName;
        _Rate = Rate;

    }

    bool IsEmpty()
    {
        return (_Mode == enMode::EmptyMode);
    }

    string Country()
    {
        return _Country;
    }

    string CurrencyCode()
    {
        return _CurrencyCode;
    }

    string CurrencyName()
    {
        return _CurrencyName;
    }

    void UpdateRate(float Rate)
    {
        _Rate = Rate;
        _Update();
    }

    float Rate()
    {
        return _Rate;
    }

    static clsCurrency FindByCountry(string Country)
    {

        Country = clsString::UpperAllString(Country);

        fstream MyFile;
        MyFile.open("Currencies.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsCurrency Currency = _ConvertLineCurrencyToObject(Line);
                if (clsString::UpperAllString(Currency.Country()) == Country)
                {
                    MyFile.close();
                    return Currency;
                }

            }

            MyFile.close();

        }

        return _GetEmptyUserObject();
    }

    static clsCurrency FindByCode(string CurrencrCode)
    {

        CurrencrCode = clsString::UpperAllString(CurrencrCode);

        fstream MyFile;
        MyFile.open("Currencies.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsCurrency Currency = _ConvertLineCurrencyToObject(Line);
                if (clsString::UpperAllString(Currency.CurrencyCode()) == CurrencrCode)
                {
                    MyFile.close();
                    return Currency;
                }

            }

            MyFile.close();

        }

        return _GetEmptyUserObject();
    }


    static bool IsCurrencyExist(string CuurencyCode)
    {

       clsCurrency Currency = clsCurrency::FindByCode(CuurencyCode);
        return (!Currency.IsEmpty());
    }

    static vector <clsCurrency> GetCurrencyList()
    {
        return _LoadCurrencyDataFromFile();
    }

    float ConvertToUSD(float Amount)
    {
        return (float)(Amount / Rate());
    }

    float ConvertToOtherCurrency(float Amount, clsCurrency Currency2)
    {
        float AmountInUSD = ConvertToUSD(Amount);

        if (Currency2.CurrencyCode() == "USD")
        {
            return AmountInUSD;
        }
        else
        {
            return (float)(AmountInUSD * Currency2.Rate());
        }

    }

};

