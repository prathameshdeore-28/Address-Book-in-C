#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "Validation.h"


void Alarms(int reasult, int ChkWhat)
{  //Reasult is status indicatinf specific fault.
    //Chkwhat indicates fault perticularly for email or phone no.
    if(ChkWhat == 1)   // 1 for email, 2 for Phone Number
    switch(reasult)  //Reasult contains the Specific number indicating specific Fault Occured
    {
        case 0:
        {     //Reasult = 0 : - When user enters Duplicate Entry of email
            printf("**************************************************************\n");
            printf("Duplicate Email Address Found\n");
            printf("**************************************************************\n");
            break;
        }

        case 2:
        {
            //Reasult = 2 : - When user enters Invalis Char Entry of email
            printf("**************************************************************\n");
            printf("Invalid Charactors Found in Email address\n");
            printf("**************************************************************\n");
            break;
        }

        case 3:
        {
            printf("**************************************************************\n");
            printf("Continous Dot Detection Found in EmailAddress\n");
            printf("**************************************************************\n");
            break;
        }

        case 4:
        {
            printf("**************************************************************\n");
            printf("Position of charactor @/. is Wrong\n");
            printf("**************************************************************\n");
            break;
        }

        case 5:
        {
            printf("**************************************************************\n");
            printf("No Charactor Found in between @ and .\n");
            printf("**************************************************************\n");
            break;
        }
        case 6:
        {
            printf("**************************************************************\n");
            printf("Either multiple or No @ found in email u entered\n");
            printf("**************************************************************\n");
            break;
        }

        case 7:
        {
            printf("**************************************************************\n");
            printf("found @ imidiate after . char\n");
            printf("**************************************************************\n");
            break;
        }

        case 8:
        {
            printf("**************************************************************\n");
            printf(" '@' found at First Position\n");
            printf("**************************************************************\n");
            break;
        }

        case 9:
        {
            printf("**************************************************************\n");
            printf(" '.' found at First Position\n");
            printf("**************************************************************\n");
            break;
        }

        case 10:
        {
            printf("**************************************************************\n");
            printf("No '.' Detected after '@'\n");
            printf("**************************************************************\n");
            break;
        }
    }

    else if(ChkWhat == 2)
    switch(reasult)
    {
        case 0:
        {
            printf("******************************************\n");
            printf("Length of the Phone Number is not correct\n");
            printf("******************************************\n");
            break;
        }

        case 2:
        {
            printf("******************************************\n");
            printf("Dupicate phone number Spoted in a List\n");
            printf("******************************************\n");
            break;
        }

        case 3:
        {
             printf("**************************************************************\n");
             printf("Invalid Mob Number Entered\n");
             printf("**************************************************************\n");
            break;
        }
    }

    printf("Try Again\n");
}


void listContacts(AddressBook *addressBook) 
{

    printf("---------------------------------------------------------------------------------\n");
    printf("%-30s | %-30s | %-15s\n", "Name", "Mail Id", "Phone No");
    printf("---------------------------------------------------------------------------------\n");

    // 2. Loop through and print rows
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%-30s | %-30s | %-15s\n", 
               addressBook->contacts[i].name, 
               addressBook->contacts[i].email, 
               addressBook->contacts[i].phone);
    }
    
    printf("---------------------------------------------------------------------------------\n\n");
    
}

void initialize(AddressBook *addressBook) {
   
    loadContactsFromFile(addressBook);
    
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    char name[70];
    char Email[100];
    char MobNo[15];
    char ch;
    printf("Enter the Details\n");
    printf("Enter Name \n");
    ch = getchar();
    scanf("%[^\n]",name);
    ch = getchar();
    printf("Enter Email Address \n");
    scanf("%[^\n]",Email);
    ch = getchar();
    printf("Enter Mob Number \n");
    scanf("%[^\n]",MobNo);
    ch = getchar();

    int PhoneValidatationStatus =  ValidatePhoneNumber(addressBook, MobNo);
    int EmailValidationStatus = ValidateEmailAddress(addressBook, Email);

    
    if(PhoneValidatationStatus == 1 && EmailValidationStatus == 1)
    {
    strcpy(addressBook ->contacts[addressBook->contactCount].name, name);
    strcpy(addressBook ->contacts[addressBook->contactCount].email, Email);
    strcpy(addressBook ->contacts[addressBook->contactCount].phone, MobNo);

    addressBook->contactCount++;

     printf("******************************************\n");
     printf("Contact Created\n");
     printf("******************************************\n");

    }
    else if(PhoneValidatationStatus != 1)
    {
        Alarms(PhoneValidatationStatus, 2);
    }
    else if(EmailValidationStatus != 1)
    {
        Alarms(EmailValidationStatus, 1);
    }



    
}

int searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
    char ch;
    printf("How u want to Search\n");
   
    printf("Press 1 to Search by Name\n");
    
    printf("Press 2 to Search by Email Address\n");
    
    printf("Press 3 to Search by Phone Number\n");
    

    int choice;
    scanf("%d", &choice);
    
    if((choice >= 1 && choice <= 3))
   
    switch(choice)
    {
        case 1:
        {
            char name_[70];
            printf("Enter Name to search :- ");
            ch = getchar();
            scanf("%[^\n]",name_);
            ch = getchar();
            //printf("%s",name_);
            int i;
            int flag = 0;
            for(i = 0; i < addressBook ->contactCount; i++)
            {
               //printf("%s == %s\n",addressBook ->contacts[i].name, name);
                if(strcmp(addressBook ->contacts[i].name, name_))
                {
                    //printf("Hello ");
                    continue;
                }
                else
                {
                   flag = 1;
                   printf("**********************************************************************\n");
                   printf("%d)   Name      :-   %s\n",i, addressBook->contacts[i].name);
                   printf("      Mail Id   :-   %s\n",addressBook ->contacts[i].email);
                   printf("      Phone No  :-   %s\n",addressBook->contacts[i].phone);
                   printf("**********************************************************************\n");
                }
                
            }

            if(flag)
            {
               // printf("Test1");
                return 1;
                    
            }

            printf("Contact Not Found\n");

            break;
        }

        case 2 :
        {
            char Email[100];
            printf("Enter Email Address to search");
            ch = getchar();
            scanf("%[^\n]",Email);
            ch = getchar();
            int i;
            int flag = 0;
            for(i = 0; i < addressBook ->contactCount; i++)
            {
               //printf("%s == %s\n",addressBook ->contacts[i].name, name);
                if(strcmp(addressBook ->contacts[i].email, Email))
                {
                    //printf("Hello ");
                    continue;
                }
                else
                {
                   flag = 1;
                    printf("Contact Found..!\n\n");
                    printf("**********************************************************************\n");
                    printf("%d)  Name      :-   %s\n",i, addressBook->contacts[i].name);
                    printf("     Mail Id   :-   %s\n",addressBook ->contacts[i].email);
                    printf("     Phone No  :-   %s\n",addressBook->contacts[i].phone);
                    printf("**********************************************************************\n");
            
                }
                
            }

            if(flag)
            {
                   return 1;
            }
           
            printf("Contact Not Found\n");
            break;
        }

        case 3:
        { 
            
            char Mob[15];
            printf("Enter Mobile Number  to search");
            ch = getchar();
            scanf("%[^\n]",Mob);
            ch = getchar();
            int i;
            int flag = 0;
            for(i = 0; i < addressBook ->contactCount; i++)
            {
               //printf("%s == %s\n",addressBook ->contacts[i].name, name);
                if(strcmp(addressBook ->contacts[i].phone, Mob))
                {
                    //printf("Hello ");
                    continue;
                }
                else
                {
                   flag = 1;
                   printf("**********************************************************************\n");
                   printf("%d)   Name      :-   %s\n", i,addressBook->contacts[i].name);
                   printf("      Mail Id   :-   %s\n",addressBook ->contacts[i].email);
                   printf("      Phone No  :-   %s\n",addressBook->contacts[i].phone);
                   printf("**********************************************************************\n");
                }
                
            }

            if(flag)
            {
                    return 1;
            }

            printf("Contact Not Found\n");
            
            
            break;

        }

       
    }

     return 0;



}

void editContact(AddressBook *editDetail)
{
 
    int choice;
    int UserSelect;
    int ch;
    int Status;
    int attempcnt = 0;
    int consent = 0;
    int redflag;
    do
    {
       consent = 0;
       attempcnt++;
       redflag = 0;
       int x = searchContact(editDetail);
       
       if(x == 0)
       redflag = 1;

       if(redflag == 0)
       {
          printf("Enter the index number of contact to edit :- ");
          scanf("%d", &choice);
          ch = getchar();
    
          if(!(choice >= 0 && choice <= editDetail->contactCount))
          {
             printf("Invalid Entry of Index Number\n");
             redflag = 1;
          }
      }

       if(redflag == 0)
       {
          printf("Enter Edit Option\n1. Edit by Name\n2. Edit by Email Address\n3. Edit by Phone number\n");
          scanf("%d",&UserSelect);
          ch = getchar();
          if(!(UserSelect >= 1 && UserSelect <= 3))
          {
             printf("Invalid Entry of Selection\n");
             redflag = 1;
          }
      }

      if(redflag == 0)
       switch(UserSelect)
       {
          case 1:
          {
            Status = 1;
            char name[70];
            printf("Enter the Name :- ");
            scanf("%[^\n]", name);
            ch = getchar();
            strcpy(editDetail ->contacts[choice].name, name);
            printf("Edit Success..!\n");

            break;
          }

         case 2:
         {
            char email[70];
            printf("Enter the email address :-");
            scanf("%[^\n]", email);
            ch = getchar();
            Status = ValidateEmailAddress(editDetail, email);
            if(Status == 1)
            {
                strcpy(editDetail ->contacts[choice].email, email);
                printf("Edit Success..!\n");
            }
            else
            {
                Alarms(Status, 1);
            }
           

            break;
         }

        case 3:
        {
            char mob[15];
            printf("Enter the mobile number\n");
            scanf("%[^\n]", mob);
            ch = getchar();
            Status = ValidatePhoneNumber(editDetail, mob);
            if(Status == 1)
            {
                strcpy(editDetail -> contacts[choice].phone, mob);
                printf("Edit Success..!\n");
            }
            else
            {
                Alarms(Status, 2);
            }

            break;
        }
    }

    if(attempcnt <= 2 && (redflag == 1 ||  Status != 1))
    {
        printf("Invalid Entry..!,\nwant to try again then press 1 else press 0\n");
        scanf("%d", &consent);
    }

}while(consent == 1 && attempcnt <= 2);
   
   if(redflag == 1 || Status != 1)
   printf("try after some time.....!\n");
    
}

void deleteContact(AddressBook *RemoveContact)
{
    int status;
    int choice;

	status = searchContact(RemoveContact);
    
    if(status == 0)
    {
        printf("\ntry again\n");
        return;
    }
    printf("Enter the index no. of the contact to delete\n");
    scanf("%d", &choice);

    if(choice >= 0 && choice <= RemoveContact ->contactCount)
    {
       for(int i = choice; i < RemoveContact ->contactCount - 1; i++)
        {
            RemoveContact -> contacts[i] = RemoveContact -> contacts[i + 1];
        }

        RemoveContact ->contactCount--;

        printf("Contact Deleted\n");
    }

    else
    printf("Enter valid Index Number\n");

    return;
}
