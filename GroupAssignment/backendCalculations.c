#include <stdio.h>
#include <stdlib.h>
#include <math.h> // For randomizing the newly made items' IDs -- will use a "usedID.txt" for IDs that are in use (we don't want duplicates)
#include "string.h"
#include "ctype.h"
#include "stdbool.h"
#include <time.h> // this is needed for getting truly random numbers

/*`
Option 3 – Inventory Management System: The program should allow a user to
• add a new inventory item
• remove an item
• search for an item by ID or name
• update item quantity
• update item price
• display all inventory items
• display items with low stock
Each inventory item should include item ID, item name, quantity in stock, price


**Store everything in a .txt file every time an item is added,
*/

// This'll be used for storing the necessary required information on item _X_
// Only used for the addItem() function 
struct item {
	char name[64];
	int id;
	int quantity;
	float price;
};


// Does a simple check to figure out if the files already exist (if the program has been ran before)
void checkFilesExist() {
	srand((unsigned)time(NULL)); // Seed rand to time (once, here, instead of inside checkID())

	FILE* fptr = NULL;
	errno_t err = fopen_s(&fptr, "inventory.txt", "r"); // try to read from the file
	if (err != 0 || fptr == NULL) {
		err = fopen_s(&fptr, "inventory.txt", "w"); // file doesn't exist -> create the file
	}
	if (fptr) fclose(fptr);

	// same as above but for file 'usedIDs.txt'
	err = fopen_s(&fptr, "usedIDs.txt", "r");
	if (err != 0 || fptr == NULL) {
		err = fopen_s(&fptr, "usedIDs.txt", "w");
	}
	if (fptr) fclose(fptr);
}


// Check if the ID is already in-use in 
bool checkID(int id) {
	// open the file, check if the id is in-file
	FILE* fptr = NULL;
	errno_t err = fopen_s(&fptr, "usedIDs.txt", "r");
	if ((err != 0) || (fptr == NULL)) {
		printf("MAJOR ERROR: Unable to open file \'usedIDs.txt\', as the does not exist.\n");
		return false;
	}
	else {
		bool isInvalid = false; // is the id is not already used
		int temp;
		while (fscanf_s(fptr, "%d", &temp) == 1) {
			if (temp == id) {
				isInvalid = true; // ID found -- ID is already used, and thus is invalid
			}
		}
		fclose(fptr);
		return isInvalid;
	}
}


void getName(struct item* item) {
	char name[64];
	int isCorrect = 1;
	do {
		char* endptr;
		long int num;

		// make sure there are no 4 or more digit numbers in the name
		do {
			printf("Enter the name of the item: ");
			scanf_s(" %63[^\n]", name, (unsigned)sizeof(name)); // reads the whole line so names with spaces work

			// Convert the string to a long integer
			num = strtol(name, &endptr, 10);

			// Display that you cannot have a number larger than 3 digits in the name
			if (num > 999) {
				printf("You cannot have a number greater than 3 digits in the product name. \n");
			}

		} while (num > 999);
		strcpy_s(item->name, sizeof(name), name);

		char input;
		do {
			printf("Is the name you've inputted correct (y/n)? ");
			scanf_s(" %c", &input, 1);
			input = tolower(input);
		} while (input != 'y' && input != 'n');

		// 1 if correct, 0 if not
		isCorrect = (input == 'y') ? 1 : 0;
	} while (!isCorrect); // repeat while not correct
}


void getID(struct item* item) {
	// randomize a number between 1000 and 9999 (a 4 digit ID)
	int id;
	do {
		id = rand() % (9999 - 1000 + 1) + 1000;
		item->id = id;
	} while (checkID(id));
}


void getQuantity(struct item* item) {
	int isCorrect = 1;
	int quantity;
	do {
		do {
			printf("Enter the quanity of the item: ");
			while (scanf_s("%d", &quantity) != 1) { while (getchar() != '\n'); }
		} while (quantity < 0);
		item->quantity = quantity;

		char input;
		do {
			printf("Is the quantity you've inputted correct (y/n)? ");
			scanf_s(" %c", &input, 1);
			input = tolower(input);
		} while (input != 'y' && input != 'n');

		isCorrect = (input == 'y') ? 1 : 0;
	} while (!isCorrect);
}


void getPrice(struct item* item) {
	int isCorrect = 1;
	float price;
	do {
		printf("Enter the price of the item (data will be rounded to nearest hundredth $X.XX): ");
		while (scanf_s("%f", &price) != 1) { while (getchar() != '\n'); }
		item->price = price;

		char input;
		do {
			printf("Is the price you've inputted correct (y/n)? ");
			scanf_s(" %c", &input, 1);
			input = tolower(input);
		} while (input != 'y' && input != 'n');

		isCorrect = (input == 'y') ? 1 : 0;
	} while (!isCorrect);
}


void printToInventoryFile(struct item* item) {
	// Add everything that was inputted into the file
	FILE* fptr = NULL;
	errno_t err = fopen_s(&fptr, "inventory.txt", "a"); // Append mode as we don't want to OVERWRITE the data
	if ((err != 0) || (fptr == NULL)) {
		printf("MAJOR ERROR: Unable to open file \'inventory.txt\'.\n");
	}
	else {
		/* Below is how the txt data is stored in 'inventory.txt':
		ID_1
		NAME_1
		QUANTITY_1
		PRICE_1
		ID_2
		NAME_2
		QUANTITY_2
		PRICE_2
		*/
		fprintf(fptr, "%d\n%s\n%d\n%.2f\n", item->id, item->name, item->quantity, item->price);
		fclose(fptr);
	}

	err = fopen_s(&fptr, "usedIDs.txt", "a");
	if ((err != 0) || (fptr == NULL)) {
		printf("MAJOR ERROR: Unable to open file \'usedIDs.txt\'.\n");
	}
	else {
		/* Below is how the txt data is stored 'usedIDs.txt':
		ID_1
		ID_2
		ID_3
		*/
		fprintf(fptr, "%d\n", item->id);
		fclose(fptr);
	}
}


// Add an item to the inventory
void addItem(struct item* item) {
	getName(item);
	getID(item);
	getQuantity(item);
	getPrice(item);
	printToInventoryFile(item);

}

// Search the 'inventory.txt' file for the id, if found remove it and display a message
// If not found, display a not found message
void removeItem(int id) {
	// To delete data in a file you must create a copy of that file that has everything except whatever you want to delete
	FILE* fptr = NULL;
	errno_t err = fopen_s(&fptr, "inventory.txt", "r"); // the file we want to delete the data from

	FILE* fptr2 = NULL;
	errno_t err2 = fopen_s(&fptr2, "temp.txt", "w"); // the file we want to delete the data from

	int isRemoved = 0;
	if ((err != 0) || (fptr == NULL)) {
		printf("MAJOR ERROR: Unable to open file \'inventory.txt\'\n");
		if (fptr2) fclose(fptr2);
	}
	else if ((err2 != 0) || (fptr2 == NULL)) {
		printf("MAJOR ERROR: Unable to create the file \'temp.txt\'\n");
		if (fptr) fclose(fptr);
	}
	else {
		char line[64]; // used for storing each line in file
		char buffer[64];// buffer for sprintf(), specifically for storing the turned INT into STRING
		snprintf(buffer, sizeof(buffer), "%d", id);

		int lineNum = 0; // only lines where lineNum % 4 == 0 are IDs
		while (fgets(line, sizeof(line), fptr) != NULL) {
			line[strcspn(line, "\n")] = '\0'; // remove the trailing newline (we need to do this otherwise it will take the newline into consideration when comparing)
			if (lineNum % 4 == 0 && strcmp(line, buffer) == 0) {
				for (int i = 0; i < 3; i++) {
					fgets(line, sizeof(line), fptr); // skip through the item we want to remove
				}
				isRemoved = 1;
			}
			else {
				fputs(line, fptr2);
				fputs("\n", fptr2); // put back the newline we removed
				lineNum++;
			}
		}
		if (isRemoved) {
			printf("The item has been removed successfully.\n");
		}
		else {
			printf("Unable to find the item ID.\n");
		}

		fclose(fptr);
		fclose(fptr2);
		remove("inventory.txt");
		rename("temp.txt", "inventory.txt");
	}
}

// remove ID from the used ID list that is used by the ID randomizer (we don't want to hold no longer valid IDs)
// logically the same as the removeItem(int) function
void removeUsedID(int id) {
	FILE* fptr = NULL;
	errno_t err = fopen_s(&fptr, "usedIDs.txt", "r"); // the file we want to delete the data from

	FILE* fptr2 = NULL;
	errno_t err2 = fopen_s(&fptr2, "temp.txt", "w"); // the file we want to delete the data from

	int isRemoved = 0;
	if ((err != 0) || (fptr == NULL)) {
		printf("MAJOR ERROR: Unable to open file \'usedIDs.txt\'\n");
		if (fptr2) fclose(fptr2);
	}
	else if ((err2 != 0) || (fptr2 == NULL)) {
		printf("MAJOR ERROR: Unable to create the file \'temp.txt\'\n");
		if (fptr) fclose(fptr);
	}
	else {
		char line[64]; // used for storing each line in file
		char buffer[64];// buffer for sprintf()
		snprintf(buffer, sizeof(buffer), "%d", id); // for parsing the ID that the user wants to remove into a String

		while (fgets(line, sizeof(line), fptr) != NULL) {
			line[strcspn(line, "\n")] = '\0'; // remove the trailing newline (we need to do this otherwise it will take the newline into consideration when comparing)
			if (strcmp(line, buffer) == 0) {
				// skip the ID we want to remove (just don't write it)
			}
			else {
				fputs(line, fptr2);
				fputs("\n", fptr2); // put back the newline we removed
			}
		}


		fclose(fptr);
		fclose(fptr2);
		remove("usedIDs.txt");
		rename("temp.txt", "usedIDs.txt");
	}
}


//read the name, id, quantity and price of every item
int DisplayItems()
{
	// the file we want to read from
	FILE* fptr = NULL;
	errno_t err = fopen_s(&fptr, "inventory.txt", "r");

	char readLine[64];

	//if the file cannot be opened or the pointer is empty, stop the program
	if ((err != 0) || (fptr == NULL)) {
		printf("MAJOR ERROR: Unable to open file \'inventory.txt\'\n");
		return 1;
	}
	else
	{
		while (fgets(readLine, sizeof(readLine), fptr) != NULL)
		{
			printf("ID:%s", readLine);
			for (int i = 0; i < 3; i++) // name, quantity, price
			{
				fgets(readLine, sizeof(readLine), fptr);
				if (i == 0)
				{
					printf("Name:");
				}
				else if (i == 1)
				{
					printf("Quantity:");
				}
				else
				{
					printf("Price:$");
				}
				printf("%s", readLine);
			}
			printf("\n");
		}
		fclose(fptr);
		return 0;
	}
}

	// Display item whoms ID is ____
	// Recieves an int and a FILE pointer
	void displayItem(int id, FILE * fptr) {
		char line[64]; // used for storing each line in file
		char buffer[64];// buffer for sprintf(), specifically for storing the now turned INT into STRING
		snprintf(buffer, sizeof(buffer), "%d", id);

		int lineNum = 0; // only lines where lineNum % 4 == 0 are IDs
		while (fgets(line, sizeof(line), fptr) != NULL) {
			line[strcspn(line, "\n")] = '\0'; // remove the trailing newline (we need to do this otherwise it will take the newline into consideration when comparing)
			if (lineNum % 4 == 0 && strcmp(line, buffer) == 0) {
				printf("ID: %s\n", line); // print the id

				for (int i = 0; i < 3; i++) { // print the name, quantity and price
					fgets(line, sizeof(line), fptr);
					// The if statements are simply here to make the displayed data easier to read
					if (i == 0) {
						printf("Name: ");
					}
					else if (i == 1) {
						printf("Quantity: ");
					}
					else {
						printf("Price: $");
					}

					printf("%s", line);
				}
				return;
			}
			lineNum++;
		}
	}
	void updateQuantity(int id)
	{
		char readLine[64];
		FILE* fptr = NULL;
		errno_t err = fopen_s(&fptr, "inventory.txt", "r");
		if ((err != 0) || (fptr == NULL)) {
			printf("MAJOR ERROR: Unable to open file \'inventory.txt\'\n");
			fclose(fptr);
		}
		else
		{
			int newQuantity = 0;
			printf("Enter new quantity: ");
			scanf_s("%d", &newQuantity);

			FILE* temp = NULL;
			if (fopen_s(&temp, "temp.txt", "w") != 0 || temp == NULL) {
				printf("Unable to create temp.txt\n");
				fclose(fptr);
				return;
			}
			else
			{

				while (fgets(readLine, sizeof(readLine), fptr) != NULL) //keep reading lines
				{
					fputs(readLine, temp); //copy ID line

					if (atoi(readLine) == id) //if this ID line is the targeted id
					{
						fgets(readLine, sizeof(readLine), fptr); //name
						fputs(readLine, temp);
						fgets(readLine, sizeof(readLine), fptr); //old quantity, don't copy it
						fprintf(temp, "%d\n", newQuantity);      //write new quantity instead
						fgets(readLine, sizeof(readLine), fptr); //price
						fputs(readLine, temp);
						break;
					}
					else
					{
						for (int i = 0; i < 3; i++) //copy name, quantity, price
						{
							fgets(readLine, sizeof(readLine), fptr);
							fputs(readLine, temp);
						}
					}
				}
				fclose(fptr);
				fclose(temp);
				remove("inventory.txt");
				rename("temp.txt", "inventory.txt");
			}
		}

	}

	void updateCost(int id)
	{
		char readLine[64];
		FILE* fptr = NULL;
		errno_t err = fopen_s(&fptr, "inventory.txt", "r");
		if ((err != 0) || (fptr == NULL)) {
			printf("MAJOR ERROR: Unable to open file \'inventory.txt\'\n");
			fclose(fptr);
		}
		else
		{
			int newPrice = 0;
			printf("Enter new price: ");
			scanf_s("%d", &newPrice);

			FILE* temp = NULL;
			if (fopen_s(&temp, "temp.txt", "w") != 0 || temp == NULL) {
				printf("Unable to create temp.txt\n");
				fclose(fptr);
				return;
			}
			else
			{

				while (fgets(readLine, sizeof(readLine), fptr) != NULL) //keep reading lines
				{
					fputs(readLine, temp); //copy ID line

					if (atoi(readLine) == id) //if this ID line is the targeted id
					{
						fgets(readLine, sizeof(readLine), fptr); //name
						fputs(readLine, temp);                   // keep name
						fgets(readLine, sizeof(readLine), fptr); //quantity
						fputs(readLine, temp);                   // keep quantity (now copied, not replaced)
						fgets(readLine, sizeof(readLine), fptr); // read old price (moves past it)
						fprintf(temp, "%.2f\n", newPrice);       // write new price instead
						break;
					}
					else
					{
						for (int i = 0; i < 3; i++) //copy name, quantity, price
						{
							fgets(readLine, sizeof(readLine), fptr);
							fputs(readLine, temp);
						}
					}
				}
				fclose(fptr);
				fclose(temp);
				remove("inventory.txt");
				rename("temp.txt", "inventory.txt");
			}
		}

	}

	// Sort all items by quantity
	// Display all items from lowest quantity to highest
	void displayLowStockItems() {
		FILE* fptr = NULL;
		errno_t err = fopen_s(&fptr, "inventory.txt", "r"); // for sorting the IDs in order of stock

		FILE* fptr2 = NULL;
		errno_t err2 = fopen_s(&fptr2, "usedIDs.txt", "r"); // for counting the amount of items 
		if (err != 0 || fptr == NULL) {
			printf("FILE ERROR: Unable to read file \'inventory.txt\' in \'displayLowStockItems()\'");
			if (fptr2) fclose(fptr2);
		}
		else if (err2 != 0 || fptr2 == NULL) {
			printf("FILE ERROR: Unable to read file \'usedIDs.txt\' in \'displayLowStockItems()\'");
			if (fptr) fclose(fptr);
		}
		else {
			// count the # of IDs from 'usedIDs.txt' to set the int array to that #
			int counter = 0;
			char line[64];

			while (fgets(line, sizeof(line), fptr2) != NULL) {
				counter++;
			}

			int* array; // the array will store {ID_1, QUANTITY_1, ID_2, QUANTITY_2, etc etc} and then sort them from lowest stock to highest
			array = (int*)malloc((counter * 2) * sizeof(int));

			// we now need to read the ID + QUANTITY
			int lineNum = 0;
			counter = 0; // keep track of current array position
			while (fgets(line, sizeof(line), fptr) != NULL) {
				if (lineNum % 4 == 0 || lineNum % 4 == 2) array[counter++] = atoi(line);
				lineNum++;
			}

			if (counter != 0) {
				// Now bubble sort the quantities
				for (int i = 0; i < counter / 2 - 1; i++) {
					for (int j = 1; j < counter - 2 - 2 * i; j += 2) {
						if (array[j] > array[j + 2]) {
							double tempA = array[j]; // quantity
							double tempB = array[j - 1]; // ID to the quantity
							//swap the quantity values
							array[j] = array[j + 2];
							array[j + 2] = tempA;
							//swap the IDs
							array[j - 1] = array[j + 1];
							array[j + 1] = tempB;
						}
					}
				}
				// Display the quantities
				// Use inventory.txt to search for and display 
				printf("Below are items sorted from lowest stock to highest.\n");
				for (int k = 0; k < counter; k += 2) {
					rewind(fptr);
					displayItem(array[k], fptr);
					printf("\n");

				}
			}
			else {
				printf("The list of items is empty.\n");
			}

			free(array);
			fclose(fptr2);
			fclose(fptr);
		}
	}

	// if 0 is inputted into the parameter the display says the ID has been found
	// if 1 is inputted, the display will instead say the NAME has been found
	bool printItemValues(int i) {
		char input;

		//ask if the user wants to print the item
		if (i == 0) {
			printf("The item ID has been found.\n");
		}
		else {
			printf("The item name has been found.\n");
		}
		do {
			printf("Would you like to print its contents (y/n)? ");
			scanf_s(" %c", &input, 1);
			input = tolower(input);
		} while (input != 'y' && input != 'n');

		return ((input == 'y') ? true : false);
	}


	bool doesIDExist(int id, FILE * fptr) {
		int checkID;
		int checkNum = 0; // for making sure that we are reading specifically the ID and not quantity/price (as those will also be read by fscanf())
		bool found = false;
		while (fscanf_s(fptr, "%d", &checkID) == 1) {
			if (id == checkID) found = true;
			checkNum++;
		}
		return found;
	}

	// return true if unable to open file and false if we displayed the item
	bool printItem(bool found, int id) {
		if (found) {
			bool print = printItemValues(0); // 0 == display shows ID found, 1 == display shows NAME found
			if (print) {
				FILE* fptr2 = NULL;
				errno_t err2 = fopen_s(&fptr2, "inventory.txt", "r");
				if (err2 != 0 || fptr2 == NULL) {
					printf("FILE ERROR: Unable to read file \'inventory.txt\' in printItem(int) function.");
					return true;
				}
				else {
					displayItem(id, fptr2);
					fclose(fptr2);
					return false;
				}
			}
		}
		else {
			printf("Item ID not found. \n");
			return true;
		}
		return false;
	}

	// Search whether or not the id passed in exists
	bool searchItemByID(int id) {
		FILE* fptr = NULL;
		errno_t err = fopen_s(&fptr, "usedIDs.txt", "r");
		if (err != 0 || fptr == NULL) {
			printf("FILE ERROR: Unable to read file \'usedIDs.txt\' in searchItem(int) function.");
			return true;
		}
		else {
			bool found = doesIDExist(id, fptr);
			fclose(fptr);
			return printItem(found, id);
		}
	}

	// The name doesn't need to be 1:1, it is case in-sensitive
	// Returns TRUE if item was found and FALSE if item was not found
	bool searchItemByName(char* name) {
		// first search by name in inventory.txt
		// keep track of when the name was found with a counter
		// use a for loop to go to the ID of that name and print its contents

		FILE* fptr = NULL;
		errno_t err = fopen_s(&fptr, "inventory.txt", "r");

		if (err != 0 || fptr == NULL) {
			printf("FILE ERROR: Unable to read file \'inventory.txt\' in searchItemByName function.");
			return false;
		}
		else {
			char line[64];
			int counter = 0;

			bool found = false;
			while (fgets(line, sizeof(line), fptr) != NULL) {
				line[strcspn(line, "\n")] = '\0'; // remove the trailing newline (we need to do this otherwise it will take the newline into consideration when comparing)
				if ((_stricmp(name, line)) == 0 && (counter % 4) == 1) {
					found = true;
					break;// if we found the name (specifically the name and not a number that was a read as a string), exit the loop
				}
				counter++;
			}

			if (found) {
				bool print = printItemValues(1);

				if (print) {
					rewind(fptr); // now we must rewind to the ID where the name was found
					for (int i = 0; i < counter; i++) {
						fgets(line, sizeof(line), fptr);
					}

					//print them
					for (int i = 0; i < 4; i++) {
						switch (i) {
						case 0:
							printf("ID: %s", line);
							break;
						case 1:
							printf("Name: %s", line);
							break;
						case 2:
							printf("Quantity: %s", line);
							break;
						case 3:
							printf("Price: $%s", line);
							break;
						}
						fgets(line, sizeof(line), fptr);
					}
				}
			}
			else {
				printf("Item name not found. \n");
				fclose(fptr);
				return false;
			}

			fclose(fptr);
			return true;
		}
	}




	/*
	How to update the values ?
	-search for it by id
	- The user gets 2 options(pretty self - explantory for what you'd need to do after that):
		* update quantity
		* update item price
		- FOR MORE INFO GO TO removeItem() function as it has the main logic for how to remove / overwrite data in file
	*/



