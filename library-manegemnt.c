#include <stdio.h>
#include <string.h>

#define MAX_RECORDS 100
#define TEXT_SIZE 32

struct book
{
    int id;
    char name[TEXT_SIZE];
    char author[TEXT_SIZE];
    int totalcopies;
    int availablecopies;
};

struct issued
{
    char stnm[TEXT_SIZE];
    int stid;
    int id;
    char name[TEXT_SIZE];
    char author[TEXT_SIZE];
};

struct book book[MAX_RECORDS];
struct issued std[MAX_RECORDS];

int added = 0;
int issue = 0;

/* ---------- FILE HANDLING ---------- */

void savebook(void)
{
    FILE *fp = fopen("books.dat", "wb");

    if (fp == NULL)
    {
        printf("Error: Could not open books.dat for writing.\n");
        return;
    }

    size_t written = fwrite(book, sizeof(book[0]), added, fp);

    if (written != (size_t)added)
    {
        printf("Error: Not all book records were saved.\n");
    }

    fclose(fp);
}

void saveissued(void)
{
    FILE *fp = fopen("issued.dat", "wb");

    if (fp == NULL)
    {
        printf("Error: Could not open issued.dat for writing.\n");
        return;
    }

    size_t written = fwrite(std, sizeof(std[0]), issue, fp);

    if (written != (size_t)issue)
    {
        printf("Error: Not all issue records were saved.\n");
    }

    fclose(fp);
}

void saveData(void)
{
    savebook();
    saveissued();
}

void loadbook(void)
{
    FILE *fp = fopen("books.dat", "rb");

    if (fp == NULL)
    {
        printf("No existing book file found. Starting with an empty library.\n");
        added = 0;
        return;
    }

    added = (int)fread(book, sizeof(book[0]), MAX_RECORDS, fp);

    if (ferror(fp))
    {
        printf("Error while reading books.dat.\n");
        added = 0;
    }

    fclose(fp);
    printf("%d book record(s) loaded.\n", added);
}

void loadissued(void)
{
    FILE *fp = fopen("issued.dat", "rb");

    if (fp == NULL)
    {
        printf("No existing issue file found. Starting with no issue records.\n");
        issue = 0;
        return;
    }

    issue = (int)fread(std, sizeof(std[0]), MAX_RECORDS, fp);

    if (ferror(fp))
    {
        printf("Error while reading issued.dat.\n");
        issue = 0;
    }

    fclose(fp);
    printf("%d issue record(s) loaded.\n", issue);
}

/* ---------- MENU AND DISPLAY ---------- */

void displaymenu(void)
{
    printf("\n==== LIBRARY MANAGEMENT SYSTEM ====\n");
    printf("1. ADD BOOK\n");
    printf("2. DISPLAY BOOK\n");
    printf("3. DISPLAY ISSUE RECORDS\n");
    printf("4. SEARCH BOOK\n");
    printf("5. DELETE BOOK\n");
    printf("6. ISSUE BOOK\n");
    printf("7. RETURN BOOK\n");
    printf("8. EXIT\n");
}

void display(void)
{
    if (added == 0)
    {
        printf("No books are added!\n");
        return;
    }

    for (int i = 0; i < added; i++)
    {
        printf("\nID: %d\n", book[i].id);
        printf("Name: %s\n", book[i].name);
        printf("Author: %s\n", book[i].author);
        printf("Total copies: %d\n", book[i].totalcopies);
        printf("Available copies: %d\n", book[i].availablecopies);
    }
}

void displayissuerecords(void)
{
    if (issue == 0)
    {
        printf("No books are currently issued.\n");
        return;
    }

    for (int i = 0; i < issue; i++)
    {
        printf("\nBook name: %s\n", std[i].name);
        printf("Book ID: %d\n", std[i].id);
        printf("Student name: %s\n", std[i].stnm);
        printf("Student ID: %d\n", std[i].stid);
    }
}

/* ---------- BOOK OPERATIONS ---------- */

void addbook(void)
{
    int tempid;
    int quantity;
    int matching = 0;

    if (added >= MAX_RECORDS)
    {
        printf("The library is full!\n");
        return;
    }

    printf("Enter book ID: ");
    if (scanf("%d", &tempid) != 1)
    {
        printf("Invalid ID.\n");
        return;
    }

    for (int i = 0; i < added; i++)
    {
        if (tempid == book[i].id)
        {
            printf("Duplicate book ID!\n");
            matching = 1;
            break;
        }
    }

    if (matching)
    {
        return;
    }

    printf("Enter book name: ");
    scanf(" %31[^\n]", book[added].name);

    printf("Enter author name: ");
    scanf(" %31[^\n]", book[added].author);

    printf("Enter total quantity: ");
    if (scanf("%d", &quantity) != 1 || quantity <= 0)
    {
        printf("Invalid quantity. Book was not added.\n");
        return;
    }

    book[added].id = tempid;
    book[added].totalcopies = quantity;
    book[added].availablecopies = quantity;

    added++;

    saveData();
    printf("Book added and saved successfully!\n");
}

void searchbook(void)
{
    int choice;
    int searchID;
    int found;
    char searchText[TEXT_SIZE];

    do
    {
        printf("\n1. Search by ID\n");
        printf("2. Search by name\n");
        printf("3. Search by author\n");
        printf("4. Back\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input.\n");
            return;
        }

        found = 0;

        switch (choice)
        {
        case 1:
            printf("Enter book ID: ");
            scanf("%d", &searchID);

            for (int i = 0; i < added; i++)
            {
                if (book[i].id == searchID)
                {
                    found = 1;
                    printf("\nBook found!\n");
                    printf("Name: %s\n", book[i].name);
                    printf("Author: %s\n", book[i].author);
                    printf("Available copies: %d\n", book[i].availablecopies);
                    break;
                }
            }

            if (!found)
                printf("Book not found!\n");
            break;

        case 2:
            printf("Enter book name: ");
            scanf(" %31[^\n]", searchText);

            for (int i = 0; i < added; i++)
            {
                if (strcmp(searchText, book[i].name) == 0)
                {
                    found = 1;
                    printf("\nBook found!\n");
                    printf("ID: %d\n", book[i].id);
                    printf("Author: %s\n", book[i].author);
                    printf("Available copies: %d\n", book[i].availablecopies);
                    break;
                }
            }

            if (!found)
                printf("Book not found!\n");
            break;

        case 3:
            printf("Enter author name: ");
            scanf(" %31[^\n]", searchText);

            for (int i = 0; i < added; i++)
            {
                if (strcmp(searchText, book[i].author) == 0)
                {
                    found = 1;
                    printf("\nBook found!\n");
                    printf("ID: %d\n", book[i].id);
                    printf("Name: %s\n", book[i].name);
                    printf("Available copies: %d\n", book[i].availablecopies);
                }
            }

            if (!found)
                printf("No books found for this author.\n");
            break;

        case 4:
            printf("Returning to main menu.\n");
            break;

        default:
            printf("Enter a valid choice.\n");
        }

    } while (choice != 4);
}

void deletebook(void)
{
    int searchID;
    int found = 0;

    printf("Enter book ID to delete: ");
    scanf("%d", &searchID);

    /* Do not delete a book that has an active issue record. */
    for (int i = 0; i < issue; i++)
    {
        if (std[i].id == searchID)
        {
            printf("This book is currently issued and cannot be deleted.\n");
            return;
        }
    }

    for (int i = 0; i < added; i++)
    {
        if (book[i].id == searchID)
        {
            for (int j = i; j < added - 1; j++)
            {
                book[j] = book[j + 1];
            }

            added--;
            found = 1;
            saveData();
            printf("Book deleted and changes saved successfully!\n");
            break;
        }
    }

    if (!found)
    {
        printf("Book not found!\n");
    }
}

/* ---------- ISSUE AND RETURN OPERATIONS ---------- */

void issuebook(void)
{
    int searchID;
    int studentID;
    int bookIndex = -1;

    if (issue >= MAX_RECORDS)
    {
        printf("Issue record storage is full.\n");
        return;
    }

    printf("Enter book ID: ");
    scanf("%d", &searchID);

    printf("Enter student ID: ");
    scanf("%d", &studentID);

    for (int i = 0; i < issue; i++)
    {
        if (std[i].stid == studentID && std[i].id == searchID)
        {
            printf("This book is already issued to this student.\n");
            return;
        }
    }

    for (int i = 0; i < added; i++)
    {
        if (book[i].id == searchID)
        {
            bookIndex = i;
            break;
        }
    }

    if (bookIndex == -1)
    {
        printf("Book not found!\n");
        return;
    }

    if (book[bookIndex].availablecopies <= 0)
    {
        printf("No copies are currently available.\n");
        return;
    }

    printf("Enter student name: ");
    scanf(" %31[^\n]", std[issue].stnm);

    std[issue].stid = studentID;
    std[issue].id = book[bookIndex].id;
    strcpy(std[issue].name, book[bookIndex].name);
    strcpy(std[issue].author, book[bookIndex].author);

    book[bookIndex].availablecopies--;
    issue++;

    saveData();
    printf("Book issued and records saved successfully!\n");
}

void returnbook(void)
{
    int searchID;
    int studentID;
    int issueIndex = -1;
    int bookIndex = -1;

    if (issue <= 0)
    {
        printf("No books have been issued.\n");
        return;
    }

    printf("Enter book ID to return: ");
    scanf("%d", &searchID);

    printf("Enter student ID: ");
    scanf("%d", &studentID);

    for (int i = 0; i < issue; i++)
    {
        if (std[i].id == searchID && std[i].stid == studentID)
        {
            issueIndex = i;
            break;
        }
    }

    if (issueIndex == -1)
    {
        printf("Matching issue record not found.\n");
        return;
    }

    for (int i = 0; i < added; i++)
    {
        if (book[i].id == searchID)
        {
            bookIndex = i;
            break;
        }
    }

    if (bookIndex == -1)
    {
        printf("Book not found in inventory. Cannot complete return.\n");
        return;
    }

    printf("Student name: %s\n", std[issueIndex].stnm);
    printf("Returned book: %s\n", std[issueIndex].name);

    if (book[bookIndex].availablecopies < book[bookIndex].totalcopies)
    {
        book[bookIndex].availablecopies++;
    }

    for (int i = issueIndex; i < issue - 1; i++)
    {
        std[i] = std[i + 1];
    }

    issue--;

    saveData();
    printf("Book returned and records saved successfully!\n");
}

/* ---------- MAIN FUNCTION ---------- */

int main(void)
{
    int choice;

    /* Load saved records before showing the menu. */
    loadbook();
    loadissued();

    do
    {
        displaymenu();
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input. Exiting program.\n");
            break;
        }

        switch (choice)
        {
        case 1:
            addbook();
            break;

        case 2:
            display();
            break;

        case 3:
            displayissuerecords();
            break;

        case 4:
            searchbook();
            break;

        case 5:
            deletebook();
            break;

        case 6:
            issuebook();
            break;

        case 7:
            returnbook();
            break;

        case 8:
            /* Save once more before exiting. */
            saveData();
            printf("Exiting Library Management System...\n");
            break;

        default:
            printf("Please select a valid option!\n");
        }

    } while (choice != 8);

    return 0;
}
