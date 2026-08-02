#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100    //maximum 100 contacts can be stored


/* Following structure contains the Fields related to a contact
we can create, del, modify , save following fields of a contact i.e Name, Email, mob no.*/
typedef struct {        
    char name[50];    //Name of contact
    char phone[20];  //Phone No. of a contact
    char email[50]; //Email of a contact
          
} Contact;

typedef struct {
    Contact contacts[100];   //maximum 100 contacts can be created
    int contactCount;
   
} AddressBook;

/*Every contacts will contain Name, Email, Phone Number
Contact contacts[100] this array of struct Contact, hence evry
index of this array will contain all three fields name , email, mob no.*/

void createContact(AddressBook *addressBook);//Function creates the contact and stores it in curr index of array
int searchContact(AddressBook *addressBook);//Function searches the contacts as per the user choice
void editContact(AddressBook *addressBook);//Functions edits contact as per user choice and stores in array if valid
void deleteContact(AddressBook *addressBook);//Function Delete/ Removes the contact selected by user
void listContacts(AddressBook *addressBook);//Display all contacts in tabular format
void initialize(AddressBook *addressBook);//Initially loads all contact from file into array
void saveContactsToFile(AddressBook *AddressBook);//Save updated contacts in file and exits


#endif
