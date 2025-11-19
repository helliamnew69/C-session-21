#include <stdio.h>

struct Car {
    char model[50];
    int year;
    float price;
};

int main() {
    struct Car myCar;

    // Gán giá tr? cho các thu?c tính
    printf("Nhap ten mau xe: ");
    fgets(myCar.model, sizeof(myCar.model), stdin);

    printf("Nhap nam san xuat: ");
    scanf("%d", &myCar.year);

    printf("Nhap gia xe: ");
    scanf("%f", &myCar.price);

    // In thông tin xe
    printf("\n--- Thong tin xe ---\n");
    printf("Mau xe: %s", myCar.model);
    printf("Nam san xuat: %d\n", myCar.year);
    printf("Gia xe: %.2f\n", myCar.price);

    return 0;
}

