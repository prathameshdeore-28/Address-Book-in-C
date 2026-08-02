/*Documentation has been written in Documentation.txt file kindly Go through that
to know the Functionality of code

Created by Prathamesh Bhaskar Deore
last Modifies on 01-03-2026, Sunday
*/

/*NOTE :- Do not Modify or change Contacts.csv File Manually it may lead to 
Information loss and can't Retrive data
 Contact.csv is just Considered as Database Backup
for storing the Contact info genrted by this Program*/


#include <stdio.h>
#include "contact.h"

int main() {
    int choice;               
    int sortChoice;
    AddressBook addressBook;  //go to contact.h to see the defination of addressbook
    initialize(&addressBook); // Initialize the address book, Initiall at start of program it loads all
    // contacts from file into array

    /*Asking user for a choice for performing operations
    on contacts this will be continue untill user stops i.e enters 7*/

    do {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");    //to Create Contact
        printf("2. Search contact\n");    //to Search Contact
        printf("3. Edit contact\n");      //to Edit the contact
        printf("4. Delete contact\n");    //to Delete the Contact
        printf("5. List all contacts\n"); //To Display the contacts in tbular Format
    	printf("6. Save & Exit\n");		  //to savethe contact in file and exit from Runtime
        printf("7. Exit\n");       // To exit {Note :- it will direct exit without saving to file}
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                createContact(&addressBook);  //Function Call for Create contact 
                break;                       //chk Contact.c for its Defination
            case 2:
                searchContact(&addressBook); //Function Call for Search contact chk Contact.c for its Defination
                break;                       ////chk Contact.c for its Defination
            case 3:
                editContact(&addressBook); //Function Call for Edit contact chk Contact.c for its Defination
                break;                      ////chk Contact.c for its Defination
            case 4:
                deleteContact(&addressBook); //Function Call to Del contact chk Contact.c for its Defination
                break;                     //chk Contact.c for its Defination
            case 5:          
                listContacts(&addressBook); //Function Call for Display contact chk Contact.c for its Defination
                break;                          //chk Contact.c for its Defination
            case 6:
                printf("Saving and Exiting...\n"); //Function Call for Saving contacts to file chk Contact.c for its Defination
                saveContactsToFile(&addressBook);        //chk Contact.c for its Defination
                break;
            default:
                printf("Invalid choice. Please try again.\n"); //Break the loop on wrong entry of choice
        }
      
    } while (choice != 7);
    
       return 0;
}
