#include <stdio.h>
#include<stdlib.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook)
{
  FILE *fptr=fopen("contact.csv","w");
  if(fptr==NULL)
  {
    fprintf(stderr,"File not found\n");
    return;
  }
  for(int i = 0;i<addressBook->contactCount;i++)
  {
    fprintf(fptr,"%s,%s,%s\n",
      addressBook->contacts[i].name,
      addressBook->contacts[i].phone,
      addressBook->contacts[i].email);
  }
  fclose(fptr);
  /*delay time
  for(int i = 0;i<=100;i++)
  {
    printf("saving");
    for(int dash = 0;dash<i;dash++)
      printf("-");
    for(int space = 0;space<100-i;space++)
      printf(" ");
    printf("%d%%\r",i);
    fflush(stdout);
  }*/
}


void loadContactsFromFile(AddressBook *addressBook)
{
  FILE *fptr=fopen("contact.csv","r");
  if(fptr==NULL)
  {
    fprintf(stderr,"File not found\n");
    return;
  }
  while((fscanf(fptr,"%[^,],%[^,],%[^\n]\n",
    addressBook->contacts[addressBook->contactCount].name,
    addressBook->contacts[addressBook->contactCount].phone,
    addressBook->contacts[addressBook->contactCount].email))==3)
  {
    addressBook->contactCount++;
  }
  rewind(fptr);
  fclose(fptr);
  
}
