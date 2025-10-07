/*-------------------------------------------------------------------------------
====================== PROJECT 1 : ADDRESS BOOK =============================== 
-------------------------------------------------------------------------------

Name        : DHEERAJ H K

Start Date  : 15 - 09 - 2025
End Date    : 21 - 09 - 2025

Description : The Address Book Management System is a C-based application 
              designed to efficiently manage personal or organizational 
              contacts. The program provides core functionality for creating,
              viewing, searching, editing,and deleting contact information, 
              which is stored persistently in a CSV file.

-------------------------------------------------------------------------------

Sample Execution :-


=== <> Address Book Menu <> ===
1. Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Save contacts
7. Exit
Enter your choice: 1
Enter the details

1.Enter the Name :JiteshShrama
2.Enter the number :1234564325
3.Enter the email :Shrama@gmail.com
=== <> Contact details have been added Successfully <> ===

=== <> Address Book Menu <> ===
1. Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Save contacts
7. Exit
Enter your choice: 5

=== <> List All Contact Menu <> ===

1. List By Name
2. List By Number
3. List By Email
4. Default List
Enter Your Choise: 4
Name                          Number                  Email

Virat Kohli                   1818181818              vk18@gmail.com
Rohith Sharama                4545454545              shramar@gmail.com
K L Rahul                     1111111111              klr@gmail.com
AB De Velliers                1717171717              alien@gmail.com
Rajat Patidar                 1234578901              rajat@gmmail.com
TimDavid                      1234561234              timdavid@gmail.com
HardikPandya                  1012345678              pandya@gmail.com
Jitesh Shrama                 1234321234              jitesh@gmail.com
JoshHazlewood                 1234564325              hazlewood@gmail.com

=== <> Address Book Menu <> ===
1. Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Save contacts
7. Exit
Enter your choice: 6
Saving and Exiting...

-------------------------------------------------------------------------------*/
#include <stdio.h>
#include "contact.h"

int main() {
  int choice,sortChoice;
  AddressBook addressBook;//Function Declaration
  initialize(&addressBook); // Initialize the address book

  do {
    printf("\n------------------------Address Book Menu----------------------\n");//Menu for the User
    printf("1. Create contact\n");//To create the Contact
    printf("2. Search contact\n");//To search the Contact
    printf("3. Edit contact\n");//To Edit the Contact
    printf("4. Delete contact\n");//To Delete the Contact
    printf("5. List all contacts\n");//To List all the Contacts
    printf("6. Save contacts\n");//To Save the Contacts		
    printf("7. Exit\n");//Exit From the Menu
    printf("Enter your choice: ");//choice needs to be entered
    scanf("%d", &choice);

    switch (choice)
    {
      case 1:
        createContact(&addressBook);//CreateContact Function
        break;
      case 2:

        if(!searchContact(&addressBook))//Search Contact Function
        {
          printf("Data Not found\n");//If the data is not present
        }

        break;
      case 3:
        editContact(&addressBook);//Edit Contact Function
        break;
      case 4:
        deleteContact(&addressBook);//Delete Contact Function
        break;
      case 5:
        printf("\nList All Contact Menu :\n");//Listing all the Contacts
        printf("1. List By Name\n");//List By Name
        printf("2. List By Number\n");//List By Number
        printf("3. List By Email\n");//List by email
        printf("4. Default List \n");//List by default
        printf("Enter Your Choise: ");//your choice needs to be enetred
        scanf("%d",&sortChoice);
        listContacts(&addressBook, sortChoice);//fuction for listing the contacts
        break;
      case 6:
        printf("Saving and Exiting...\n");//Save the Contact
        //saveContactsToFile(&addressBook);
        break;
      case 7:
          printf("Thank You,Exiting....\n");//Exit from the menu
          break;
      default:
        printf("Invalid choice. Please try again.\n");//Invalid Choice
    }
  } while (choice != 7);

  return 0;
}

