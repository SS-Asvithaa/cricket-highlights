/* Simple Library Management System (Departments: CSE, ECE, MECH, CIVIL)
 * Admin login   : password is admin123 -> view, add, delete books (all departments)
 * Student login : choose department   -> view and take books of own department only
 *
 * Compile: gcc library.c -o library
 */
#include <stdio.h>
#include <string.h>

#define MAX 100

struct Book {
    int  id;
    char title[50];
    char dept[10];
    int  available;     /* 1 = available, 0 = taken */
};

struct Book books[MAX] = {
    {1, "Data Structures",     "CSE",   1},
    {2, "Operating Systems",   "CSE",   1},
    {3, "Digital Electronics", "ECE",   1},
    {4, "Signals and Systems", "ECE",   1},
    {5, "Thermodynamics",      "MECH",  1},
    {6, "Structural Analysis", "CIVIL", 1},
};
int count = 6;

int validDept(char *d) {
    return !strcmp(d, "CSE") || !strcmp(d, "ECE") ||
           !strcmp(d, "MECH") || !strcmp(d, "CIVIL");
}

/* show all books if dept is "ALL", otherwise only that department */
void viewBooks(char *dept) {
    printf("\nID  %-22s %-7s Status\n", "Title", "Dept");
    for (int i = 0; i < count; i++)
        if (!strcmp(dept, "ALL") || !strcmp(dept, books[i].dept))
            printf("%-3d %-22s %-7s %s\n", books[i].id, books[i].title,
                   books[i].dept, books[i].available ? "Available" : "Taken");
}

void addBook(void) {
    if (count >= MAX) { printf("Library is full.\n"); return; }
    struct Book b;
    printf("Book ID: ");           scanf("%d", &b.id);
    printf("Title (no spaces): "); scanf("%49s", b.title);
    printf("Department (CSE/ECE/MECH/CIVIL): "); scanf("%9s", b.dept);
    if (!validDept(b.dept)) { printf("Invalid department.\n"); return; }
    b.available = 1;
    books[count++] = b;
    printf("Book added.\n");
}

void deleteBook(void) {
    int id;
    printf("Book ID to delete: "); scanf("%d", &id);
    for (int i = 0; i < count; i++)
        if (books[i].id == id) {
            for (int j = i; j < count - 1; j++) books[j] = books[j + 1];
            count--;
            printf("Book deleted.\n");
            return;
        }
    printf("Book not found.\n");
}

void adminMenu(void) {
    int ch;
    do {
        printf("\n--- ADMIN ---\n1.View books  2.Add book  3.Delete book  0.Logout\nChoice: ");
        scanf("%d", &ch);
        if (ch == 1) viewBooks("ALL");
        else if (ch == 2) addBook();
        else if (ch == 3) deleteBook();
    } while (ch != 0);
}

void studentMenu(char *dept) {
    int ch, id;
    do {
        printf("\n--- STUDENT (%s) ---\n1.View my department books  2.Take book  0.Logout\nChoice: ", dept);
        scanf("%d", &ch);
        if (ch == 1) viewBooks(dept);
        else if (ch == 2) {
            printf("Book ID to take: "); scanf("%d", &id);
            int found = 0;
            for (int i = 0; i < count; i++)
                if (books[i].id == id) {
                    found = 1;
                    if (strcmp(books[i].dept, dept) != 0)
                        printf("NOT ALLOWED: this book belongs to %s department.\n", books[i].dept);
                    else if (!books[i].available)
                        printf("Book is already taken.\n");
                    else {
                        books[i].available = 0;
                        printf("You took '%s'.\n", books[i].title);
                    }
                }
            if (!found) printf("Book not found.\n");
        }
    } while (ch != 0);
}

int main(void) {
    int ch;
    char pass[30], dept[10];
    do {
        printf("\n=== LIBRARY ===\n1.Admin login  2.Student login  0.Exit\nChoice: ");
        scanf("%d", &ch);
        if (ch == 1) {
            printf("Admin password: "); scanf("%29s", pass);
            if (!strcmp(pass, "admin123")) adminMenu();
            else printf("Wrong password.\n");
        } else if (ch == 2) {
            printf("Your department (CSE/ECE/MECH/CIVIL): "); scanf("%9s", dept);
            if (validDept(dept)) studentMenu(dept);
            else printf("Invalid department.\n");
        }
    } while (ch != 0);
    return 0;
}
