#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STUDENTS 10

struct Student {
    int id;
    char name[50];
    int age;
    float gpa;
};

void inputStudents(struct Student students[MAX_STUDENTS]) {
    for (int i = 0; i < MAX_STUDENTS; i++) {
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

// Hàm lýu danh sách sinh viên vào file students.txt
void saveToFile(const struct Student students[MAX_STUDENTS], int n) {
    FILE *fp = fopen("students.txt", "w");
    if (fp == NULL) {
        printf("Khong the mo file de ghi.\n");
        return;
    }

    fprintf(fp, "%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    for (int i = 0; i < n; i++) {
        fprintf(fp, "%-5d %-20s %-5d %-5.2f\n", 
                students[i].id, students[i].name, students[i].age, students[i].gpa);
    }

    fclose(fp);
    printf("Da luu danh sach sinh vien vao file students.txt\n");
}

// Hàm ð?c danh sách sinh viên t? file students.txt
int readFromFile(struct Student students[MAX_STUDENTS]) {
    FILE *fp = fopen("students.txt", "r");
    if (fp == NULL) {
        printf("Khong the mo file de doc.\n");
        return 0;
    }

    char line[100];
    // Ð?c tiêu ð?
    fgets(line, sizeof(line), fp);

    int count = 0;
    while (fgets(line, sizeof(line), fp) && count < MAX_STUDENTS) {
        // Ð?c d? li?u vào t?ng trý?ng
        sscanf(line, "%d %49[^0-9] %d %f",
               &students[count].id,
               students[count].name,
               &students[count].age,
               &students[count].gpa);

        // C?t chu?i tên th?a kho?ng tr?ng n?u có
        char *end = students[count].name + strlen(students[count].name) - 1;
        while (end > students[count].name && (*end == ' ' || *end == '\t')) {
            *end = '\0';
            --end;
        }

        count++;
    }
    fclose(fp);
    return count;
}

// Hàm in danh sách sinh viên ra màn h?nh
void printStudents(const struct Student students[], int n) {
    printf("%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    for (int i = 0; i < n; i++) {
        printf("%-5d %-20s %-5d %-5.2f\n", 
               students[i].id, students[i].name, students[i].age, students[i].gpa);
    }
}

// Hàm tính GPA trung b?nh c?a l?p
float calcAverageGPA(const struct Student students[], int n) {
    if (n == 0) return 0.0f;
    float sum = 0.0f;
    for (int i = 0; i < n; i++) {
        sum += students[i].gpa;
    }
    return sum / n;
}

int findStudentByID(const struct Student students[], int n, int id) {
    for (int i = 0; i < n; i++) {
        if (students[i].id == id) {
            return i;
        }
    }
    return -1;
}

// Hàm nh?p ID c?n t?m t? ngý?i dùng
int inputSearchID() {
    int id;
    printf("Nhap ID can tim: ");
    scanf("%d", &id);
    getchar();
    return id;
}

void printStudent(const struct Student* s) {
    printf("%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    printf("%-5d %-20s %-5d %-5.2f\n", s->id, s->name, s->age, s->gpa);
}


void sortStudentsByGPADesc(struct Student students[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (students[j].gpa < students[j + 1].gpa) {
                // Hoán ð?i hai sinh viên
                struct Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
}


// Test Case 1: GPA b?ng nhau
void testSortGPA_Equal() {
    printf("\n===== Test Case: Tat ca GPA bang nhau =====\n");
    struct Student arr[] = {
        {1, "A", 18, 2.5f},
        {2, "B", 19, 2.5f},
        {3, "C", 17, 2.5f},
        {4, "D", 18, 2.5f},
    };
    int n = sizeof(arr) / sizeof(arr[0]);
    printf("Truoc khi sap xep:\n");
    printStudents(arr, n);
    sortStudentsByGPADesc(arr, n);
    printf("Sau khi sap xep (GPA giam dan):\n");
    printStudents(arr, n);
}

// Test Case 2: GPA ð? tãng d?n s?n
void testSortGPA_Increasing() {
    printf("\n===== Test Case: GPA tang dan san =====\n");
    struct Student arr[] = {
        {1, "A", 18, 2.0f},
        {2, "B", 19, 2.5f},
        {3, "C", 17, 3.0f},
        {4, "D", 18, 3.8f},
    };
    int n = sizeof(arr) / sizeof(arr[0]);
    printf("Truoc khi sap xep:\n");
    printStudents(arr, n);
    sortStudentsByGPADesc(arr, n);
    printf("Sau khi sap xep (GPA giam dan):\n");
    printStudents(arr, n);
}

// Test Case 3: GPA ng?u nhiên
void testSortGPA_Random() {
    printf("\n===== Test Case: GPA ngau nhien =====\n");
    struct Student arr[] = {
        {1, "A", 18, 3.2f},
        {2, "B", 19, 2.1f},
        {3, "C", 17, 3.7f},
        {4, "D", 18, 2.8f},
        {5, "E", 18, 3.2f}
    };
    int n = sizeof(arr) / sizeof(arr[0]);
    printf("Truoc khi sap xep:\n");
    printStudents(arr, n);
    sortStudentsByGPADesc(arr, n);
    printf("Sau khi sap xep (GPA giam dan):\n");
    printStudents(arr, n);
}

// Hàm test g?i 3 test trên cùng lúc
void testSortGPA_All() {
    testSortGPA_Equal();
    testSortGPA_Increasing();
    testSortGPA_Random();
}

// Hàm test tra c?u sinh viên (test case: ID exist, not exist, negative)
void testFindStudent() {
    struct Student testStudents[5] = {
        {1, "Nguyen Van A", 20, 3.5},
        {2, "Tran Thi B", 21, 3.8},
        {3, "Le Van C", 19, 3.2},
        {4, "Pham Van D", 22, 2.9},
        {5, "Do Thi E", 20, 3.6}
    };
    int n = 5;

    int ids_to_test[] = {3, 99, -5};
    char *descriptions[] = {
        "Test case: ID 3 (ton tai)",
        "Test case: ID 99 (khong ton tai)",
        "Test case: ID -5 (ID am)"
    };
    for (int i = 0; i < 3; i++) {
        printf("\n%s:\n", descriptions[i]);
        int idx = findStudentByID(testStudents, n, ids_to_test[i]);
        if (idx != -1) {
            printf("Tim thay:\n");
            printStudent(&testStudents[idx]);
        } else {
            printf("Khong tim thay.\n");
        }
    }
}

// Hàm t?o 10 sinh viên gi? l?p v?i GPA khác nhau và ki?m th? average GPA
void testAverageGPAWithSampleStudents() {
    struct Student testStudents[10] = {
        {1, "Nguyen Van A", 20, 3.2f},
        {2, "Tran Thi B", 21, 2.8f},
        {3, "Le Van C", 19, 3.7f},
        {4, "Pham Van D", 22, 2.4f},
        {5, "Do Thi E", 20, 3.9f},
        {6, "Ly Thi F", 21, 2.1f},
        {7, "Vu Van G", 20, 3.0f},
        {8, "Hoang Van H", 22, 2.5f},
        {9, "Pham Thi I", 21, 3.6f},
        {10, "Bui Van K", 20, 3.8f}
    };
    int n = 10;
    printStudents(testStudents, n);
    float avg = calcAverageGPA(testStudents, n);
    printf("GPA trung binh cua 10 sinh vien = %.2f\n", avg);
}

// Test case: danh sách r?ng
void testAverageGPAEmptyList() {
    struct Student none[1]; // Dummy, không dùng
    int n = 0;
    float avg = calcAverageGPA(none, n);
    printf("Test case: Danh sach rong, GPA trung binh = %.2f\n", avg);
}

int main() {
    struct Student students[MAX_STUDENTS];

    printf("1. Nhap du lieu va luu file\n");
    printf("2. Mo lai du lieu va in ra man hinh\n");
    printf("3. Tra cuu sinh vien theo ID\n");
    printf("4. Test tra cuu sinh vien\n");
    printf("5. Test tinh GPA trung binh voi 10 sinh vien mau\n");
    printf("6. Test tinh GPA trung binh voi danh sach rong\n");
    printf("7. Test sap xep giam dan theo GPA\n"); // Thêm tùy ch?n m?i
    printf("Chon chuc nang (1, 2, 3, 4, 5, 6 hoac 7): ");

    int choice;
    scanf("%d", &choice);
    getchar();

    if (choice == 1) {
        inputStudents(students);
        saveToFile(students, MAX_STUDENTS);
    } else if (choice == 2) {
        int n = readFromFile(students);
        if (n > 0) {
            printf("Danh sach sinh vien doc tu file:\n");
            printStudents(students, n);
            float avg = calcAverageGPA(students, n);
            printf("GPA trung binh cua lop la: %.2f\n", avg);
            // Có th? th? s?p x?p
            printf("-- Sap xep danh sach theo GPA giam dan (bubble sort):\n");
            sortStudentsByGPADesc(students, n);
            printStudents(students, n);
        }
    } else if (choice == 3) {
        int n = readFromFile(students);
        if (n > 0) {
            int searchID = inputSearchID();
            int idx = findStudentByID(students, n, searchID);
            if (idx != -1) {
                printf("Thong tin sinh vien tim thay:\n");
                printStudent(&students[idx]);
            } else {
                printf("Khong tim thay.\n");
            }
        } else {
            printf("Khong co du lieu sinh vien de tra cuu.\n");
        }
    } else if (choice == 4) {
        testFindStudent();
    } else if (choice == 5) {
        printf("\n===== Test GPA trung binh voi 10 sinh vien mau =====\n");
        testAverageGPAWithSampleStudents();
    } else if (choice == 6) {
        printf("\n===== Test GPA trung binh voi danh sach rong =====\n");
        testAverageGPAEmptyList();
    } else if (choice == 7) {
        printf("\n===== Test cac truong hop sap xep GPA (bubble sort) =====\n");
        testSortGPA_All();
    } else {
        printf("Lua chon khong hop le.\n");
    }

    return 0;
}
