/*
Name: BEZAWADA MEGHANA
Batch Number: 26012B
Roll Number: 26012B_014
Starting Date:09-07-2026
Ending Date:29-07-2026

Sample Input: Address Book Menu:
1. Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Exit
Enter your choice:
1
Enter Name:
Enter phone number:
Enter Email ID:
2
Search Menu:
1. Search by Name / Phone / Email
2. Exit Search

3
Edit Menu:
1. Edit Contact
2. Exit Edit

4
Delete Menu:
1. Delete Contact
2. Exit Delete

5
Select sort criteria:
1. Sort by name
2. Sort by phone
3. Sort by email
Enter your choice: 1

Sample Output:

contact Created Successfully!
Total matches found: 1
Contact updated successfully!
Contact deleted successfully!
Sorting based on name: 
``````````````````````````````````````````````````````````````````````
Index    Name                      Phone           Email                              
``````````````````````````````````````````````````````````````````````
1        adithya                   8788786736      adi@gmail.com                       
2        mani kumar                9736837879      mani@gmail.com                      
3        sadiya                    8767789898      sadiya@gmail.com         
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include<ctype.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    // Sort contacts based on the chosen criteria
    switch(sortCriteria)
    {
        case 1 : printf("Sorting based on name: \n");
        for(int i = 0;i<addressBook->contactCount-1;i++)
        {
            for(int j = 0;j<addressBook->contactCount-i-1;j++)// Bubble sort
            {
                if(strcmp(addressBook->contacts[j].name,addressBook->contacts[j+1].name)>0)// Compare names
                {
                    Contact temp = addressBook->contacts[j];// Swap the contacts
                    addressBook->contacts[j] = addressBook->contacts[j+1];
                    addressBook->contacts[j+1] = temp;
                }
            }
        }
        printf("``````````````````````````````````````````````````````````````````````\n"); 
        printf("%-8s %-25s %-15s %-35s\n","Index","Name","Phone","Email");
        printf("``````````````````````````````````````````````````````````````````````\n"); 
        for(int i = 0;i<addressBook->contactCount;i++)
        {
            printf("%-8d %-25s %-15s %-35s \n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
        }
        break;


        case 2 : printf("Sorting based on phone: \n");
        for(int i = 0;i<addressBook->contactCount-1;i++)
        {
            for(int j = 0;j<addressBook->contactCount-i-1;j++)
            {
                if(strcmp(addressBook->contacts[j].phone,addressBook->contacts[j+1].phone)>0)// Compare phone numbers
                {
                    Contact temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j+1];
                    addressBook->contacts[j+1] = temp;
                }
            }
        }
        printf("``````````````````````````````````````````````````````````````````````\n"); 
        printf("%-8s %-25s %-15s %-35s\n","Index","Name","Phone","Email");
        printf("``````````````````````````````````````````````````````````````````````\n"); 
        for(int i = 0;i<addressBook->contactCount;i++)
        {
            printf("%-8d %-25s %-15s %-35s \n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
        }
        break;


        case 3 : printf("Sorting based on email: \n");
        for(int i = 0;i<addressBook->contactCount-1;i++)
        {
            for(int j = 0;j<addressBook->contactCount-i-1;j++)
            {
                if(strcmp(addressBook->contacts[j].email,addressBook->contacts[j+1].email)>0)// Compare email addresses
                {
                    Contact temp = addressBook->contacts[j];// Swap the contacts
                    addressBook->contacts[j] = addressBook->contacts[j+1];
                    addressBook->contacts[j+1] = temp;
                }
            }
        }
        printf("``````````````````````````````````````````````````````````````````````\n"); 
        printf("%-8s %-25s %-15s %-35s\n","Index","Name","Phone","Email");
        printf("``````````````````````````````````````````````````````````````````````\n"); 
        for(int i = 0;i<addressBook->contactCount;i++)
        {
            printf("%-8d %-25s %-15s %-35s \n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);// Print the contacts
        }
    }
}

void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    
    //Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);// Load contacts from file during initialization
    
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program

    
        
}
void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    printf("Create Contact menu:\n");
    Contact newContact; 
    int i;
    /*-------------------------NAME VALIDATION------------------------*/

    // Rule 1: Name must contain at least 3 characters.
    // Rule 2: Name should contain only alphabets (A-Z, a-z).
    // Rule 3: Spaces are allowed in the name.
    // Rule 4: Numbers are not allowed.
    // Rule 5: Symbols are not allowed.
    // Rule 6: Display an appropriate error message if the name is invalid.

    while (1)
    {
        printf("Enter Name : ");
        scanf(" %[^\n]", newContact.name);

        // Rule 1: Check name length atleast 3 characters
        if (strlen(newContact.name) < 3)
        {
            printf("Error: Name must contain at least 3 characters.\n");
            continue;
        }

        int valid = 1;

        // Check each character of the name
        for (i = 0; newContact.name[i] != '\0'; i++)
        {
            // rule 2,3,4,5: Allow only alphabets and spaces
            if (!((newContact.name[i] >= 'A' && newContact.name[i] <= 'Z') ||
                (newContact.name[i] >= 'a' && newContact.name[i] <= 'z') ||
                newContact.name[i] == ' '))
            {
                valid = 0;
                break;
            }
        }
        // Print error message if the name is invalid
        if (!valid)  
        {
            printf("Error: Name should contain only alphabets.\n");
            continue;
        }
        valid = 1;// Check for duplicate name
        for (i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].name, newContact.name) == 0)
            {
                valid = 0;
                break;
            }
        }
        // Rule 6: Print error message if the name already exists
        if (!valid)
        {
            printf("Error: Name already exists.\n");
            continue;
        }
        /* All validations passed */
        break;

    }
    /*-------------------------PHONE VALIDATION------------------------*/

    // Phone Number Validation
    // Rule 1: Phone number must contain exactly 10 digits.
    // Rule 2: The first digit must be between 6 and 9.
    // Rule 3: Phone number must contain only digits.
    // Rule 4: Phone number must be unique (should not already exist).
    // Rule 5: Alphabets are not allowed in the phone number.
    // Rule 6: Symbols are not allowed in the phone number.
    // Rule 7: Display an appropriate error message if the phone number is invalid.

    while(1)
    {
        printf("Enter Phone Number : ");
        scanf("%s", newContact.phone);

        // Rule 1: Check phone number length
        if (strlen(newContact.phone) != 10)
        {
            printf("Error: Phone number must contain exactly 10 digits.\n");
            continue;
        }

        // Rule 2: Check first digit is between 6 and 9
        if (newContact.phone[0] < '6' || newContact.phone[0] > '9')
        {
            printf("Error: First digit must be between 6 and 9.\n");
            continue;
        }

        int valid = 1;

        // Rule 3, Rule 5 & Rule 6:
        // Allow only digits (0-9). Reject alphabets and symbols.
        for (i = 0; i < 10; i++)
        {
            if (newContact.phone[i] < '0' || newContact.phone[i] > '9')
            {
                valid = 0;
                break;
            }
        }

        // Rule 7: Print error message if invalid
        if (!valid)
        {
            printf("Error: Other than digits, no characters are allowed in phone number.\n");
            continue;
        }

        // Rule 4: Check duplicate phone number
        valid = 1;
        for (i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].phone, newContact.phone) == 0)
            {
                valid = 0;
                break;
            }
        }

        if (!valid)// Rule 4: Print error message if phone number already exists
        {
            printf("Error: Phone number already exists.\n");
            continue;
        }

        // Phone number is valid
        break;
    }
        // Email
        // Email ID Validation
    // Rule 1: Email ID should contain only lowercase letters (a-z) and digits (0-9).
    // Rule 2: Email ID must contain exactly one '@' symbol.
    // Rule 3: Email ID must contain exactly one '.' (dot).
    // Rule 4: Email ID must be unique (should not already exist).
    // Rule 5: Dot (.) must appear after '@'.
    // Rule 6: There must be at least one character between '@' and '.'.
    // Rule 7: Email ID must end with ".com" and no extra characters are allowed after ".com".
    // Rule 8: Multiple '@' symbols are not allowed.
    // Rule 9: Display an appropriate error message if the Email ID is invalid.
    

    /*---------------------- EMAIL VALIDATION ----------------------*/
    while (1)
    {
        int at = 0, dot = 0;
        int at_pos = -1, dot_pos = -1;
        int valid = 1;

        printf("Enter Email ID : ");
        scanf("%s", newContact.email);

        /* Rule 1: Email must start with a lowercase alphabet */
        if (!(newContact.email[0] >= 'a' && newContact.email[0] <= 'z'))
        {
            printf("Error: Email must start with a lowercase alphabet.\n");
            continue;
        }

        /* Rule 1: Only lowercase letters, digits, '@' and '.' are allowed */
        for (i = 0; newContact.email[i] != '\0'; i++)
        {
            if (newContact.email[i] == '@')
            {
                at++;
                at_pos = i;
            }
            else if (newContact.email[i] == '.')
            {
                dot++;
                dot_pos = i;
            }
            else if (!(islower(newContact.email[i]) || isdigit(newContact.email[i])))
            {
                valid = 0;
                break;
            }
        }
        // Rule 1: Print error message if invalid symbols are found
        if (!valid)
        {
            printf("Error: Invalid symbol.\n");
            continue;
        }

        /* Rule 2 & Rule 8: Exactly one '@' symbol */
        if (at == 0)
        {
            printf("Error: Missing @ symbol.\n");
            continue;
        }

        if (at > 1)
        {
            printf("Error: Multiple @ symbols are not allowed.\n");
            continue;
        }

        /* Rule 3: Exactly one '.' symbol */
        if (dot != 1)
        {
            printf("Error: Email must contain exactly one '.'\n");
            continue;
        }

        /* Rule 5: '.' must appear after '@' */
        if (dot_pos < at_pos)
        {
            printf("Error: '.' must appear after '@'.\n");
            continue;
        }

        /* Rule 6: At least one character between '@' and '.' */
        if (dot_pos - at_pos <= 1)
        {
            printf("Error: At least one character is required between '@' and '.'.\n");
            continue;
        }

        /* Rule 7: No extra characters after ".com" */
        if (strcmp(newContact.email + dot_pos, ".com") != 0)
        {
            printf("Error: Extra characters after the domain.\n");
            continue;
        }

        /* Rule 4: Email ID must be unique */
        valid = 1;

        for (i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].email, newContact.email) == 0)
            {
                valid = 0;
                break;
            }
        }
        // Rule 4: Print error message if email ID already exists
        if (!valid)
        {
            printf("Error: Email ID already exists.\n");
            continue;
        }

        /* All validations passed */
        break;
    }

    /* ---------------------Store the new contact -----------------------*/
    addressBook->contacts[addressBook->contactCount] = newContact;
    addressBook->contactCount++;

    printf("\nContact Created Successfully!\n");
}

void searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
    int choice;
    char key[50];
    int found;

    do
    {
        printf("\nSearch Menu:\n");
        printf("1. Search by Name / Phone / Email\n");
        printf("2. Exit Search\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter name / phone / email to search: ");
                scanf(" %[^\n]", key);

                found = 0;

                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (strstr(addressBook->contacts[i].name, key) != NULL ||
                        strstr(addressBook->contacts[i].phone, key) != NULL ||
                        strstr(addressBook->contacts[i].email, key) != NULL)// Check if the key is found in name, phone, or email
                    {
                        printf("\nContact %d:\n", found + 1);// Print the contact details
                        printf("Name  : %s\n", addressBook->contacts[i].name);
                        printf("Phone : %s\n", addressBook->contacts[i].phone);
                        printf("Email : %s\n", addressBook->contacts[i].email);

                        found++;// Increment the count of found contacts
                    }
                }

                // Rule 3: no match message
                if (found == 0)
                {
                    printf("No matching contact found!\n");
                }
                else
                {
                    printf("\nTotal matches found: %d\n", found);
                }
                break;

            case 2:
                printf("Exiting search...\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 2);// Continue until the user chooses to exit
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    int choice;

    do
    {   char key[50];
        int indices[100];
        int count = 0;

        printf("\nEdit Menu:\n");
        printf("1. Edit Contact\n");
        printf("2. Exit Edit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 2)// Exit edit if the user chooses option 2
        {
            printf("Exiting edit...\n");
            return;
        }

        printf("Enter name / phone / email to edit: ");
        scanf(" %[^\n]", key);

        /* -------------------------- SEARCH CONTACTS ------------------------ */

        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strstr(addressBook->contacts[i].name, key) ||
                strstr(addressBook->contacts[i].phone, key) ||
                strstr(addressBook->contacts[i].email, key))// Check if the key is found in name, phone, or email
            {
                printf("\n%d. Name  : %s\n", count + 1, addressBook->contacts[i].name);
                printf("   Phone : %s\n", addressBook->contacts[i].phone);
                printf("   Email : %s\n", addressBook->contacts[i].email);

                indices[count++] = i;// Store the index of the found contact
            }
        }

        if (count == 0)// If no contacts are found, display a message and continue to the next iteration
        {
            printf("Contact not found!\n");
            continue;
        }

        int select;
        printf("\nEnter which contact to edit (1-%d): ", count);
        scanf("%d", &select);

        if (select < 1 || select > count)// If the selected index is invalid, display a message and continue to the next iteration
        {
            printf("Invalid choice!\n");
            continue;
        }

        int index = indices[select - 1];// Get the index of the selected contact

        char name[50], phone[20], email[50];// Temporary variables to store the new values for name, phone, and email

/* ------------------------ NAME VALIDATION ------------------------------- */

        int name_valid = 0, attempts = 3;

        while (attempts--)
        {
            int isvalid = 1;

            printf("Enter new name (alphabets only): ");
            scanf(" %[^\n]", name);

            for (int i = 0; name[i]; i++)
            {
                if (!isalpha(name[i]) && name[i] != ' ')// Check if the character is not an alphabet or space
                {
                    printf("Error: Name must contain only alphabets\n");
                    isvalid = 0;
                    break;
                }
            }

            if (isvalid)// If the name is valid, set name_valid to 1 and break the loop
            {
                name_valid = 1;
                break;
            }
            else
                printf("Invalid name! Attempts left: %d\n", attempts);
        }

        if (!name_valid)// If the name is not valid after 3 attempts, display a message and continue to the next iteration
        {
            printf("Failed to update name.\n");
            continue;
        }
        /* ------------------------- PHONE VALIDATION ----------------------- */
        int phone_valid = 0;
        attempts = 3;

        while (attempts--)
        {
            int isvalid = 1;

            printf("Enter new phone (10 digits, starts 6-9): ");
            scanf(" %[^\n]", phone);

            if (strlen(phone) != 10)// Check if the phone number is not exactly 10 digits
            {
                printf("Error: Phone must be exactly 10 digits\n");
                isvalid = 0;
            }

            if (phone[0] < '6' || phone[0] > '9')// Check if the first digit is not between 6 and 9
            {
                printf("Error: First digit must be between 6 and 9\n");
                isvalid = 0;
            }

            for (int i = 0; phone[i]; i++)
            {
                if (!isdigit(phone[i]))// Check if the character is not a digit
                {
                    if (isalpha(phone[i]))// Check if the character is an alphabet
                        printf("Error: Alphabets not allowed\n");
                    else
                        printf("Error: Symbols not allowed\n");

                    isvalid = 0;
                    break;
                }
            }

            // Check for duplicates of the phone number
            if (isvalid)
            {
                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (i != index &&
                        strcmp(addressBook->contacts[i].phone, phone) == 0)// Check if the phone number already exists in another contact
                    {
                        printf("Error: Phone already exists!\n");
                        isvalid = 0;
                        break;
                    }
                }
            }

            if (isvalid)
            {
                phone_valid = 1;
                break;
            }
            else
                printf("Invalid phone! Attempts left: %d\n", attempts);
        }

        if (!phone_valid)// If the phone number is not valid after 3 attempts, display a message and continue to the next iteration
        {
            printf("Failed to update phone.\n");
            continue;
        }

/*------------------------------ email_validation --------------------------------*/
        int email_valid = 0;
        attempts = 3;

        while (attempts--)
        {
            int isvalid = 1, at_count = 0, dot_count = 0;
            int at_pos = -1, dot_pos = -1;
            int len;

            printf("Enter new email: ");
            scanf(" %[^\n]", email);

            len = strlen(email);

            for (int i = 0; email[i]; i++)
            {
                char c = email[i];

                if (c == '@') { at_count++; at_pos = i; }
                if (c == '.') { dot_count++; dot_pos = i; }

                if (!isalnum(c) && c != '@' && c != '.')// Check if the character is not alphanumeric and not '@' or '.'
                {
                    printf("Error: Only '@' and '.' allowed\n");
                    isvalid = 0;
                }

                if (isupper(c))// Check if the character is uppercase
                {
                    printf("Error: Uppercase not allowed\n");
                    isvalid = 0;
                }

                if (c == ' ')// Check if the character is a space
                {
                    printf("Error: Spaces not allowed\n");
                    isvalid = 0;
                }
            }

            if (at_count != 1)// Check if there is not exactly one '@' symbol
            {
                printf("Error: Must contain exactly one '@'\n");
                isvalid = 0;
            }

            if (dot_count < 1)// Check if there is not at least one '.' symbol
            {
                printf("Error: Must contain '.'\n");
                isvalid = 0;
            }

            if (dot_pos < at_pos)// Check if the '.' symbol appears before the '@' symbol
            {
                printf("Error: '.' must be after '@'\n");
                isvalid = 0;
            }

            if (dot_pos == at_pos + 1)// Check if there is at least one character between '@' and '.'
            {
                printf("Error: At least one character required between '@' and '.'\n");
                isvalid = 0;
            }

            if (len < 4 || strcmp(&email[len - 4], ".com") != 0)// Check if the email does not end with ".com"
            {
                printf("Error: Must end with .com\n");
                isvalid = 0;
            }

            /* -----------Check for duplicates of the email ID------------ */
            if (isvalid)
            {
                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (i != index &&
                        strcmp(addressBook->contacts[i].email, email) == 0)
                    {
                        printf("Error: Email already exists!\n");
                        isvalid = 0;
                        break;
                    }
                }
            }

            if (isvalid)// If the email is valid
            {
                email_valid = 1;
                break;
            }
            else
                printf("Invalid email! Attempts left: %d\n", attempts);
        }

        if (!email_valid)// If the email is not valid after 3 attempts, display a message and continue to the next iteration
        {
            printf("Failed to update email.\n");
            continue;
        }

/* ----------------------------- UPDATE ----------------------------- */

        strcpy(addressBook->contacts[index].name, name);
        strcpy(addressBook->contacts[index].phone, phone);
        strcpy(addressBook->contacts[index].email, email);

        printf("Contact updated successfully!\n");

    } while (choice != 2);// Continue until the user chooses to exit

}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    
    int choice;

    do
    {
        char key[50];
        int indices[100];
        int count = 0;

        printf("\nDelete Menu:\n");
        printf("1. Delete Contact\n");
        printf("2. Exit Delete\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 2)// If the user chooses to exit
        {
            printf("Exiting delete...\n");
            return;
        }

        printf("Enter name / phone / email to delete: ");
        scanf(" %[^\n]", key);

/* ------------------ SEARCH (using strstr for flexibility) ----------------- */

        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strstr(addressBook->contacts[i].name, key) ||
                strstr(addressBook->contacts[i].phone, key) ||
                strstr(addressBook->contacts[i].email, key))// Check if the key is found in name, phone, or email
            {
                printf("\n%d. Name  : %s\n", count + 1, addressBook->contacts[i].name);
                printf("   Phone : %s\n", addressBook->contacts[i].phone);
                printf("   Email : %s\n", addressBook->contacts[i].email);

                indices[count++] = i;// Store the index of the found contact
            }
        }

        if (count == 0)// If no contacts are found, display a message and continue to the next iteration
        {
            printf("Contact not found!\n");
            continue;
        }

        int select;// Prompt the user to select which contact to delete
        printf("\nEnter which contact to delete (1-%d): ", count);
        scanf("%d", &select);

        if (select < 1 || select > count)// If the selected index is invalid, display a message and continue to the next iteration
        {
            printf("Invalid choice!\n");
            continue;
        }

        int index = indices[select - 1];// Get the index of the selected contact

/* -------------------------- CONFIRMATION ---------------------------- */

        char confirm;
        printf("Are you sure you want to delete this contact? (y/n): ");
        scanf(" %c", &confirm);

        if (confirm != 'y' && confirm != 'Y')// If the user does not confirm deletion, display a message and continue to the next iteration
        {
            printf("Deletion cancelled.\n");
            continue;
        }
        
/* -------------------------- SHIFT DELETE ---------------------------- */

        for (int i = index; i < addressBook->contactCount - 1; i++)// Shift contacts to the left to overwrite the deleted contact
        {
            addressBook->contacts[i] = addressBook->contacts[i + 1];
        }

        addressBook->contactCount--;// Decrease the contact count after deletion

        printf("Contact deleted successfully!\n");

    } while (choice != 2);// Continue until the user chooses to exit
}