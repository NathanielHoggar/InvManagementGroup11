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

int pickID() {
	int id;
	printf("Enter the item ID: ");
	while ((scanf_s("%d", &id) != 1) || getchar() != '\n') {
		while (getchar() != '\n');
		printf("Invalid input. Enter the item ID: ");
	}
	return id;
}

int main(void) {
	checkFilesExist(); // MUST BE THE VERY FIRST THING THAT'S RUN
	printWelcome();

	bool running = true;
	while (running) {
		switch (printMainMenu()) {
		case 1: {
			struct item newItem;
			addItem(&newItem);
			break;
		}
		case 2: {
			int id = pickID();
			removeItem(id);
			removeUsedID(id);
			break;
		}
		case 3:
			switch (printSearchMenu()) {
			case 1:
				searchItemByID(pickID());
				break;
			case 2: {
				char name[64];
				printf("Enter the name of the item: ");
				scanf_s(" %63[^\n]", name, (unsigned)sizeof(name));
				searchItemByName(name);
				break;
			}
			case 0:
				break;
			default:
				printf("Invalid choice.\n");
				break;
			}
			break;
		case 4:
			updateQuantity(pickID());
			break;
		case 5:
			updateCost(pickID());
			break;
		case 6:
			DisplayItems();
			break;
		case 7:
			displayLowStockItems();
			break;
		case 0:
			printf("Goodbye!\n");
			running = 0;
			break;
		default:
			printf("Invalid choice. Please try again.\n");
			break;
		}
		printf("\n");
	}

	return 0;
}