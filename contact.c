#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"

//Listing the Contacts
void listContacts(AddressBook *addressBook, int sortCriteria)//fuction to list the contacts
{
   
    // Sorting d addressBook->contactCountirectly on the contacts array
    for (int i = 0; i <  addressBook->contactCount - 1; i++)
     {
        for (int j = 0; j <  addressBook->contactCount-i-1; j++) 
        {
            int cmp = 0;

            switch (sortCriteria) {
                case 1: // Sort by Name
                    cmp = strcmp(addressBook->contacts[j].name, addressBook->contacts[j+1].name);
                    break;
                case 2: // Sort by Email
                    cmp = strcmp(addressBook->contacts[j].email, addressBook->contacts[j+1].email);
                    break;
                case 3: // Sort by Phone
                    cmp = strcmp(addressBook->contacts[j].phone,addressBook->contacts[j+1].phone); 
                    break;
                case 4: // Normal order (no sorting)
                    cmp = 0;
                    break;
            }

            // Swap if out of order (except for normal method)
            if (sortCriteria != 4 && cmp > 0)
            {
                Contact temp = addressBook->contacts[j];
                addressBook->contacts[j] = addressBook->contacts[j+1];
                addressBook->contacts[j+1] = temp;
            }
        }
    }

    // Printing contacts after sorting
    printf("------------------------Contacts List---------------------------\n");
    printf("%-5s %-25s %-15s %-30s\n","Index","Name","Phone.No","Email id");
    for (size_t i = 0; i <  addressBook->contactCount; i++) 
    {
        printf("%-5zu %-25s %-15s %-30s\n",i,addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }
    printf("------------------------End Of Contacts------------------------\n");
}

void initialize(AddressBook *addressBook)//Function for initialize
{
    // Load contacts from file during initialization (After files)
    addressBook->contactCount = 0;
    loadContactsFromFile(addressBook);//fuction to load contacts from file
     //loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) //Function to save and exit
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

//Create Contact
int createContact(AddressBook *addressBook)//Create Contact Function
{
    char name[20];
    char phone[12];
    char email[20];
  Contact *newcontact = &addressBook->contacts[addressBook->contactCount];
  printf("Enter name: ");//Create Name
  getchar();
  scanf("%[^\n]",name);
  int ret = validatename(name);//Validate the Name
  if(ret == -1)
  {
    printf("Invalid name!\n");//Name is wrong
    return -1;
  }

    printf("Enter phone: ");//Create the Phone Number
    scanf("%s",phone);
    ret = validatephone(phone,addressBook);//Validate Number
  if(ret == -1)
  {
    printf("Invalid Number!\n");//Phone number is Wrong
    return -1;
  }

    printf("Enter email: ");//Create EmailID
    scanf("%s",email);
    ret = validateemail(email,addressBook);//Validate Email
  if(ret == -1)
  {
    printf("Invalid email.Id!\n");//Email is Wrong
    return -1;
  }
  strcpy(addressBook->contacts[addressBook->contactCount].name,name);
  strcpy(addressBook->contacts[addressBook->contactCount].phone,phone);
  strcpy(addressBook->contacts[addressBook->contactCount].email,email);

  addressBook->contactCount++;
  printf("contact added successfully!\n");//Contact is Created Successfully
}
//Search Contact
int searchContact(AddressBook *addressBook) //search Contact Function
{
    /* Logic To Search The Contact */
    int opt;
    int c=-1;
    printf("1.Search by name\n");//Search by Name
    printf("2.Search by phone number\n");//Search by Number
    printf("3.Search by email id\n");//Search by mailID
    printf("Enter your choice: ");//choice of user
    scanf("%d", &opt);
        switch (opt)
        {
            case 1://first case to search by Name
            {
                char Name[20];
                printf("Enter the name: ");//Serach by Name
                getchar();
                scanf("%[^\n]", Name);
                int flag = 0;
                printf("\nContact found\n");//If the Contact is found 
                printf("%-5s %-25s %-15s %-30s\n","Index", "Name", "phone number", "email Id\n");
                for(size_t i = 0; i < addressBook -> contactCount; i++)
                {
                    if(strcmp(addressBook->contacts[i].name, Name) == 0)
                    {
                        printf("%-5zu %-30s %-15s %-30s\n",i,
                            addressBook -> contacts[i].name,  
                            addressBook -> contacts[i].phone, 
                            addressBook -> contacts[i].email);
                            c=0;
                    }
                }
                break;
                    
            }
    
            case 2://Second Case to Search by phone number
            {
                char num[20];
                printf("Enter the phone number: ");//Search by Phone Number
                scanf("%s", num);
                printf("\nContact found\n");//Contact is Found
                printf("%-5s %-25s %-15s %-30s\n","Index", "Name", "phone number", "email Id\n");
                for(size_t i = 0; i < addressBook -> contactCount; i++)
                {
                    if(strcmp(addressBook->contacts[i].phone, num) == 0)
                    {
                        printf("%-5zu %-25s %-15s %-30s\n",i,
                            addressBook -> contacts[i].name,  
                            addressBook -> contacts[i].phone, 
                            addressBook -> contacts[i].email);
                            c=0;
                    }
                }
                break;    
            }
            case 3://Third Case to search by Mail
            {
                char mail[20];
                printf("Enter the mail: ");//Search by EmailID
                scanf("%s", mail);
                printf("\nContact found\n");//Contact is Found
                printf("----------------------------------------------------------------------\n");
                printf("%-5s %-25s %-15s %-30s\n","Index", "Name", "phone number", "email Id\n");
                printf("-----------------------------------------------------------------------\n");
                for(size_t i = 0; i < addressBook -> contactCount; i++)
                {
                    if(strcmp(addressBook->contacts[i].email, mail) == 0)
                    {
                        
                        printf("%-5zu %-25s %-15s %-30s\n",i,
                            addressBook -> contacts[i].name,  
                            addressBook -> contacts[i].phone, 
                            addressBook -> contacts[i].email);
                            c=0;
                           
                    }
                }
                break;
    
            }
                
        }
        if(c==-1)
        {
             printf("Invalid search option\n"); //If Entered input not matches
             return 0; 
        }
        return 1;

}

//Edit Contact
void editContact(AddressBook *addressBook)//fuction for editcontact
{
	/* The logic for Editcontact */
    int ret = searchContact(addressBook);//Search Function
    if(ret == 0)
    {
        printf("Contact not found\n");//Entered Details is Not Matched
        return;
    }
    int index;
    printf("Enter the index to edit: \n");//Index of the Contact
    scanf("%d", &index);
    if(index < 0 || index >= addressBook -> contactCount)//Condition to check the index in greater than '0'and in the limit of max contacts
    {
        printf("Invalid index\n");//If the Entered Index is invalid
        return;
    }
    int choice;//Choices For the user to choose What to edit
    printf("What you want edit\n");
    printf("1. Name\n");//Edit The Name
    printf("2. Phone number\n");//Edit the Phone Number
    printf("3. Email\n");//Edit the Email
    printf("Enter your choice: ");//Enter the choice
    scanf("%d", &choice);
    
    switch (choice)
    {
        case 1:
            printf("Enter name: ");//Enter New Name
            getchar();//it will read new line fromthe buffer
            scanf("%[^\n]", addressBook -> contacts[index].name);
            printf("Contacts updated successfully\n");//New Name Updated
            break;
        case 2:
            printf("Enter phone number: ");//Enter New Number
            scanf("%s", addressBook -> contacts[index].phone);
            printf("Contacts updated successfully\n");//New Number Updated
            break;
        case 3:
            printf("Enter email: ");//Enter New Email
            scanf("%s", addressBook -> contacts[index].email);
            printf("Contacts updated successfully\n");//New Email Updated
            break;
        default:
            printf("Invalid choice\n");//Entered Input is Invalid
            return;
    }
}
//Delete Contact
void deleteContact(AddressBook *addressBook)//delete contact Function to delete the contact
{
  int index = searchContact(addressBook);//Calling The SearchFuction to search and delete the contact
      if (index == -1) 
      return;
    for (int i = index; i < addressBook->contactCount - 1; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];//shifting the Contacts
    }
    addressBook->contactCount--;//Contacts get Removed From The AddressBook

    printf("Contact deleted successfully.\n");//Contacts will Deleted
}