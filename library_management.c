#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
    int id;
    char name[50];
    int issued; // 0 = available, 1 = issued
};

// Function to add a book
void addBook() {
    FILE *fp = fopen("books.dat", "ab");
    struct Book b;

    printf("Enter Book ID: ");
    scanf("%d", &b.id);
    getchar(); // clear buffer

    printf("Enter Book Name: ");
    fgets(b.name, sizeof(b.name), stdin);
    b.name[strcspn(b.name, "\n")] = 0; // remove newline

    b.issued = 0; // default available

    fwrite(&b, sizeof(struct Book), 1, fp);
    fclose(fp);

    printf("Book added successfully!\n");
}

// Function to view all books
void viewBooks() {
    FILE *fp = fopen("books.dat", "rb");
    struct Book b;
    int found = 0;

    if (fp == NULL) {
        printf("No books found.\n");
        return;
    }

    printf("\n--- Book List ---\n");
    while(fread(&b, sizeof(struct Book), 1, fp)) {
        printf("ID: %d | Name: %s | Status: %s\n", b.id, b.name, b.issued ? "Issued" : "Available");
        found = 1;
    }

    if (!found)
        printf("No books available.\n");

    fclose(fp);
}

// Function to search a book by ID
void searchBook() {
    FILE *fp = fopen("books.dat", "rb");
    struct Book b;
    int id, found = 0;

    if (fp == NULL) {
        printf("No books found.\n");
        return;
    }

    printf("Enter Book ID to search: ");
    scanf("%d", &id);

    while(fread(&b, sizeof(struct Book), 1, fp)) {
        if (b.id == id) {
            printf("Book Found: ID: %d | Name: %s | Status: %s\n", b.id, b.name, b.issued ? "Issued" : "Available");
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Book not found.\n");

    fclose(fp);
}

// Function to delete a book by ID
void deleteBook() {
    FILE *fp = fopen("books.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");
    struct Book b;
    int id, found = 0;

    if (fp == NULL) {
        printf("No books found.\n");
        return;
    }

    printf("Enter Book ID to delete: ");
    scanf("%d", &id);

    while(fread(&b, sizeof(struct Book), 1, fp)) {
        if (b.id != id) {
            fwrite(&b, sizeof(struct Book), 1, temp);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    remove("books.dat");
    rename("temp.dat", "books.dat");

    if (found)
        printf("Book deleted successfully!\n");
    else
        printf("Book not found.\n");
}

// Function to issue a book
void issueBook() {
    FILE *fp = fopen("books.dat", "rb+");
    struct Book b;
    int id, found = 0;

    if (fp == NULL) {
        printf("No books found.\n");
        return;
    }

    printf("Enter Book ID to issue: ");
    scanf("%d", &id);

    while(fread(&b, sizeof(struct Book), 1, fp)) {
        if (b.id == id) {
            found = 1;
            if (b.issued) {
                printf("Book is already issued.\n");
            } else {
                b.issued = 1;
                fseek(fp, -sizeof(struct Book), SEEK_CUR);
                fwrite(&b, sizeof(struct Book), 1, fp);
                printf("Book issued successfully!\n");
            }
            break;
        }
    }

    if (!found)
        printf("Book not found.\n");

    fclose(fp);
}

// Function to return a book
void returnBook() {
    FILE *fp = fopen("books.dat", "rb+");
    struct Book b;
    int id, found = 0;

    if (fp == NULL) {
        printf("No books found.\n");
        return;
    }

    printf("Enter Book ID to return: ");
    scanf("%d", &id);

    while(fread(&b, sizeof(struct Book), 1, fp)) {
        if (b.id == id) {
            found = 1;
            if (!b.issued) {
                printf("Book was not issued.\n");
            } else {
                b.issued = 0;
                fseek(fp, -sizeof(struct Book), SEEK_CUR);
                fwrite(&b, sizeof(struct Book), 1, fp);
                printf("Book returned successfully!\n");
            }
            break;
        }
    }

    if (!found)
        printf("Book not found.\n");

    fclose(fp);
}

int main() {
    int choice;

    while (1) {
        printf("\n=== Library Management System ===\n");
        printf("1. Add Book\n");
        printf("2. View Books\n");
        printf("3. Search Book\n");
        printf("4. Delete Book\n");
        printf("5. Issue Book\n");
        printf("6. Return Book\n");
        printf("7. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addBook(); break;
            case 2: viewBooks(); break;
            case 3: searchBook(); break;
            case 4: deleteBook(); break;
            case 5: issueBook(); break;
            case 6: returnBook(); break;
            case 7: exit(0);
            default: printf("Invalid choice!\n");
        }
    }

    return 0;
}
