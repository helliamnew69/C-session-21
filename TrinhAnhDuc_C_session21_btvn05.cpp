#include <stdio.h>

struct Product {
    char name[50];
    float price;
    int quantity;
};

int main() {
    struct Product products[5];
    float totalValue = 0;

    // Nh?p thông tin 5 s?n ph?m
    for (int i = 0; i < 5; i++) {
        printf("Nhap thong tin san pham thu %d:\n", i + 1);

        printf("Nhap ten san pham: ");
        fflush(stdin);
        fgets(products[i].name, sizeof(products[i].name), stdin);

        printf("Nhap gia san pham: ");
        scanf("%f", &products[i].price);

        printf("Nhap so luong san pham: ");
        scanf("%d", &products[i].quantity);
        getchar(); // clear buffer

        printf("\n");
    }

    // Tính t?ng giá tr? s?n ph?m
    for (int i = 0; i < 5; i++) {
        totalValue += products[i].price * products[i].quantity;
    }

    // In ra t?ng giá tr?
    printf("Tong gia tri tat ca san pham: %.2f\n", totalValue);

    return 0;
}

