#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
    int id;
    char title[50];
    char author[30];
    char publisher[30];
    char category[20];
    int rackNo;
    int quantity;
};

// Function Prototypes
void login();
void changePassword();
void addBook();
void viewBooks();
void searchBook();
void deleteBook();
void editBook();

FILE *fp;

int main() {
    int choice;
    login();

    while (1) {
        printf("\n===== Library Management System =====\n");
        printf("1. Add Book\n");
        printf("2. View All Books\n");
        printf("3. Search Book\n");
        printf("4. Delete Book\n");
        printf("5. Edit Book\n");
        printf("6. Change Password\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addBook(); break;
            case 2: viewBooks(); break;
            case 3: searchBook(); break;
            case 4: deleteBook(); break;
            case 5: editBook(); break;
            case 6: changePassword(); break;
            case 7: exit(0);
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}

// ===== LOGIN SYSTEM =====
void login() {
    char password[20], savedPass[20];
    FILE *pf = fopen("password.txt", "r");
    if (pf == NULL) {
        // default password
        pf = fopen("password.txt", "w");
        fprintf(pf, "admin");
        fclose(pf);
        pf = fopen("password.txt", "r");
    }
    fscanf(pf, "%s", savedPass);
    fclose(pf);

    while (1) {
        printf("\nEnter Password: ");
        scanf("%s", password);
        if (strcmp(password, savedPass) == 0) {
            printf("Login Successful!\n");
            break;
        } else {
            printf("Wrong Password! Try again.\n");
        }
    }
}

void changePassword() {
    char newPass[20];
    FILE *pf = fopen("password.txt", "w");
    if (pf == NULL) {
        printf("Error opening password file!\n");
        return;
    }
    printf("Enter New Password: ");
    scanf("%s", newPass);
    fprintf(pf, "%s", newPass);
    fclose(pf);
    printf("Password changed successfully!\n");
}

// ===== BOOK FUNCTIONS =====
void addBook() {
    struct Book b;
    fp = fopen("library.dat", "ab");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }
    printf("Enter Book ID: "); scanf("%d", &b.id);
    getchar();
    printf("Enter Title: "); gets(b.title);
    printf("Enter Author: "); gets(b.author);
    printf("Enter Publisher: "); gets(b.publisher);
    printf("Enter Category: "); gets(b.category);
    printf("Enter Rack No: "); scanf("%d", &b.rackNo);
    printf("Enter Quantity: "); scanf("%d", &b.quantity);

    fwrite(&b, sizeof(b), 1, fp);
    fclose(fp);
    printf("Book added successfully!\n");
}

void viewBooks() {
    struct Book b;
    fp = fopen("library.dat", "rb");
    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }
    printf("\n%-5s %-20s %-15s %-15s %-15s %-5s %-5s\n",
           "ID", "Title", "Author", "Publisher", "Category", "Rack", "Qty");
    while (fread(&b, sizeof(b), 1, fp)) {
        printf("%-5d %-20s %-15s %-15s %-15s %-5d %-5d\n",
               b.id, b.title, b.author, b.publisher, b.category, b.rackNo, b.quantity);
    }
    fclose(fp);
}

void searchBook() {
    struct Book b;
    char keyword[50];
    int found = 0;
    fp = fopen("library.dat", "rb");
    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }
    getchar();
    printf("Enter Title/Author/Category to search: ");
    gets(keyword);
    while (fread(&b, sizeof(b), 1, fp)) {
        if (strstr(b.title, keyword) || strstr(b.author, keyword) || strstr(b.category, keyword)) {
            printf("\nFound: %d | %s | %s | %s | %s | Rack:%d | Qty:%d\n",
                   b.id, b.title, b.author, b.publisher, b.category, b.rackNo, b.quantity);
            found = 1;
        }
    }
    if (!found) printf("No book found!\n");
    fclose(fp);
}

void deleteBook() {
    struct Book b;
    int id, found = 0;
    FILE *ft;
    fp = fopen("library.dat", "rb");
    ft = fopen("temp.dat", "wb");
    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }
    printf("Enter Book ID to delete: ");
    scanf("%d", &id);
    while (fread(&b, sizeof(b), 1, fp)) {
        if (b.id != id) {
            fwrite(&b, sizeof(b), 1, ft);
        } else {
            found = 1;
        }
    }
    fclose(fp);
    fclose(ft);
    remove("library.dat");
    rename("temp.dat", "library.dat");
    if (found) printf("Book deleted successfully!\n");
    else printf("Book not found!\n");
}

void editBook() {
    struct Book b;
    int id, found = 0;
    fp = fopen("library.dat", "rb+");
    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }
    printf("Enter Book ID to edit: ");
    scanf("%d", &id);
    while (fread(&b, sizeof(b), 1, fp)) {
        if (b.id == id) {
            found = 1;
            printf("Enter New Title: "); getchar(); gets(b.title);
            printf("Enter New Author: "); gets(b.author);
            printf("Enter New Publisher: "); gets(b.publisher);
            printf("Enter New Category: "); gets(b.category);
            printf("Enter New Rack No: "); scanf("%d", &b.rackNo);
            printf("Enter New Quantity: "); scanf("%d", &b.quantity);

            fseek(fp, -sizeof(b), SEEK_CUR);
            fwrite(&b, sizeof(b), 1, fp);
            printf("Book updated successfully!\n");
            break;
        }
    }
    if (!found) printf("Book not found!\n");
    fclose(fp);
}
