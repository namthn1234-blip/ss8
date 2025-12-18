#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Student {
    int id;
    char name[50];
    int age;
    float gpa;
};

void printStudents(const struct Student students[5]) {
    printf("%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    for (int i = 0; i < 5; i++) {
        printf("%-5d %-20s %-5d %-5.2f\n", 
               students[i].id, students[i].name, students[i].age, students[i].gpa);
    }
}

void inputStudents(struct Student students[5]) {
    for (int i = 0; i < 5; i++) {
        printf("Nhap thong tin sinh vien thu %d\n", i + 1);

        printf("Nhap ID: ");
        scanf("%d", &students[i].id);
        getchar();

        printf("Nhap ten sinh vien: ");
        fgets(students[i].name, sizeof(students[i].name), stdin);
        students[i].name[strcspn(students[i].name, "\n")] = '\0';

        printf("Nhap tuoi cua sinh vien: ");
        scanf("%d", &students[i].age);
        getchar();

        printf("Nhap GPA: ");
        scanf("%f", &students[i].gpa);
        getchar();
    }
}

int main() {
    struct Student students[5];
    
    inputStudents(students);
    printStudents(students);

    return 0;
}
