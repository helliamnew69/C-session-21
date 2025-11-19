#include <stdio.h>
#include <string.h>

#define MAX 100

struct Product {
    int id;
    char name[100];
    float importPrice;  // gia nhap
    float sellPrice;    // gia ban
    int quantity;
};

// ham tim san pham theo id
int findById(struct Product arr[], int n, int id) {
    for (int i = 0; i < n; i++) {
        if (arr[i].id == id)
            return i;
    }
    return -1;
}

// ham nhap thong tin 1 san pham
void inputProduct(struct Product *p) {
    printf("Nhap ma san pham: ");
    scanf("%d", &p->id);
    getchar();

    printf("Nhap ten san pham: ");
    fgets(p->name, sizeof(p->name), stdin);

    printf("Nhap gia nhap: ");
    scanf("%f", &p->importPrice);

    printf("Nhap gia ban: ");
    scanf("%f", &p->sellPrice);

    printf("Nhap so luong: ");
    scanf("%d", &p->quantity);
}

// ham in thong tin 1 san pham
void printProduct(struct Product p) {
    printf("Ma SP: %d\n", p.id);
    printf("Ten SP: %s", p.name);
    printf("Gia nhap: %.2f\n", p.importPrice);
    printf("Gia ban: %.2f\n", p.sellPrice);
    printf("So luong: %d\n\n", p.quantity);
}

// nhap danh sach san pham ban dau
void inputList(struct Product arr[], int *n, float *revenue) {
    printf("Nhap so luong san pham ban dau: ");
    scanf("%d", n);
    getchar();
    for (int i = 0; i < *n; i++) {
        printf("\nNhap thong tin san pham thu %d:\n", i + 1);
        inputProduct(&arr[i]);
        *revenue -= arr[i].quantity * arr[i].importPrice;
    }
}

// hien thi danh sach san pham
void printList(struct Product arr[], int n) {
    if (n == 0) {
        printf("Danh sach san pham rong\n");
        return;
    }
    for (int i = 0; i < n; i++) {
        printProduct(arr[i]);
    }
}

// them san pham vao (neu co roi thi tang so luong)
void addProduct(struct Product arr[], int *n, float *revenue) {
    struct Product newP;
    printf("Nhap thong tin san pham can nhap:\n");
    inputProduct(&newP);

    int index = findById(arr, *n, newP.id);

    if (index == -1) {
        arr[*n] = newP;
        (*n)++;
        printf("Them san pham moi thanh cong!\n");
    } else {
        arr[index].quantity += newP.quantity;
        printf("San pham da ton tai -> tang so luong!\n");
    }

    *revenue -= newP.quantity * newP.importPrice;
}

// cap nhat san pham theo id
void updateProduct(struct Product arr[], int n) {
    int id;
    printf("Nhap ma san pham can cap nhat: ");
    scanf("%d", &id);

    int index = findById(arr, n, id);
    if (index == -1) {
        printf("Khong tim thay san pham!\n");
        return;
    }

    printf("Nhap thong tin moi:\n");
    inputProduct(&arr[index]);
    printf("Cap nhat thanh cong!\n");
}

// sap xep san pham theo gia ban (tang/giam)
void sortProducts(struct Product arr[], int n, int ascending) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if ((ascending && arr[i].sellPrice > arr[j].sellPrice) ||
                (!ascending && arr[i].sellPrice < arr[j].sellPrice)) {
                struct Product temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
    printf("Sap xep xong!\n");
}

// tim kiem san pham theo ten
void searchProduct(struct Product arr[], int n) {
    char name[100];
    getchar();
    printf("Nhap ten san pham can tim: ");
    fgets(name, sizeof(name), stdin);

    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strstr(arr[i].name, name)) {
            printProduct(arr[i]);
            found = 1;
        }
    }

    if (!found)
        printf("Khong tim thay san pham!\n");
}

// ban san pham
void sellProduct(struct Product arr[], int n, float *revenue) {
    int id, qty;
    printf("Nhap ma san pham can ban: ");
    scanf("%d", &id);

    int index = findById(arr, n, id);
    if (index == -1) {
        printf("Khong co san pham nay!\n");
        return;
    }

    if (arr[index].quantity == 0) {
        printf("San pham da het hang!\n");
        return;
    }

    printf("Nhap so luong can ban: ");
    scanf("%d", &qty);

    if (qty > arr[index].quantity) {
        printf("Khong con du hang!\n");
        return;
    }

    arr[index].quantity -= qty;
    *revenue += qty * arr[index].sellPrice;

    printf("Ban thanh cong!\n");
}

int main() {
    struct Product products[MAX];
    int n = 0, choice;
    float revenue = 0; // doanh thu

    while (1) {
        printf("\n===== MENU =====\n");
        printf("1. Nhap so luong va thong tin san pham\n");
        printf("2. Hien thi danh sach san pham\n");
        printf("3. Nhap san pham (them hoac tang so luong)\n");
        printf("4. Cap nhat san pham\n");
        printf("5. Sap xep san pham theo gia ban\n");
        printf("6. Tim kiem san pham\n");
        printf("7. Ban san pham\n");
        printf("8. Xem doanh thu hien tai\n");
        printf("9. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: inputList(products, &n, &revenue); break;
            case 2: printList(products, n); break;
            case 3: addProduct(products, &n, &revenue); break;
            case 4: updateProduct(products, n); break;
            case 5:
                printf("1. Tang dan\n2. Giam dan\nChon: ");
                int type;
                scanf("%d", &type);
                sortProducts(products, n, type == 1);
                break;
            case 6: searchProduct(products, n); break;
            case 7: sellProduct(products, n, &revenue); break;
            case 8:
                printf("Doanh thu hien tai: %.2f\n", revenue);
                break;
            case 9:
                printf("Thoat chuong trinh...\n");
                return 0;
            default:
                printf("Lua chon khong hop le!\n");
        }
    }
}

