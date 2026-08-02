#include <stdio.h>
#include<stdlib.h>
#include "file.h"

/*In this file Function Definations of File related functions has been done
during the start of the program we load the alredy existing contacts from Contacts.csv into array
and after doing all modifications or changes Updated contacts will be saved back to the File*/

void saveContactsToFile(AddressBook *addressBook) {
    FILE* ptr;
    ptr = fopen("Contacts.csv", "w+"); //Contacts.csv File will be loaded into memory and 
                                           //its memory address will be hold by ptr
    fprintf(ptr, "Contacts Count,");  //Header Content on top of File
    fprintf(ptr, "%d\n", addressBook -> contactCount); //Mentioniong contact cnt at start of file 
    fprintf(ptr, "Name,Email,Mob No.\n"); //Header Content --> Name | Email | Mob No
    //Below loop loads the actual Contact Information into the File
    for(int i = 0; i < addressBook ->contactCount; i++)
    {
        fprintf(ptr, "%s,%s,%s\n",addressBook -> contacts[i].name, addressBook -> contacts[i].email, addressBook -> contacts[i].phone);
    }
    fclose(ptr);//Closing the File in Write mode

    exit(0); //Once Contacts are Loaded exit the Runtime of code
}
//Below Function Loads the contact Initially at First start of the program into array
void loadContactsFromFile(AddressBook *addressBook) {
    FILE* ptr; //File Pointer
    char ch;
    int temp = 0;

    ptr = fopen("Contacts.csv", "r"); //Opening the File in read mode
    if(ptr == NULL) //Error Handling for File
    printf("Error Occur while Opening the File\n");
    if(getc(ptr) != EOF)//if File is Empty then load the contactcnt value 0 else load the Initial Contacts in array
    {                                
        rewind(ptr); // pointing file pointer at start of file
        while(getc(ptr) != ','); //reach at end of line 

        fscanf(ptr, "%d", &temp); //read the contactcnt value into temp

        fseek(ptr, 3, SEEK_CUR); //move ptr by three bytes

        while(getc(ptr) != '\n');  //skip the current line


        addressBook ->contactCount = temp;
        /*Below loop loads the inintail Contacts from File to array
        if file donts have any contact than cnt will remain 0*/
       for(int i = 0; i < addressBook -> contactCount; i++)
       {
          fscanf(ptr, "%[^,],%[^,],%[^\n]",addressBook->contacts[i].name, addressBook -> contacts[i].email, addressBook -> contacts[i].phone);
          fseek(ptr, 1, SEEK_CUR);
       }
    }
    
    else
    {
        addressBook ->contactCount = temp;
    }

   fclose(ptr);
}
