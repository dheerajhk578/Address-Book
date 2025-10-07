#include"contact.h"
#include<string.h>
int validatename(char *name)//Validate the Enter Name
{
    int i = 0;
    while(name[i])
    {
        if((name[i] >= 'A' && name[i] <= 'Z')||(name[i] >= 'a'&&name[i] <= 'z')||(name[i] == ' '))//Checks the entered name contains only alphabets and spaces
        {
            i++;
        }
        else
        {
            return -1;
        }
    }
    return 1;
}
int validatephone(char *phone,AddressBook *addressBook)//Validate the Entered Phone Number
{
    int i = 0;
    int len = strlen(phone);
    if(len != 10)//Checks Enterd phone number is having 10 Numbers
        return -1;
        while(phone[i])
        {
            if(phone[i] >= '0' && phone[i] <= '9')//Checks the Phone number is having only digits
            {
                i++;
            }
            else
            {
                return -1;
            }
        }
int unique = 1;
for(int i = 0; i < addressBook->contactCount; i++)
{
    if(strcmp(phone,addressBook->contacts[i].phone)==0)
    {
        unique = 0;
    }
}
if(unique)
{
    return 1;
}
else
{
    return 0;
} 
}
int validateemail(char *email,AddressBook *addressBook)//Validate the Entered EmailID
{
    for(int i = 0; i < addressBook->contactCount;i++)
    {
        if(strcmp(email,addressBook->contacts[i].email)==0)
        {
            return -1;
        }
    }
    char *at = strchr(email,'@');//entered email having the @ special character
    char *dot =strchr(email,'.');//entered email having the . character
    if((at < dot)&&(at!=NULL)&&(dot!=NULL)&&(at!=email)&&(dot !=email))//checks the special Characters in the mailID
    {
        return 1;
    }
    return -1;
}