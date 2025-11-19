#include <stdio.h>

struct Book {
    char title[100];
    char author[50];
    float price;
};

int main() {
    struct Book books[3];

    // Nh?p thông tin 3 cu?n sách
    for (int i = 0; i < 3; i++) {
        printf("Nhap thong tin sach thu %d:\n", i + 1);

        printf("Nhap ten sach: ");
        fflush(stdin);
        fgets(books[i].title, sizeof(books[i].title), stdin);

        printf("Nhap ten tac gia: ");
        fgets(books[i].author, sizeof(books[i].author), stdin);

        printf("Nhap gia sach: ");
        scanf("%f", &books[i].price);
        getchar(); // clear buffer

        printf("\n");
    }

    // In thông tin sách
    printf("=== DANH SACH SACH ===\n");
    for (int i = 0; i < 3; i++) {
        printf("Sach %d:\n", i + 1);
        printf("  Ten sach: %s", books[i].title);
        printf("  Tac gia: %s", books[i].author);
        printf("  Gia: %.2f\n", books[i].price);
        printf("---------------------\n");
    }

    return 0;
}

