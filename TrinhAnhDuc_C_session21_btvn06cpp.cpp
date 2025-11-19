#include <stdio.h>
#include <string.h>

// Khai bao cau truc Student
struct Student {
    char name[50];
    int age;
    float grade;
};

// Ham tim kiem hoc sinh theo ten
void findStudent(struct Student students[], int n, char searchName[]) {
    for (int i = 0; i < n; i++) {
        // So sanh ten (khong phan biet chu hoa, chu thuong)
        if (strcasecmp(students[i].name, searchName) == 0) {
            printf("\nTim thay hoc sinh:\n");
            printf("Name: %s", students[i].name);
            printf("Age: %d\n", students[i].age);
            printf("Grade: %.2f\n", students[i].grade);
            return;
        }
    }

    printf("\nKhong tim thay hoc sinh ten '%s'\n", searchName);
}

int main() {
    struct Student students[5];
    char searchName[50];

    // Nhap thong tin 5 hoc sinh
    for (int i = 0; i < 5; i++) {
        printf("Nhap thong tin hoc sinh thu %d:\n", i + 1);

        printf("Nhap ten: ");
        fflush(stdin);
        fgets(students[i].name, sizeof(students[i].name), stdin);

        printf("Nhap tuoi: ");
        scanf("%d", &students[i].age);

        printf("Nhap diem trung binh: ");
        scanf("%f", &students[i].grade);

        getchar(); // clear buffer
        printf("\n");
    }

    // Nhap ten can tim kiem
    printf("Nhap ten hoc sinh can tim: ");
    fgets(searchName, sizeof(searchName), stdin);

    // Go bo ky tu xuong dong '\n'
    searchName[strcspn(searchName, "\n")] = '\0';

    // Tim kiem
    findStudent(students, 5, searchName);

    return 0;
}

