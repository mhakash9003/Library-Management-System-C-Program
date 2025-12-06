#include <stdio.h>
#include <string.h>

struct Book
{
    int id;
    char title[50];
    char author[50];
    int available;
};

void addBook()
{
    struct Book b;
    FILE *fp = fopen("books.txt", "a");

    printf("Enter Book ID: ");
    scanf("%d", &b.id);
    getchar();

    printf("Enter Title: ");
    fgets(b.title, 50, stdin);
    b.title[strcspn(b.title, "\n")] = 0;

    printf("Enter Author: ");
    fgets(b.author, 50, stdin);
    b.author[strcspn(b.author, "\n")] = 0;

    b.available = 1;

    fprintf(fp, "%d|%s|%s|%d\n", b.id, b.title, b.author, b.available);
    fclose(fp);

    printf("Book Added!\n");
}

void displayBooks()
{
    struct Book b;
    FILE *fp = fopen("books.txt", "r");

    if (!fp)
    {
        printf("No books found!\n");
        return;
    }

    printf("\n--- BOOK LIST ---\n");

    while (fscanf(fp, "%d|%[^|]|%[^|]|%d\n",
                  &b.id, b.title, b.author, &b.available) != EOF)
    {

        printf("ID: %d\nTitle: %s\nAuthor: %s\nAvailable: %s\n\n",
               b.id, b.title, b.author, b.available ? "Yes" : "No");
    }

    fclose(fp);
}

void updateFile(struct Book b, int id, int mode)
{
    FILE *fp = fopen("books.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    struct Book x;

    while (fscanf(fp, "%d|%[^|]|%[^|]|%d\n",
                  &x.id, x.title, x.author, &x.available) != EOF)
    {

        if (x.id == id)
        {
            x.available = mode; 
        }

        fprintf(temp, "%d|%s|%s|%d\n",
                x.id, x.title, x.author, x.available);
    }

    fclose(fp);
    fclose(temp);

    remove("books.txt");
    rename("temp.txt", "books.txt");
}

void borrowBook()
{
    struct Book b;
    int id, found = 0;

    printf("Enter Book ID to Borrow: ");
    scanf("%d", &id);

    FILE *fp = fopen("books.txt", "r");
    while (fscanf(fp, "%d|%[^|]|%[^|]|%d\n",
                  &b.id, b.title, b.author, &b.available) != EOF)
    {

        if (b.id == id)
        {
            found = 1;

            if (b.available == 0)
            {
                printf("Book already borrowed!\n");
                fclose(fp);
                return;
            }

            fclose(fp);
            updateFile(b, id, 0);
            printf("Book Borrowed Successfully!\n");
            return;
        }
    }

    if (!found)
        printf("Book Not Found!\n");
    fclose(fp);
}

void returnBook()
{
    struct Book b;
    int id, found = 0;

    printf("Enter Book ID to Return: ");
    scanf("%d", &id);

    FILE *fp = fopen("books.txt", "r");
    while (fscanf(fp, "%d|%[^|]|%[^|]|%d\n",
                  &b.id, b.title, b.author, &b.available) != EOF)
    {

        if (b.id == id)
        {
            found = 1;

            if (b.available == 1)
            {
                printf("Book was not borrowed!\n");
                fclose(fp);
                return;
            }

            fclose(fp);
            updateFile(b, id, 1);
            printf("Book Returned Successfully!\n");
            return;
        }
    }

    if (!found)
        printf("Book Not Found!\n");
    fclose(fp);
}

int main()
{
    int choice;

    while (1)
    {
        printf("\n1. Add Book\n2. Display Books\n3. Borrow Book\n4. Return Book\n5. Exit\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            addBook();
            break;
        case 2:
            displayBooks();
            break;
        case 3:
            borrowBook();
            break;
        case 4:
            returnBook();
            break;
        case 5:
            return 0;
        default:
            printf("Invalid choice!\n");
        }
    }
}
