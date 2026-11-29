#include <stdio.h>
#include <string.h>

struct book
{
    int id;
    char name[50];
    char author[50];
    int quantity;
    int issued;
};

struct book books[100];

int count = 0;

// VALIDATE INTEGER INPUT
int readInteger(char message[], int *value)
{
    char input[100];
    char extra;

    while (1)
    {
        printf("%s", message);

        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            return 0;
        }

        if (sscanf(input, "%d %c", value, &extra) == 1)
        {
            return 1;
        }

        printf("Invalid input! Please enter a valid number.\n");
    }
}

// RECORDS SAVED IN THE FILE
void saveBooks()
{
    FILE *fp;
    fp = fopen("library.txt", "w");

    if (fp == NULL)
    {
        printf("Error opening file!\n");
        return;
    }

    for (int i = 0; i < count; i++)
    {
        fprintf(fp, "%d\n%s\n%s\n%d\n%d\n",
                books[i].id,
                books[i].name,
                books[i].author,
                books[i].quantity,
                books[i].issued);
    }

    fclose(fp);
}

// LOAD RECORDS FROM FILE
void loadBooks()
{
    FILE *fp;

    fp = fopen("library.txt", "r");

    if (fp == NULL)
    {
        return;
    }

    count = 0;

    while (count < 100 &&
           fscanf(fp, "%d\n", &books[count].id) == 1 &&
           fgets(books[count].name, 50, fp) != NULL &&
           fgets(books[count].author, 50, fp) != NULL &&
           fscanf(fp, "%d", &books[count].quantity) == 1 &&
           fscanf(fp, "%d", &books[count].issued) == 1)
    {
        books[count].name[strcspn(books[count].name, "\n")] = '\0';
        books[count].author[strcspn(books[count].author, "\n")] = '\0';

        count++;
    }

    fclose(fp);
}

// ADD BOOK
void addBook()
{
    int duplicate = 0;

    if (count >= 100)
    {
        printf("Library is full!\n");
        return;
    }

    // CHECK FOR POSITIVE BOOK ID
    while (1)
    {
        if (readInteger("\nEnter Book ID: ", &books[count].id) == 0)
        {
            return;
        }

        if (books[count].id > 0)
        {
            break;
        }

        printf("Book ID must be positive! Please enter again.\n");
    }

    // CHECK FOR DUPLICATE ID
    for (int i = 0; i < count; i++)
    {
        if (books[i].id == books[count].id)
        {
            duplicate = 1;
            break;
        }
    }

    if (duplicate == 1)
    {
        printf("Book ID already exists! Please use a different ID.\n");
        return;
    }

    printf("\nEnter Book Name: ");
    fgets(books[count].name, 50, stdin);
    books[count].name[strcspn(books[count].name, "\n")] = '\0';

    printf("\nEnter Author Name: ");
    fgets(books[count].author, 50, stdin);
    books[count].author[strcspn(books[count].author, "\n")] = '\0';

    // CHECK FOR NEGATIVE QUANTITY
    while (1)
    {
        if (readInteger("\nEnter Quantity: ", &books[count].quantity) == 0)
        {
            return;
        }

        if (books[count].quantity >= 0)
        {
            break;
        }

        printf("Quantity cannot be negative! Please enter again.\n");
    }

    // INITIALISE ISSUED COUNT
    books[count].issued = 0;

    count++;

    saveBooks();

    printf("\nBook added successfully!\n");
}

// DISPLAY BOOKS
void displayBooks()
{
    if (count == 0)
    {
        printf("No books available!\n");
        return;
    }

    for (int i = 0; i < count; i++)
    {
        printf("\nBook ID: %d", books[i].id);
        printf("\nBook Name: %s", books[i].name);
        printf("\nAuthor: %s", books[i].author);
        printf("\nQuantity: %d", books[i].quantity);
        printf("\nIssued Copies: %d\n", books[i].issued);
    }
}

// SEARCH BOOK
void searchBook()
{
    int id, found = 0;

    if (readInteger("\nEnter Book ID to search: ", &id) == 0)
    {
        return;
    }

    for (int i = 0; i < count; i++)
    {
        if (books[i].id == id)
        {
            printf("Book Found!\n");
            printf("Name: %s\n", books[i].name);
            printf("Author: %s\n", books[i].author);
            printf("Quantity: %d\n", books[i].quantity);
            printf("Issued Copies: %d\n", books[i].issued);

            found = 1;
            break;
        }
    }

    if (found == 0)
    {
        printf("Book not found!\n");
    }
}

// ISSUE BOOK
void issueBook()
{
    int id, found = 0;

    if (readInteger("\nEnter Book ID to issue: ", &id) == 0)
    {
        return;
    }

    for (int i = 0; i < count; i++)
    {
        if (books[i].id == id)
        {
            found = 1;

            if (books[i].quantity > 0)
            {
                books[i].quantity--;
                books[i].issued++;

                saveBooks();

                printf("Book issued successfully!\n");
            }
            else
            {
                printf("Book is out of stock!\n");
            }

            break;
        }
    }

    if (found == 0)
    {
        printf("Book not found!\n");
    }
}

// RETURN BOOK
void returnBook()
{
    int id, found = 0;

    if (readInteger("\nEnter Book ID to return: ", &id) == 0)
    {
        return;
    }

    for (int i = 0; i < count; i++)
    {
        if (books[i].id == id)
        {
            found = 1;

            if (books[i].issued > 0)
            {
                books[i].quantity++;
                books[i].issued--;

                saveBooks();

                printf("Book returned successfully!\n");
            }
            else
            {
                printf("No copies of this book have been issued!\n");
            }

            break;
        }
    }

    if (found == 0)
    {
        printf("Book not found!\n");
    }
}

// DELETE BOOK
void deleteBook()
{
    int id, found = 0;

    if (readInteger("\nEnter Book ID to delete: ", &id) == 0)
    {
        return;
    }

    for (int i = 0; i < count; i++)
    {
        if (books[i].id == id)
        {
            found = 1;

            // CHECK IF BOOK HAS ISSUED COPIES
            if (books[i].issued > 0)
            {
                printf("Cannot delete book! Some copies are still issued.\n");
            }
            else
            {
                for (int j = i; j < count - 1; j++)
                {
                    books[j] = books[j + 1];
                }

                count--;
                saveBooks();

                printf("Book deleted successfully!\n");
            }

            break;
        }
    }

    if (found == 0)
    {
        printf("Book not found!\n");
    }
}

// MAIN FUNCTION
int main()
{
    int choice;

    loadBooks();

    do
    {
        printf("\n===== LIBRARY MANAGEMENT SYSTEM =====\n");
        printf("1. Add Book\n");
        printf("2. Display Books\n");
        printf("3. Search Book\n");
        printf("4. Issue Book\n");
        printf("5. Return Book\n");
        printf("6. Delete Book\n");
        printf("7. Exit\n");

        // VALIDATE MENU INPUT
        if (readInteger("\nEnter your choice: ", &choice) == 0)
        {
            return 0;
        }

        switch (choice)
        {
            case 1:
                addBook();
                break;

            case 2:
                displayBooks();
                break;

            case 3:
                searchBook();
                break;

            case 4:
                issueBook();
                break;

            case 5:
                returnBook();
                break;

            case 6:
                deleteBook();
                break;

            case 7:
                printf("Exiting Library System...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 7);

    return 0;
}
