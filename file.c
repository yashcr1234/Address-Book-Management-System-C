#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {
  FILE* fp=fopen("contacts.csv","w");
  if (fp == NULL) {
        printf("Error opening file\n");
        return ;
    }

  fprintf(fp,"%d\n",addressBook->contactCount);
  for(int i=0;i<addressBook->contactCount;i++){
      fprintf(fp,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
  }
  fclose(fp);
  // open the file in write mood contacts.csv
  //
  //write the contactcount in the 1st line of the file
  //wriet the name,phone,email(repeat for contact count)
    //clsose the file.
}

void loadContactsFromFile(AddressBook *addressBook) {
    FILE *fp= fopen ("contacts.csv","r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return ;
    }

    if(fp == NULL){
    printf("File not found\n");
    return;
}
    fscanf(fp,"%d\n",&(addressBook->contactCount));
    printf("Count loaded = %d\n", addressBook->contactCount);
    for(int i=0;i<addressBook->contactCount;i++){
      fscanf(fp,"%[^,],%[^,],%[^,\n]\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    
    }
    fclose(fp);

}
