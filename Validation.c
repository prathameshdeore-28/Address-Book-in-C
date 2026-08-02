#include "Validation.h"
#include<string.h>
#include<ctype.h>


int ValidatePhoneNumber(AddressBook* addressBook, char* str)
{
    for(int i = 0; i < 10; i++)
    {
        if(!(str[i] >= '0' && str[i] <= '9'))
        return 3;
    }
    
    if(strlen(str) != 10)
    return 0;

    else if (!(chkDupicate(addressBook, str, 1)))
    return 2;
    

    

    return 1;

}

int ValidateEmailAddress(AddressBook* addressBook, char* str)
{
    short PositionofAT = 0;
    short CountofAT = 0;
    char PresenceOfSpace = 0;
    char CharInbetween = 0;
    short PositionofDot = 0;
    short CountofDot = 0;
    short CountOfDotAfterAT = 0;
    char WrongPosOfChars = 0;
    char ContiniousDitection = 0;
    char InvalidChar = 0;  
    char DotFoundImidiatebeforeAt = 0;
    

    //Chk For Validation Loop
    int n = strlen(str);
    for(int i = 0; i < n; i++)
    {
        if(!((str[i] >= 'a' && str[i] <= 'z') || (str[i] >= 'A' && str[i] <= 'Z') || (str[i] >= '0' && str[i] <= '9') || str[i] == '@' || str[i] == '.' || str[i] == '_'))
        {
            InvalidChar = 1;
            break;
        }

        if(i == n - 1)
        {
            if(str[i] == '@' || str[i] == '.')
            WrongPosOfChars = 1;
        }

        if(str[i] == '@')
        {
            if(CountofAT == 0)
            {
                PositionofAT = i;
            }

            if(++CountofAT > 1)
            break;

            if(i > 0 && str[i - 1] == '.')
            {
                DotFoundImidiatebeforeAt = 1;
                break;
            }

           


        }

        if(str[i] == '.')
        {
            if(i < n - 1 && str[i + 1] == '.')
            {
                ContiniousDitection = 1;
                break;
            }

            if(CountofDot == 0)
            {
                PositionofDot = i;
            }

            
            CountofDot++;
        }

        if(CountofAT == 1 && CountOfDotAfterAT == 0)
        {
            if(tolower(str[i]) >= 'a' && tolower(str[i]) <= 'z')
            CharInbetween = 1;

        }

        if(CountofAT == 1 && str[i] == '.')
        {
            CountOfDotAfterAT++;
        }
        

        if(str[i] == ' ')
        {
            PresenceOfSpace = 1;
            break;
        }
        
    }

    //Validation Part

    if(chkDupicate(addressBook, str, 2) == 0)
    return 0;

    if(InvalidChar)
    return 2;

    if(CountofAT != 1)
    return 6;

    if(CountOfDotAfterAT < 1)
    return 10;

    if(ContiniousDitection)
    return 3;

    if(WrongPosOfChars)
    return 4;

    if(CharInbetween == 0)
    return 5;

    

    if(DotFoundImidiatebeforeAt == 1)
    return 7;

    if(PositionofAT == 0)
    return 8;

    

    if(PositionofDot == 0)
    return 9;

    

    



   return 1;

}

int chkDupicate(AddressBook* temp, char* str, int i)
{
    
    if(i == 1)
    for(int i = 0; i < temp ->contactCount; i++)
    {
        if(!(strcmp(str, temp ->contacts[i].phone )))
        return 0;
    }

    else if(i == 2)
    {
        for(int i = 0; i < temp ->contactCount; i++)
        {
           if(!(strcmp(str, temp ->contacts[i].email )))
           return 0;
        }
    }

    return 1;
}