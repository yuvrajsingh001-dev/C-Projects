
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct issued
{
    char stnm[32];
    int stid;
    int id;
    char name[32];
    char author[32];
};

struct book
{
    int id;
    char name[32];
    char author[32];
    int totalcopies;
    int availablecopies;
};

int main()
{
    int choice = 0;
    int added = 0;
    int ser;
    int found = 0;
    int issue = 0;
    int sid;
    int bfound = 0;
    int tempid;
    int matching = 0;
    int tempquantity = 0;
    int serchoice;
    char serc[32];
    int tempstdid;

    struct issued std[100];
    struct book book[100];

    struct book *books = book;

    do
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

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            matching = 0;

            if (added >= 100)
            {
                printf("The library is full!\n");
                break;
            }

            printf("Enter book ID: ");
            scanf("%d", &tempid);
            for (int i = 0; i < added; i++)
            {
                if (tempid == book[i].id)
                {
                    printf(" Duplicate book id !\n");
                    matching = 1;
                    break;
                }
            }
            if (matching == 0)
            {
                book[added].id = tempid;
                added++;
                printf("Enter book name: ");
                scanf(" %31[^\n]", books[added - 1].name);

                printf("Enter author name: ");
                scanf(" %31[^\n]", books[added - 1].author);

                printf("Enter total quantity: ");
                scanf("%d", &tempquantity);
                while (tempquantity <= 0)
                {
                    printf("Enter Vaild Book Quantity\n");
                    printf("Enter Book Quantity\n");
                    scanf("%d", &tempquantity);
                }

                books[added - 1].availablecopies = tempquantity;

                printf("Book added successfully!\n");
            }

            break;

        case 2:

            if (added == 0)
            {
                printf("No books are added!\n");
                break;
            }

            for (int i = 0; i < added; i++)
            {
                printf("\nID: %d\n", books[i].id);
                printf("Name: %s\n", books[i].name);
                printf("Author: %s\n", books[i].author);
                printf("Total copies: %d\n", books[i].totalcopies);
                printf("Available copies: %d\n",
                       books[i].availablecopies);
            }

            break;
        case 3:
            for (int i = 0; i < issue; i++)
            {
                printf("Book name: %s\n", std[i].name);
                printf("Book id: %d\n", std[i].id);
                printf("student name: %s\n", std[i].stnm);
                printf("student id: %d\n", std[i].stid);
            }
            break;
        case 4:

            printf("Please select how you want search the book \n 1. Search by ID \n 2.Search by name\n3. search by author\n 4. Back\n");
            scanf("%d", &serchoice);

            do
            {
                switch (serchoice)
                {
                case 1:
                    printf("Enter book ID to search: ");
                    scanf("%d", &ser);

                    found = 0;
                    bfound = 0;

                    for (int i = 0; i < added; i++)
                    {
                        if (books[i].id == ser)
                        {
                            printf("\nBook found!\n");
                            printf("Name: %s\n", book[i].name);
                            printf("Author: %s\n", book[i].author);
                            printf("Available copies: %d\n", book[i].availablecopies);

                            found = 1;
                            break;
                        }
                    }

                    if (found == 0)
                    {
                        printf("Book not found!\n");
                        break;
                    }
                    serchoice = 4;
                    break;

                case 2:
                    printf("Enter the name of the book\n");
                    scanf("%s", serc);
                    bfound = 1;

                    found = 0;
                    for (int i = 0; i < added; i++)
                    {
                        bfound = (strcmp(serc, book[i].name));

                        if (bfound == 0)
                        {
                            printf("\nBook found!\n");
                            printf("Name: %s\n", book[i].name);
                            printf("Author: %s\n", book[i].author);
                            printf("Available copies: %d\n", book[i].availablecopies);

                            found = 1;
                            break;
                        }
                        if (bfound == 1)
                        {
                            printf("Book not Found !\n");
                            break;
                        }
                    }
                    serchoice = 4;

                    break;
                case 3:
                    printf("Enter the name of the author\n");
                    scanf("31[^n]", serc);
                    bfound = 1;
                    found = 0;

                    for (int i = 0; i < added; i++)
                    {
                        bfound = strcmp(serc, book[i].author);
                        if (bfound == 0)
                        {
                            printf("\nBook found!\n");
                            printf("Name: %s\n", book[i].name);
                            printf("Author: %s\n", book[i].author);
                            printf("Available copies: %d\n", book[i].availablecopies);

                            found = 1;
                            break;
                        }
                    }

                    if (found == 0)
                    {
                        printf("Book Not Found !\n");
                        break;
                    }
                    serchoice = 4;
                    break;

                case 4:
                    printf("Returning to Main Menu\n");
                    break;

                default:
                    printf("Enter Valid Choice\n");
                    break;
                }
            } while (serchoice != 4);

            break;

        case 5:

            printf("Enter book ID to delete: ");
            scanf("%d", &ser);
            found = 0;

            for (int i = 0; i < issue; i++)
            {
                if (ser == std[i].id)
                {
                    found = 2;
                    break;
                }
            }

            if (found == 2)
            {
                printf("Book is already issues cannot be deleted \n");
                break;
            }
            else
            {

                for (int i = 0; i < added; i++)
                {

                    if (books[i].id == ser)
                    {
                        for (int j = i; j < added - 1; j++)
                        {
                            books[j] = books[j + 1];
                        }

                        added--;
                        found = 1;

                        printf("Book deleted successfully!\n");
                        break;
                    }
                }
            }

            if (found == 0)
            {
                printf("Book not found!\n");
            }

            break;

        case 6:
            found = 0;
            matching = 0;
            if (issue >= 100)
            {
                printf("Issued stection is full can not issue more books!");
                break;
            }
            else
            {

                printf("Enter the book id\n");
                scanf("%d", &ser);
                printf("Enter the Student Id\n");
                scanf("%d", &tempstdid);

                for (int i = 0; i < issue; i++)
                {
                    if (tempstdid == std[i].stid)
                    {
                        if (ser == std[i].id)
                        {
                            matching = 1;
                            break;
                        }
                        else{
                            matching=0;
                            
                        }
                    }
                }
                if (matching == 0)
                {
                    for (int i = 0; i < added; i++)
                    {
                        if (ser == book[i].id)
                        {
                            found = 1;

                            if (book[i].availablecopies > 0)
                            {

                                printf("Enter the name of the student\n");
                                scanf(" %31[^\n]", std[issue].stnm);
                                std[issue].stid = tempstdid;

                                strcpy(std[issue].name, book[i].name);
                                std[issue].id = book[i].id;
                                strcpy(std[issue].author, book[i].author);
                                book[i].availablecopies--;

                                issue++;
                                printf("Book issues sucessfully !\n");
                                break;
                            }
                            else
                            {
                                printf("Book Not Available ");
                            }
                        }
                    }
                }

                if (found == 0&&matching!=1)
                {
                    printf("Book Not Found !\n");
                }
                if (matching == 1)
                {
                    printf("the book is already issued to the student\n");
                }

                break;
            }

        case 7:

            found = 0;
            bfound = 0;
            if (issue <= 0)
            {
                printf("No Books Issues yet!\n");
                break;
            }
            printf("Enter The Book id you want to return\n");
            scanf("%d", &ser);
            printf("Enter The Student id who want's to return the book\n");
            scanf("%d", &sid);
            for (int i = 0; i < issue; i++)
            {
                if (ser == std[i].id && sid == std[i].stid)
                {
                    found = 1;
                    printf("Student name: %s\n", std[i].stnm);
                    printf("Issued Book: %s\n", std[i].name);

                    for (int j = 0; j < added; j++)
                    {
                        if (ser == books[j].id)
                        {
                            bfound = 1;
                            books[j].availablecopies++;
                            for (int k = i; k < issue - 1; k++)
                            {
                                std[k] = std[k + 1];
                            }
                            issue--;
                            printf("Book returned sucessfully!\n");
                            break;
                        }
                    }
                    break;
                }
            }
            if (found == 0)
            {
                printf("book id not found in issued database\n");
                break;
            }
            if (bfound == 0)
            {
                printf("Book Not found in the Inventory!\n");
                break;
            }
            break;

        case 8:

            printf("Exiting Library Management System...\n");
            break;

        default:

            printf("Please select a valid option!\n");
            break;
        }

    } while (choice != 8);

    return 0;
}
