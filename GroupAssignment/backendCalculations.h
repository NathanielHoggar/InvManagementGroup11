#pragma once
#include <stdio.h> // FILE
#include <stdbool.h> // bool

// Used for storing the necessary required information on item _X_
struct item {
	char name[64];
	int id;
	int quantity;
	float price;
};

// ----| File setup / ID handling |----
void checkFilesExist(void);
bool checkID(int id);

// ----| Getting input for a new item |----
void getName(struct item* item);
void getID(struct item* item);
void getQuantity(struct item* item);
void getPrice(struct item* item);

// ----| Adding / removing items |----
void printToInventoryFile(struct item* item);
void addItem(struct item* item);
void removeItem(int id);
void removeUsedID(int id);

// ----| Displaying items |----
int DisplayItems(void);
void displayItem(int id, FILE* fptr);
void displayLowStockItems(void);

// ----| Searching |----
bool printItemValues(int i);
bool doesIDExist(int id, FILE* fptr);
bool printItem(bool found, int id);
bool searchItemByID(int id);
bool searchItemByName(char* name);

// ----| Updating items | ----
void updateQuantity(int id);
void updateCost(int id);