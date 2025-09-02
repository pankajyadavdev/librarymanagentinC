#include <stdio.h>
#include <stdlib.h>

struct Book {
    int id;
    char title[50];
    char author[30];
    char publisher[30];
    char category[20];
    int rackNo;
    int quantity;
};

int main() {
    FILE *fp;
    struct Book b;

    fp = fopen("library.dat", "rb");
    if (fp == NULL) {
        printf("No file found!\n");
        return 0;
    }

    printf("\n%-5s %-20s %-15s %-15s %-15s %-5s %-5s\n",
           "ID", "Title", "Author", "Publisher", "Category", "Rack", "Qty");

    while (fread(&b, sizeof(b), 1, fp)) {
        printf("%-5d %-20s %-15s %-15s %-15s %-5d %-5d\n",
               b.id, b.title, b.author, b.publisher, b.category, b.rackNo, b.quantity);
    }

    fclose(fp);
    return 0;
}
