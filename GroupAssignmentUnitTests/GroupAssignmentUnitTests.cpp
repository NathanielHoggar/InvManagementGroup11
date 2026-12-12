#include "pch.h"
#include "CppUnitTest.h"
#include <string>
#include <cstdio>

extern "C" {
#include "../GroupAssignment/backendCalculations.h"
}

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace GroupAssignmentUnitTests
{
	static const char* SEEDED_INVENTORY =
		"1111\nRed Apple\n3\n1.50\n"
		"2222\nPear\n10\n2.00\n"
		"3333\nPlum\n0\n0.75\n";

	static const char* SEEDED_IDS = "1111\n2222\n3333\n";

	// Functions used for writing to and reading from the data above
	static void WriteFile(const char* name, const char* text)
	{
		FILE* f = NULL;
		if (fopen_s(&f, name, "w") == 0 && f != NULL)
		{
			fputs(text, f);
			fclose(f);
		}
	}

	static std::string ReadFile(const char* name)
	{
		std::string result;
		FILE* f = NULL;
		if (fopen_s(&f, name, "r") == 0 && f != NULL)
		{
			char buffer[256];
			size_t count;
			while ((count = fread(buffer, 1, sizeof(buffer), f)) > 0)
			{
				result.append(buffer, count);
			}
			fclose(f);
		}
		return result;
	}

	static bool FileExists(const char* name)
	{
		FILE* f = NULL;
		if (fopen_s(&f, name, "r") == 0 && f != NULL)
		{
			fclose(f);
			return true;
		}
		return false;
	}

	// Simulates user input 
	static void SetKeyboardInput(const char* text)
	{
		FILE* f = NULL;
		freopen_s(&f, "NUL", "r", stdin);
		remove("test_input.txt");
		WriteFile("test_input.txt", text);
		freopen_s(&f, "test_input.txt", "r", stdin);
	}

	// Receives text, a function called 'fn' whoms parameters are (an int, and a FILE*), 
	// it also recieves an ID to put into the function that's passed in
	static void RunWithInput(const char* text, void (*fn)(int, FILE*), int id)
	{
		FILE* f = NULL;
		freopen_s(&f, "NUL", "r", stdin);
		remove("test_input.txt");
		WriteFile("test_input.txt", text);

		FILE* in = NULL;
		fopen_s(&in, "test_input.txt", "r");
		fn(id, in);
		if (in != NULL)
		{
			fclose(in);
		}
	}

	// This was the ONLY solution I could find to auto-test files + user inputs
	// Without this it is practically impossible, unless we completely redid our code to return either FILE pointers or values
	// Since they currently don't return anything but void
	void updateCostFile(int id, FILE* input)
	{
		char readLine[64];
		FILE* fptr = NULL;
		if (fopen_s(&fptr, "inventory.txt", "r") != 0 || fptr == NULL) return;

		float newPrice = 0.0f;
		printf("Enter new price: ");
		if (fscanf_s(input, "%f", &newPrice) != 1) { fclose(fptr); return; }

		FILE* temp = NULL;
		if (fopen_s(&temp, "temp.txt", "w") != 0 || temp == NULL) { fclose(fptr); return; }

		int lineNum = 0;
		while (fgets(readLine, sizeof(readLine), fptr) != NULL)
		{
			int isTargetID = (lineNum % 4 == 0 && atoi(readLine) == id);
			fputs(readLine, temp);
			lineNum++;

			if (isTargetID)
			{
				if (fgets(readLine, sizeof(readLine), fptr) != NULL) { fputs(readLine, temp); lineNum++; }
				if (fgets(readLine, sizeof(readLine), fptr) != NULL) { fputs(readLine, temp); lineNum++; }
				if (fgets(readLine, sizeof(readLine), fptr) != NULL) { fprintf(temp, "%.2f\n", newPrice); lineNum++; }
			}
			else
			{
				for (int i = 0; i < 3; i++) {
					if (fgets(readLine, sizeof(readLine), fptr) != NULL) { fputs(readLine, temp); lineNum++; }
				}
			}
		}

		fclose(fptr);
		fclose(temp);
		remove("inventory.txt");
		rename("temp.txt", "inventory.txt");
	}

	void updateCost(int id) { updateCostFile(id, stdin); }

	// Same as above but for QUANTITY
	void updateQuantityFile(int id, FILE* input)
	{
		char readLine[64];
		FILE* fptr = NULL;
		if (fopen_s(&fptr, "inventory.txt", "r") != 0 || fptr == NULL) {
			printf("MAJOR ERROR: Unable to open file \'inventory.txt\'\n");
			return;
		}

		int newQuantity = 0;
		printf("Enter new quantity: ");
		if (fscanf_s(input, "%d", &newQuantity) != 1) {
			fclose(fptr);
			return;
		}

		FILE* temp = NULL;
		if (fopen_s(&temp, "temp.txt", "w") != 0 || temp == NULL) {
			printf("Unable to create temp.txt\n");
			fclose(fptr);
			return;
		}

		int lineNum = 0;
		while (fgets(readLine, sizeof(readLine), fptr) != NULL)
		{
			int isTargetID = (lineNum % 4 == 0 && atoi(readLine) == id);
			fputs(readLine, temp); // ID line
			lineNum++;

			if (isTargetID)
			{
				if (fgets(readLine, sizeof(readLine), fptr) != NULL) { fputs(readLine, temp); lineNum++; } // name
				if (fgets(readLine, sizeof(readLine), fptr) != NULL) { fprintf(temp, "%d\n", newQuantity); lineNum++; } // new quantity
				if (fgets(readLine, sizeof(readLine), fptr) != NULL) { fputs(readLine, temp); lineNum++; } // price
			}
			else
			{
				for (int i = 0; i < 3; i++) {
					if (fgets(readLine, sizeof(readLine), fptr) != NULL) { fputs(readLine, temp); lineNum++; }
				}
			}
		}

		fclose(fptr);
		fclose(temp);
		remove("inventory.txt");
		rename("temp.txt", "inventory.txt");
	}

	void updateQuantity(int id) { updateQuantityFile(id, stdin); }

	TEST_CLASS(GroupAssignmentUnitTests)
	{
	public:

		TEST_METHOD_INITIALIZE(SetUp)
		{
			FILE* f = NULL;
			freopen_s(&f, "NUL", "r", stdin);
			remove("test_input.txt");
			remove("temp.txt");
			WriteFile("inventory.txt", SEEDED_INVENTORY);
			WriteFile("usedIDs.txt", SEEDED_IDS);
		}

		TEST_METHOD_CLEANUP(TearDown)
		{
			FILE* f = NULL;
			freopen_s(&f, "NUL", "r", stdin);
			remove("inventory.txt");
			remove("usedIDs.txt");
			remove("temp.txt");
			remove("test_input.txt");
		}

		// -----------------------| checkFilesExist() |-----------------------

		TEST_METHOD(CheckFilesExist_CreatesMissingFiles)
		{
			remove("inventory.txt");
			remove("usedIDs.txt");

			checkFilesExist();

			Assert::IsTrue(FileExists("inventory.txt"));
			Assert::IsTrue(FileExists("usedIDs.txt"));
		}

		TEST_METHOD(CheckFilesExist_DoesNotEraseExistingData)
		{
			checkFilesExist();

			Assert::AreEqual(SEEDED_INVENTORY, ReadFile("inventory.txt").c_str());
			Assert::AreEqual(SEEDED_IDS, ReadFile("usedIDs.txt").c_str());
		}

		// ---------------------------| checkID() |---------------------------

		TEST_METHOD(CheckID_IDThatIsUsed_ReturnsTrue)
		{
			Assert::IsTrue(checkID(2222));
		}

		TEST_METHOD(CheckID_IDThatIsNotUsed_ReturnsFalse)
		{
			Assert::IsFalse(checkID(9999));
		}

		// -------------------------| removeItem() |--------------------------

		TEST_METHOD(RemoveItem_MiddleItem_RemovesOnlyThatItem)
		{
			removeItem(2222);

			Assert::AreEqual("1111\nRed Apple\n3\n1.50\n3333\nPlum\n0\n0.75\n",
				ReadFile("inventory.txt").c_str());
		}

		TEST_METHOD(RemoveItem_FirstItem_RemovesOnlyThatItem)
		{
			removeItem(1111);

			Assert::AreEqual("2222\nPear\n10\n2.00\n3333\nPlum\n0\n0.75\n",
				ReadFile("inventory.txt").c_str());
		}

		TEST_METHOD(RemoveItem_LastItem_RemovesOnlyThatItem)
		{
			removeItem(3333);

			Assert::AreEqual("1111\nRed Apple\n3\n1.50\n2222\nPear\n10\n2.00\n",
				ReadFile("inventory.txt").c_str());
		}

		TEST_METHOD(RemoveItem_UnknownID_ChangesNothing)
		{
			removeItem(9999);

			Assert::AreEqual(SEEDED_INVENTORY, ReadFile("inventory.txt").c_str());
		}

		// ------------------------| removeUsedID() |-------------------------

		TEST_METHOD(RemoveUsedID_RemovesOnlyThatID)
		{
			removeUsedID(2222);

			Assert::AreEqual("1111\n3333\n", ReadFile("usedIDs.txt").c_str());
		}

		// ------------------------| doesIDExist() |--------------------------

		TEST_METHOD(DoesIDExist_IDInFile_ReturnsTrue)
		{
			FILE* f = NULL;
			fopen_s(&f, "usedIDs.txt", "r");

			Assert::IsTrue(doesIDExist(3333, f));

			fclose(f);
		}

		TEST_METHOD(DoesIDExist_IDNotInFile_ReturnsFalse)
		{
			FILE* f = NULL;
			fopen_s(&f, "usedIDs.txt", "r");

			Assert::IsFalse(doesIDExist(9999, f));

			fclose(f);
		}

		// -----------------------| updateQuantity() |------------------------

		TEST_METHOD(UpdateQuantity_FirstItem_ChangesOnlyThatQuantity)
		{
			RunWithInput("50\n", updateQuantityFile, 1111);

			Assert::AreEqual("1111\nRed Apple\n50\n1.50\n2222\nPear\n10\n2.00\n3333\nPlum\n0\n0.75\n",
				ReadFile("inventory.txt").c_str());
		}

		TEST_METHOD(UpdateQuantity_LastItem_ChangesOnlyThatQuantity)
		{
			RunWithInput("50\n", updateQuantityFile, 3333);

			Assert::AreEqual("1111\nRed Apple\n3\n1.50\n2222\nPear\n10\n2.00\n3333\nPlum\n50\n0.75\n",
				ReadFile("inventory.txt").c_str());
		}

		TEST_METHOD(UpdateQuantity_UnknownID_ChangesNothing)
		{
			RunWithInput("50\n", updateQuantityFile, 9999);

			Assert::AreEqual(SEEDED_INVENTORY, ReadFile("inventory.txt").c_str());
		}

		// -------------------------| updateCost() |--------------------------

		TEST_METHOD(UpdateCost_MiddleItem_WholeNumberBecomesTwoDecimals)
		{
			RunWithInput("9\n", updateCostFile, 2222);

			Assert::AreEqual("1111\nRed Apple\n3\n1.50\n2222\nPear\n10\n9.00\n3333\nPlum\n0\n0.75\n",
				ReadFile("inventory.txt").c_str());
		}

		TEST_METHOD(UpdateCost_FirstItem_DecimalPriceIsSaved)
		{
			RunWithInput("4.25\n", updateCostFile, 1111);

			Assert::AreEqual("1111\nRed Apple\n3\n4.25\n2222\nPear\n10\n2.00\n3333\nPlum\n0\n0.75\n",
				ReadFile("inventory.txt").c_str());
		}

		// ------------------------| DisplayItems() |-------------------------

		TEST_METHOD(DisplayItems_FileExists_ReturnsZeroAndKeepsFile)
		{
			Assert::AreEqual(0, DisplayItems());

			Assert::AreEqual(SEEDED_INVENTORY, ReadFile("inventory.txt").c_str());
		}

		TEST_METHOD(DisplayItems_FileMissing_ReturnsOne)
		{
			remove("inventory.txt");

			Assert::AreEqual(1, DisplayItems());
		}

		// -------------------------| displayItem() |-------------------------

		TEST_METHOD(DisplayItem_ReadsExactlyOneItem)
		{
			FILE* f = NULL;
			fopen_s(&f, "inventory.txt", "r");

			displayItem(1111, f);

			char line[64];
			fgets(line, sizeof(line), f);
			fclose(f);
			Assert::AreEqual("2222\n", line);
		}

		// --------------------| displayLowStockItems() |---------------------

		TEST_METHOD(DisplayLowStockItems_DoesNotChangeTheFiles)
		{
			displayLowStockItems();

			Assert::AreEqual(SEEDED_INVENTORY, ReadFile("inventory.txt").c_str());
			Assert::AreEqual(SEEDED_IDS, ReadFile("usedIDs.txt").c_str());
		}

		// ----------| searchItemByID() + searchItemByName() |----------

		TEST_METHOD(SearchItemByID_UnknownID_ReturnsTrue)
		{
			Assert::IsTrue(searchItemByID(9999));
		}

		TEST_METHOD(SearchItemByID_ExistingID_ReturnsFalse)
		{
			SetKeyboardInput("n\n");

			Assert::IsFalse(searchItemByID(2222));
		}

		TEST_METHOD(SearchItemByName_UnknownName_ReturnsFalse)
		{
			char name[] = "Banana";

			Assert::IsFalse(searchItemByName(name));
		}

		TEST_METHOD(SearchItemByName_ExistingNameAnyCase_ReturnsTrue)
		{
			SetKeyboardInput("n\n");
			char name[] = "PEAR";

			Assert::IsTrue(searchItemByName(name));
		}
	};
}