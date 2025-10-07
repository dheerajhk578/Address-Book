#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) 
{
  FILE *ptr = fopen("contact.csv","w");
  if(ptr == NULL)
  {
    printf("Opening file failed\n");
    return;
  }
  for(int i = 0; i < addressBook->contactCount; i++)
  {
    fprintf(ptr,"%s,%s,%s\n",
    addressBook->contacts[i].name,
    addressBook->contacts[i].phone,
    addressBook->contacts[i].email);

  }
  fclose(ptr);
  printf("Contacts saved successfully!\n");
}

void loadContactsFromFile(AddressBook *addressBook) 
{
    FILE *fptr = fopen("contact.csv","r");
    fscanf(fptr,"%d\n",&(addressBook->contactCount));

    if(fptr == NULL)
    {
      printf("Opening file failed!\n");
      return;
    }


    for(int i = 0; i < addressBook->contactCount; i++)
    {
      fscanf(fptr,"%[^,],%[^,],%[^\n]\n",
      addressBook->contacts[i].name,
      addressBook->contacts[i].phone,
      addressBook->contacts[i].email);
  
      if(addressBook->contactCount>=MAX_CONTACTS)
      {
        printf("Limit Exceeded!\n");
        break;
      }
    }
    fclose(fptr);//closing the file using pointer name

}
