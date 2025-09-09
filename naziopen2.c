#include <stdio.h>
#include <string.h>

#define MAX 100


int bookID[MAX];
char bookTitle[MAX][50];
char bookAuthor[MAX][50];
int count = 0;


void addBook();
void removeBook();
void searchBook();
void displayBooks();

int main() {
    int choice;

    while(1) {
        printf("\nLibrary Management System\n");
        printf("1. Add Book\n");
        printf("2. Remove Book by ID\n");
        printf("3. Search Book by Title\n");
        printf("4. Display All Books\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        switch(choice) {
            case 1: addBook(); break;
            case 2: removeBook(); break;
            case 3: searchBook(); break;
            case 4: displayBooks(); break;
            case 5: return 0;
            default: printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}


void addBook() {
    if(count >= MAX) {
        printf("Library is full!\n");
        return;
    }

    printf("Enter Book ID: ");
    scanf("%d", &bookID[count]);
    getchar(); // Consume newline

    printf("Enter Book Title: ");
    fgets(bookTitle[count], 50, stdin);
    bookTitle[count][strcspn(bookTitle[count], "\n")] = 0;

    printf("Enter Book Author: ");
    fgets(bookAuthor[count], 50, stdin);
    bookAuthor[count][strcspn(bookAuthor[count], "\n")] = 0;

    count++;
    printf("Book added successfully!\n");
}


void removeBook() {
    int id, i, found = 0;
    printf("Enter Book ID to remove: ");
    scanf("%d", &id);

    for(i = 0; i < count; i++) {
        if(bookID[i] == id) {
            found = 1;
            break;
        }
    }

    if(found) {
        for(int j = i; j < count - 1; j++) {
            bookID[j] = bookID[j+1];
            strcpy(bookTitle[j], bookTitle[j+1]);
            strcpy(bookAuthor[j], bookAuthor[j+1]);
        }
        count--;
        printf("Book removed successfully!\n");
    } else {
        printf("Book with ID %d not found.\n", id);
    }
}


void searchBook() {
    char title[50];
    int found = 0;

    printf("Enter Book Title to search: ");
    getchar(); // Consume leftover newline
    fgets(title, 50, stdin);
    title[strcspn(title, "\n")] = 0;

    for(int i = 0; i < count; i++) {
        if(strcmp(bookTitle[i], title) == 0) {
            printf("Book Found!\nID: %d, Title: %s, Author: %s\n", bookID[i], bookTitle[i], bookAuthor[i]);
            found = 1;
            break;
        }
    }

    if(!found) {
        printf("Book not found.\n");
    }
}


void displayBooks() {
    if(count == 0) {
        printf("No books in library.\n");
        return;
    }

    printf("All Books in Library:\n");
    for(int i = 0; i < count; i++) {
        printf("ID: %d, Title: %s, Author: %s\n", bookID[i], bookTitle[i], bookAuthor[i]);
    }
}

