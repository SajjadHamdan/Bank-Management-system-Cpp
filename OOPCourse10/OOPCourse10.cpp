#include <iostream>
#include "clsLoginScreen.h"

int main()

{
    while (true)
    {
        if (!clsLoginScreen::ShowLogginScreen())
        {
            break;
        }
        

    }


    system("pause>0");
    return 0;
}