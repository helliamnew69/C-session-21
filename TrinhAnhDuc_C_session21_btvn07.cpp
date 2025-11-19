#include <stdio.h>
#include <string.h>

#define MAX 100

struct Book {
    int id;
    char title[100];
    char author[50];
    float price;
    char category[50];
};

// Ham nhap thong tin mot cuon sach
void inputBook(struct Book *b) {
    printf("Nhap ma sach: ");
    scanf("%d", &b->id);
    getchar();

    printf("Nhap ten sach: ");
    fgets(b->title, sizeof(b->title), stdin);

    printf("Nhap tac gia: ");
    fgets(b->author, sizeof(b->author), stdin);

    printf("Nhap gia tien: ");
    scanf("%f", &b->price);
    getchar();

    printf("Nhap the loai: ");
    fgets(b->category, sizeof(b->category), stdin);
}

// Ham in thong tin mot cuon sach
void printBook(struct Book b) {
    printf("Ma sach: %d\n", b.id);
    printf("Ten sach: %s", b.title);
    printf("Tac gia: %s", b.author);
    printf("Gia tien: %.2f\n", b.price);
    printf("The loai: %s\n", b.category);
}

// Nhap danh sach sach
void inputList(struct Book books[], int *n) {
    printf("Nhap so luong sach: ");
    scanf("%d", n);
    getchar();

    for (int i = 0; i < *n; i++) {
        printf("\nNhap thong tin sach thu %d:\n", i + 1);
        inputBook(&books[i]);
    }
}

// Hien thi danh sach sach
void printList(struct Book books[], int n) {
    if (n == 0) {
        printf("Danh sach rong\n");
        return;
    }
    for (int i = 0; i < n; i++) {
        printf("\nSach thu %d:\n", i + 1);
        printBook(books[i]);
    }
}

// Them sach vao vi tri
void addBook(struct Book books[], int *n) {
    int pos;
    printf("Nhap vi tri muon them (0 -> %d): ", *n);
    scanf("%d", &pos);
    getchar();

    if (pos < 0 || pos > *n) {
        printf("Vi tri khong hop le!\n");
        return;
    }

    for (int i = *n; i > pos; i--) {
        books[i] = books[i - 1];
    }

    printf("Nhap thong tin sach moi:\n");
    inputBook(&books[pos]);
    (*n)++;

    printf("Them thanh cong!\n");
}

// Xoa sach theo ma sach
void deleteBook(struct Book books[], int *n) {
    int id, found = -1;
    printf("Nhap ma sach can xoa: ");
    scanf("%d", &id);

    for (int i = 0; i < *n; i++) {
        if (books[i].id == id) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Khong tim thay sach!\n");
        return;
    }

    for (int i = found; i < *n - 1; i++) {
        books[i] = books[i + 1];
    }
    (*n)--;

    printf("Xoa thanh cong!\n");
}

// Cap nhat thong tin sach theo ma sach
void updateBook(struct Book books[], int n) {
    int id;
    printf("Nhap ma sach can cap nhat: ");
    scanf("%d", &id);
    getchar();

    for (int i = 0; i < n; i++) {
        if (books[i].id == id) {
            printf("Nhap thong tin moi cho sach:\n");
            inputBook(&books[i]);
            printf("Cap nhat thanh cong!\n");
            return;
        }
    }

    printf("Khong tim thay ma sach!\n");
}

// Sap xep sach theo gia
void sortBooks(struct Book books[], int n, int ascending) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if ((ascending && books[i].price > books[j].price) ||
                (!ascending && books[i].price < books[j].price)) {
                struct Book temp = books[i];
                books[i] = books[j];
                books[j] = temp;
            }
        }
    }
}

// Tim kiem sach theo ten
void searchBook(struct Book books[], int n) {
    char name[100];
    getchar();
    printf("Nhap ten sach can tim: ");
    fgets(name, sizeof(name), stdin);

    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strstr(books[i].title, name) != NULL) {
            printf("\nTim thay sach:\n");
            printBook(books[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("Khong tim thay sach!\n");
    }
}

// Main menu
int main() {
    struct Book books[MAX];
    int n = 0, choice;

    while (1) {
        printf("\n===== MENU =====\n");
        printf("1. Nhap so luong va thong tin sach\n");
        printf("2. Hien thi thong tin sach\n");
        printf("3. Them sach vao vi tri\n");
        printf("4. Xoa sach theo ma sach\n");
        printf("5. Cap nhat sach theo ma sach\n");
        printf("6. Sap xep sach theo gia\n");
        printf("7. Tim kiem sach theo ten\n");
        printf("8. Thoat\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: inputList(books, &n); break;
            case 2: printList(books, n); break;
            case 3: addBook(books, &n); break;
            case 4: deleteBook(books, &n); break;
            case 5: updateBook(books, n); break;
            case 6:
                printf("1. Tang dan\n2. Giam dan\nChon: ");
                int type;
                scanf("%d", &type);
                sortBooks(books, n, type == 1);
                printf("Sap xep xong!\n");
                break;
            case 7: searchBook(books, n); break;
            case 8: 
                printf("Thoat chuong trinh...\n");
                return 0;
            default:
                printf("Lua chon khong hop le!\n");
        }
    }

    return 0;
}

