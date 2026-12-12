#include <stdio.h>
#include "../backendCalculations.h"

void printWelcome() {
	printf("\n");
	printf(" **********************\n");
	printf("**     Welcome to     **\n");
	printf("** Inventory Manager  **\n");
	printf(" **********************\n");
}

int printMainMenu() {
	printf("1. Add Inventory Item\n");
	printf("2. Remove Inventory Item\n");
	printf("3. Search Inventory Item\n");
	printf("4. Update Item Quantity\n");
	printf("5. Update Item Price\n");
	printf("6. Display All Inventory Items\n");
	printf("7. Display Low Stock Items\n");
	printf("0. Exit\n");

	int menuChoice;

	printf("Enter number: ");
	scanf_s("%d", &menuChoice);

	int c;
	while ((c = getchar()) != '\n' && c != EOF) {
		menuChoice = 9;
	}

	return menuChoice;
}

int printSearchMenu() {
	printf("1. Search by ID\n");
	printf("2. Search by Name\n");
	printf("0. Back\n");

	int searchChoice;

	printf("Enter number: ");
	scanf_s("%d", &searchChoice);

	int c;
	while ((c = getchar()) != '\n' && c != EOF) {
		searchChoice = 9;
	}

	return searchChoice;
}

int main(void) {
	checkFilesExist(); // MUST BE THE VERY FIRST THING THAT'S RUN
	// ADD CODE BELOW //

	return 0;
}