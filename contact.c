#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"
#include<stdlib.h>




void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    // Sort contacts based on the chosen criteria
    Contact temp;
    for(int i=0;i<addressBook->contactCount-1;i++){
         for(int j=0;j<addressBook->contactCount - i - 1;j++){
        if(strcmp(addressBook->contacts[j].name , addressBook->contacts[j+1].name ) > 0 )
        {
            temp=addressBook->contacts[j];
            addressBook->contacts[j]=addressBook->contacts[j+1];
            addressBook->contacts[j+1]=temp;
        }
    }
    
}
for(int i=0;i<addressBook->contactCount;i++){
    printf("%d\t\t%s\t\t%s\t\t%s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
}
}
void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

int name_valid(AddressBook *addressBook){
    int i=addressBook->contactCount;
    if(!isupper(addressBook->contacts[i].name[0])){
        return 0;
    }else
return 1;
}

 int phone_valid(AddressBook* addressBook)
 {
                  int i=0;
                  if(strlen(addressBook->contacts[addressBook->contactCount].phone)!=10){
                  return 0;
                  }
 
                  while(addressBook->contacts[addressBook->contactCount].phone[i] != '\0'){
                  if(addressBook->contacts[addressBook->contactCount].phone[i] < '0' || addressBook->contacts[addressBook->contactCount].phone[i] > '9'){
 
                  return 0;
                  }i++;
 
                 }
                  return 1;
 
 }
int email_valid(AddressBook *addressBook)
{
    char *email = addressBook->contacts[addressBook->contactCount].email;
    char *at = strchr(email, '@');
    char *dot = strchr(email, '.');
    if (at == NULL || dot == NULL){
        return 0;
    }

    if (dot < at){
        return 0;
    }
    if (dot == at + 1){
        return 0;
    }

    int dott=0;
    int att=0;
    int k = 0;
    while(email[k] != '\0'){
        if(isupper(email[k])){
            return 0;
        }if(isdigit(email[k])){
            return 0;
        }if(email[k]=='@'){
            dott++;
        }if(email[k]=='.'){
            att++;
        }
        k++;
    }if(dott!=1){
        return 0;
    }if(att!=1){
        return 0;
    }

    return 1;
}
int search_name(AddressBook*addressBook){
    char dup_name[50];
    int flag=0;
    printf("Enter the Name: ");
    scanf("%[^\n]",dup_name);
    for(int i=0;i<addressBook->contactCount;i++){
        if(strcmp(addressBook->contacts[i].name,dup_name)==0){
            printf("%d\t\t%s\t\t%s\t\t%s\n",i,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            flag=1;
        }


    }if(flag==0){
        printf("Student Not Found\n");
         return 0;
    }
}
int search_phone(AddressBook*addressBook){
    char dup_phone[50];
    int flag=0;
    printf("Enter the Number: ");
    scanf("%[^\n]",dup_phone);
    for(int i=0;i<addressBook->contactCount;i++){
        if(strcmp(addressBook->contacts[i].phone,dup_phone)==0){
            printf("%d\t\t%s\t\t%s\t\t%s\n",i,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            flag=1;
        }


    }if(flag==0){
        printf("Student Not Found\n");
        return 0;
        
    }
}
int search_email(AddressBook*addressBook){
    char dup_email[50];
    int flag=0;
    printf("Enter the Email: ");
    scanf("%[^\n]",dup_email);
    for(int i=0;i<addressBook->contactCount;i++){
        if(strcmp(addressBook->contacts[i].email,dup_email)==0){
            printf("%d\t\t%s\t\t%s\t\t%s\n",i,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            flag=1;
        }


    }if(flag==0){
        printf("Student Not Found\n");
        return 0;
   
    }
}



void createContact(AddressBook *addressBook)

{
    int name_flag=1;
	do
    {
    printf("Enter the Name: ");
    scanf("%[^\n]",addressBook->contacts[addressBook->contactCount].name);
    getchar();
    if( name_valid(addressBook)==1) {
       
        name_flag=0;
        
    }
    } while (name_flag);

     int phone_flag=1;
    do
    {
    printf("Enter the Phone Number: ");
    scanf("%[^\n]",addressBook->contacts[addressBook->contactCount].phone);
         getchar();
        // char* dum_p=addressBook->contacts[addressBook->contactCount].phone;
        if( phone_valid(addressBook)==1) {
            for(int i=0;i<addressBook->contactCount;i++){
        if(strcmp(addressBook->contacts[i].phone,addressBook->contacts[addressBook->contactCount].phone)==0){
            printf("Warning Contact Number Already Exists\n");
            phone_flag=1;
            break;
            
        }else{
             phone_flag=0;
        }
            
        }
    }
        
    } while (phone_flag);


    int email_flag=1;
    do
    {
      
    printf("Enter the Email: ");
    scanf("%[^\n]",addressBook->contacts[addressBook->contactCount].email);
    getchar();
    if(email_valid(addressBook)==1){
         for(int i=0;i<addressBook->contactCount;i++){
        if(strcmp(addressBook->contacts[i].email,addressBook->contacts[addressBook->contactCount].email)==0){
            printf("Warning Email Already Exists\n");
            email_flag=1;
             break;
            
        }else{
             email_flag=0;
        }
            
        }
    }
    
    } while (email_flag);
    addressBook->contactCount++;

}




int searchContact(AddressBook *addressBook) 
{
    printf("\t\tSelect the optoin \n");
    printf("1. Name\n");
    printf("2. Phone Number\n");
    printf("3. Email\n");
    int op;
    printf("Enter the Option: ");
    scanf("%d",&op);
    getchar();

    switch (op)
    {
    case 1:if ( search_name(addressBook) != 0 )
        return 1;
        else
        return 0;
        
        break;
    case 2:
         if(search_phone(addressBook) != 0)
         return 1;
        else
        return 0;
        break;
    case 3:
         if(search_email(addressBook)!= 0)
         return 1;
        else
        return 0;
        break;
    
    default:
        printf("Invalid choice. Please try again.\n");
        break;
    }
}

void editContact(AddressBook *addressBook)
{
   

	int res= searchContact(addressBook);
    if(res != 1){
        printf("Student Name is not in the List and Edit Failure\n");
    }else{int i=0;
        printf("Enter the Index: ");
        scanf("%d",&i);
        printf("\t\tSelect the optoin to Edit\n");
    printf("1. Name\n");
    printf("2. Phone Number\n");
    printf("3. Email\n");
    int o;
    printf("Enter the Option: ");
    scanf("%d",&o);
    getchar();
   int valid_name=1;
        

    switch (o)
    {
    case 1:do
    {
    printf("Enter the Name: ");
    scanf("%[^\n]",addressBook->contacts[addressBook->contactCount].name);
    getchar();
    if( name_valid(addressBook)==1) {
       
        valid_name=0;
        
    }
    } while (valid_name);
        printf("Contact Update Successfully\n");
        break;
    case 2:
        do
    {
    printf("Enter the Phone Number: ");
    scanf("%[^\n]",addressBook->contacts[addressBook->contactCount].phone);
    getchar();
    if( phone_valid(addressBook)==1) {
       
        valid_name=0;
        
    }
    } while (valid_name);
        printf("Contact Update Successfully\n");
        break;

    case 3: do
    {
    printf("Enter the Email: ");
    scanf("%[^\n]",addressBook->contacts[addressBook->contactCount].email);
    getchar();
    if( email_valid(addressBook)==1) {
       
        valid_name=0;
        
    }
    } while (valid_name);
        printf("Contact Update Successfully\n");
        break;
    
    default: printf("Invalid choice. Please try again.\n");
        break;
    }

    }
    
}

void deleteContact(AddressBook *addressBook)
{
    int res= searchContact(addressBook);
    if(res != 1){
        printf("Student Name is not in the List and Delete Contact is failure\n");
    }else{int delete_index=0;
        printf("Enter the Contact Index Delete: ");
        scanf("%d",&delete_index);
      
        for(int i=delete_index;i < addressBook->contactCount;i++){
            addressBook->contacts[i]=addressBook->contacts[i+1];
        }addressBook->contactCount--;
        printf("Contact Deleted Successfully\n");
    
    }
   
}