#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Student {
    int id;
    char name[50];
    int age;
    float gpa;
};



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

// Hàm lıu danh sách sinh viên vào file students.txt
void saveToFile(const struct Student students[5]) {
    FILE *fp = fopen("students.txt", "w");
    if (fp == NULL) {
        printf("Khong the mo file de ghi.\n");
        return;
    }

    // Ghi tiêu ğ?
    fprintf(fp, "%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");

    // Ghi t?ng sinh viên
    for (int i = 0; i < 5; i++) {
        fprintf(fp, "%-5d %-20s %-5d %-5.2f\n", 
                students[i].id, students[i].name, students[i].age, students[i].gpa);
    }

    fclose(fp);
    printf("Da luu danh sach sinh vien vao file students.txt\n");
}

int main() {
    struct Student students[5];

    inputStudents(students);
    saveToFile(students);

    return 0;
}
