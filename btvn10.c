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

// Hàm nh?p toàn b? danh sách sinh viên t? bàn phím
void inputStudents(struct Student students[MAX_STUDENTS], int *count) {
    printf("Nhap so luong sinh vien (toi da %d): ", MAX_STUDENTS);
    scanf("%d", count);
    getchar();
    for (int i = 0; i < *count; i++) {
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

// T?o d? li?u 10 sinh viên gi? l?p ð? test (ghi ðè danh sách và count)
void generate10DemoStudents(struct Student students[MAX_STUDENTS], int* count) {
    struct Student demo[10] = {
        {1, "Nguyen Van A", 20, 3.6},
        {2, "Tran Thi B", 21, 3.8},
        {3, "Le Van C", 22, 2.9},
        {4, "Pham Thi D", 19, 3.3},
        {5, "Do Van E", 20, 3.2},
        {6, "Ly Thi F", 22, 2.5},
        {7, "Ngo Van G", 20, 3.7},
        {8, "Phan Thi H", 21, 3.1},
        {9, "Bui Van I", 23, 2.8},
        {10, "Vo Thi K", 19, 3.9}
    };
    memcpy(students, demo, sizeof(demo));
    *count = 10;
    printf("Da sinh 10 sinh vien mau de test.\n");
}

/**
 * @brief Thêm m?t sinh viên m?i vào danh sách. Không cho phép thêm trùng ID.
 */
int addStudent(struct Student students[MAX_STUDENTS], int *count, struct Student newStudent) {
    if (*count >= MAX_STUDENTS) {
        printf("Khong the them sinh vien. Danh sach da day.\n");
        return 0;
    }
    // Ki?m tra trùng ID
    for (int i = 0; i < *count; i++) {
        if (students[i].id == newStudent.id) {
            printf("Khong the them. Sinh vien voi ID %d da ton tai.\n", newStudent.id);
            return 0;
        }
    }
    students[*count] = newStudent;
    (*count)++;
    printf("Them sinh vien thanh cong!\n");
    return 1;
}

/**
 * @brief Xóa sinh viên kh?i danh sách d?a trên ID. N?u không t?m th?y th? thông báo.
 */
int deleteStudentByID(struct Student students[MAX_STUDENTS], int *count, int id) {
    for (int i = 0; i < *count; i++) {
        if (students[i].id == id) {
            // D?i các ph?n t? phía sau lên
            for (int j = i; j < (*count) - 1; j++) {
                students[j] = students[j+1];
            }
            (*count)--;
            printf("Da xoa sinh vien co ID %d\n", id);
            return 1;
        }
    }
    printf("Khong tim thay sinh vien co ID %d de xoa.\n", id);
    return 0;
}

// Hàm lýu danh sách sinh viên vào file tên b?t k?
void saveToFile(const char *filename, const struct Student students[], int n) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Khong the mo file %s de ghi.\n", filename);
        return;
    }

    fprintf(fp, "%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    for (int i = 0; i < n; i++) {
        fprintf(fp, "%-5d %-20s %-5d %-5.2f\n",
            students[i].id, students[i].name, students[i].age, students[i].gpa);
    }
    fclose(fp);
    printf("Da luu danh sach sinh vien vao file %s\n", filename);
}

// Hàm ð?c danh sách sinh viên t? file tên b?t k?
int readFromFile(const char *filename, struct Student students[MAX_STUDENTS]) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Khong the mo file %s de doc.\n", filename);
        return 0;
    }

    char line[100];
    fgets(line, sizeof(line), fp); // Ð?c tiêu ð? d?ng ð?u

    int count = 0;
    while (fgets(line, sizeof(line), fp) && count < MAX_STUDENTS) {
        sscanf(line, "%d %49[^0-9] %d %f",
            &students[count].id,
            students[count].name,
            &students[count].age,
            &students[count].gpa);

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

// In danh sách ra màn h?nh
void printStudents(const struct Student students[], int n) {
    printf("%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    for (int i = 0; i < n; i++) {
        printf("%-5d %-20s %-5d %-5.2f\n",
            students[i].id, students[i].name, students[i].age, students[i].gpa);
    }
}

// Tính ði?m GPA trung b?nh c?a l?p
float calcAverageGPA(const struct Student students[], int n) {
    if (n == 0) return 0.0f;
    float sum = 0.0f;
    for (int i = 0; i < n; i++) {
        sum += students[i].gpa;
    }
    return sum / n;
}

// T?m v? trí sinh viên theo ID
int findStudentByID(const struct Student students[], int n, int id) {
    for (int i = 0; i < n; i++) {
        if (students[i].id == id) {
            return i;
        }
    }
    return -1;
}

void printStudent(const struct Student* s) {
    printf("%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    printf("%-5d %-20s %-5d %-5.2f\n", s->id, s->name, s->age, s->gpa);
}

// Bubble Sort gi?m d?n theo GPA
void sortStudentsByGPADesc(struct Student students[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (students[j].gpa < students[j + 1].gpa) {
                struct Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
}

/**
 * === GI?I THÍCH LU?NG CH?Y CHÝÕNG TR?NH ===
 *
 * 1. Khi ch?y chýõng tr?nh, menu chính s? hi?n th? các ch?c nãng qu?n l? sinh viên.
 * 2. Ngý?i dùng ch?n ch?c nãng c?n, nh?p d? li?u n?u ðý?c yêu c?u.
 * 3. Sau khi th?c hi?n xong m?t ch?c nãng, menu s? hi?n th? l?i cho t?i khi b?n ch?n "0. Thoát" ð? k?t thúc.
 * 4. Các thao tác g?m: nh?p danh sách, in, ghi/ð?c file, t?m ki?m, s?p x?p, thêm m?i/xóa sinh viên, sinh d? li?u m?u.
 * 5. Danh sách sinh viên lýu trên RAM, ch? khi ghi file m?i ghi xu?ng ? ð?a.
 */

// ======================== MAIN =============================
int main() {
    struct Student students[MAX_STUDENTS];
    int count = 0;
    char filename[100];

    int running = 1;
    while (running) {
        printf("\n===== Student Manager =====\n");
        printf("1. Nhap sinh vien\n");
        printf("2. In danh sach\n");
        printf("3. Ghi file\n");
        printf("4. Doc file\n");
        printf("5. Tim kiem\n");
        printf("6. Sap xep\n");
        printf("7. Them sinh vien\n");
        printf("8. Xoa sinh vien\n");
        printf("9. Sinh 10 sinh vien mau\n");
        printf("0. Thoat\n");
        printf("===========================\n");
        printf("Chon chuc nang: ");

        int choice;
        scanf("%d", &choice);
        getchar(); // clear \n

        switch (choice) {
            case 1:
                // Ch?c nãng 1: Nh?p danh sách sinh viên m?i t? bàn phím
                inputStudents(students, &count);
                break;
            case 2:
                // Ch?c nãng 2: In ra danh sách sinh viên
                if (count > 0) {
                    printf("\nDanh sach sinh vien hien tai:\n");
                    printStudents(students, count);
                    printf("GPA trung binh: %.2f\n", calcAverageGPA(students, count));
                } else {
                    printf("Chua co du lieu sinh vien.\n");
                }
                break;
            case 3:
                // Ch?c nãng 3: Ghi danh sách sinh viên ra file
                if (count == 0) {
                    printf("Khong co du lieu de luu file.\n");
                } else {
                    printf("Nhap ten file de luu (vi du: students.txt): ");
                    fgets(filename, sizeof(filename), stdin);
                    filename[strcspn(filename, "\n")] = '\0';
                    saveToFile(filename, students, count);
                }
                break;
            case 4:
                // Ch?c nãng 4: Ð?c danh sách sinh viên t? file
                printf("Nhap ten file de doc (vi du: students.txt): ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = '\0';
                count = readFromFile(filename, students);
                if (count > 0) {
                    printf("Doc danh sach sinh vien tu file thanh cong!\n");
                } else {
                    printf("Khong doc duoc du lieu tu file.\n");
                }
                break;
            case 5: {
                // Ch?c nãng 5: T?m ki?m sinh viên theo ID
                if (count == 0) {
                    printf("Chua co danh sach sinh vien.\n");
                } else {
                    int id;
                    printf("Nhap ID can tim: ");
                    scanf("%d", &id);
                    getchar();
                    int idx = findStudentByID(students, count, id);
                    if (idx != -1) {
                        printf("Sinh vien can tim:\n");
                        printStudent(&students[idx]);
                    } else {
                        printf("Khong tim thay sinh vien voi ID %d\n", id);
                    }
                }
                break;
            }
            case 6: {
                // Ch?c nãng 6: S?p x?p sinh viên theo GPA gi?m d?n
                if (count < 2) {
                    printf("Khong du sinh vien de sap xep.\n");
                } else {
                    sortStudentsByGPADesc(students, count);
                    printf("Da sap xep sinh vien giam dan theo GPA.\n");
                    printStudents(students, count);
                }
                break;
            }
            case 7: {
                // Ch?c nãng 7: Thêm sinh viên m?i
                if (count >= MAX_STUDENTS) {
                    printf("Danh sach da day, khong the them!\n");
                    break;
                }
                struct Student s;
                printf("Nhap ID: ");
                scanf("%d", &s.id); getchar();
                printf("Nhap ten sinh vien: ");
                fgets(s.name, sizeof(s.name), stdin);
                s.name[strcspn(s.name, "\n")] = '\0';
                printf("Nhap tuoi: ");
                scanf("%d", &s.age); getchar();
                printf("Nhap GPA: ");
                scanf("%f", &s.gpa); getchar();
                addStudent(students, &count, s);
                break;
            }
            case 8: {
                // Ch?c nãng 8: Xóa sinh viên theo ID
                if (count == 0) {
                    printf("Chua co du lieu danh sach.\n");
                } else {
                    int id;
                    printf("Nhap ID cua sinh vien muon xoa: ");
                    scanf("%d", &id); getchar();
                    deleteStudentByID(students, &count, id);
                }
                break;
            }
            case 9:
                // Ch?c nãng 9: Sinh 10 sinh viên gi? l?p ð? test
                generate10DemoStudents(students, &count);
                break;
            case 0:
                // Ch?c nãng 0: Thoát chýõng tr?nh
                running = 0;
                printf("Tam biet!\n");
                break;
            default:
                printf("Lua chon khong hop le, vui long nhap lai.\n");
        }
    }

    return 0;
}
