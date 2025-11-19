#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Student {
	char name[50];
	int age;
	float grade;
};

int main (){
	Student student1;
	
	printf("Nhap ten hoc sinh:");
	fgets(student1.name,50,stdin);
	student1.name[strcspn(student1.name, "\n")] ='\0';
	
	printf("Nhap tuoi hoc sinh:");
	scanf("%d", &student1.age);
	getchar();
	
	printf("Nhap diem hoc sinh:");
	scanf("%f", &student1.grade);
	getchar();
	
	printf("Ten %s | Tuoi %d | Diem %.2f", student1.name, student1.age, student1.grade);
	
	return 0;
}
