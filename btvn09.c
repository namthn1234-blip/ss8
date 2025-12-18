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

// Hàm nh?p danh sách sinh viên t? bàn phím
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

// Hàm lýu danh sách sinh viên vào file tên b?t k? (t?c là t?ng l?p có file riêng)
void saveToFile(const char *filename, const struct Student students[], int n) {
    // M? file týõng ?ng v?i l?p (classA.txt, classB.txt, ...)
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Khong the mo file %s de ghi.\n", filename);
        return;
    }

    // Ghi tiêu ð? c?t vào file
    fprintf(fp, "%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    // Ghi t?ng sinh viên
    for (int i = 0; i < n; i++) {
        fprintf(fp, "%-5d %-20s %-5d %-5.2f\n", 
                students[i].id, students[i].name, students[i].age, students[i].gpa);
    }

    fclose(fp);
    printf("Da luu danh sach sinh vien vao file %s\n", filename);
}

// Hàm ð?c danh sách sinh viên t? file tên b?t k?
int readFromFile(const char *filename, struct Student students[MAX_STUDENTS]) {
    // Yêu c?u nh?p tên file và m? file
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Khong the mo file %s de doc.\n", filename);
        return 0;
    }

    char line[100];
    // Ð?c tiêu ð? (b? qua d?ng ð?u)
    fgets(line, sizeof(line), fp);

    int count = 0;
    // Ð?c t?ng d?ng và l?y thông tin t?ng b?n sinh viên
    while (fgets(line, sizeof(line), fp) && count < MAX_STUDENTS) {
        // Ð?c các trý?ng theo ðúng ð?nh d?ng ð? lýu bên trên
        sscanf(line, "%d %49[^0-9] %d %f",
               &students[count].id,
               students[count].name,
               &students[count].age,
               &students[count].gpa);

        // Lo?i b? kho?ng tr?ng cu?i tên (n?u có)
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

// Nh?p ID t?m ki?m t? ngý?i dùng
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

// ==== Bubble Sort gi?m d?n theo GPA ====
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

// Sinh d? li?u gi? l?p cho classA.txt
void generateData_ClassA() {
    struct Student students[] = {
        {1, "Nguyen Van A1", 20, 3.5},
        {2, "Tran Thi B1", 21, 3.8},
        {3, "Le Van C1", 19, 3.2},
        {4, "Pham Van D1", 22, 2.9},
        {5, "Do Thi E1", 20, 3.6}
    };
    saveToFile("classA.txt", students, 5);
}

// Sinh d? li?u gi? l?p cho classB.txt
void generateData_ClassB() {
    struct Student students[] = {
        {1, "Nguyen Van A2", 18, 2.8},
        {2, "Do Thi B2", 19, 3.1},
        {3, "Tran Van C2", 20, 2.5},
        {4, "Le Thi D2", 22, 3.7},
        {5, "Pham Van E2", 20, 2.9},
        {6, "Nguyen Van F2", 21, 3.3}
    };
    saveToFile("classB.txt", students, 6);
}

// Sinh d? li?u gi? l?p cho classC.txt
void generateData_ClassC() {
    struct Student students[] = {
        {1, "Bui Thi A3", 23, 2.5},
        {2, "Pham Van B3", 22, 3.0},
        {3, "Do Van C3", 21, 2.7},
        {4, "Hoang Thi D3", 22, 2.8}
    };
    saveToFile("classC.txt", students, 4);
}

// Hàm sinh t? ð?ng d? li?u 3 l?p
void generateAllDemoClasses() {
    // Ghi chú: G?i t?ng hàm ð? t?o file d? li?u m?u cho 3 l?p
    generateData_ClassA();
    generateData_ClassB();
    generateData_ClassC();
    printf("=== Da sinh du lieu mau cho ca 3 lop: classA.txt, classB.txt, classC.txt ===\n");
}

void test_add_and_delete() {
    struct Student students[MAX_STUDENTS];
    int count = 0;
    struct Student s1 = {1, "Nguyen Van A", 20, 3.5};
    struct Student s2 = {2, "Tran Thi B", 21, 3.6};
    struct Student s3 = {1, "Le Van C", 22, 3.7}; // Trùng ID (1)
    struct Student s4 = {3, "Do Thi D", 25, 3.2};

    printf("== Test addStudent ==\n");
    addStudent(students, &count, s1); // OK
    addStudent(students, &count, s2); // OK
    addStudent(students, &count, s3); // Trùng ID
    addStudent(students, &count, s4); // OK

    printStudents(students, count);

    printf("\n== Test deleteStudentByID ==\n");
    int result_delete = deleteStudentByID(students, &count, 5); // Không t?n t?i
    printf("Ket qua xoa ID 5: %s\n", result_delete ? "Thanh cong" : "Khong thanh cong");

    result_delete = deleteStudentByID(students, &count, 2); // Có t?n t?i
    printf("Ket qua xoa ID 2: %s\n", result_delete ? "Thanh cong" : "Khong thanh cong");

    printStudents(students, count);
}

int main() {
    struct Student students[MAX_STUDENTS];
    int count = 0;
    char filename[100];

    // Menu chi ti?t v? x? l? ða l?p và file
    printf("=============== QUAN LY DA LOP HOC ===============\n");
    printf("1. Nhap du lieu va luu vao file cua mot lop moi\n");
    printf("2. Mo file lop va in ra man hinh\n");
    printf("3. Tra cuu sinh vien theo ID tu file lop\n");
    printf("4. Sinh du lieu mau cho 3 lop (classA.txt, classB.txt, classC.txt)\n");
    printf("5. Test sap xep giam dan GPA voi file lop\n");
    printf("6. Them/xoa sinh vien tren bo nho\n");
    printf("7. Test case them/xoa (test manual)\n");
    printf("Chon chuc nang (1-7): ");

    int choice;
    scanf("%d", &choice);
    getchar();

    if (choice == 1) {
        // ==== Nh?p tên file cho l?p (ví d? classA.txt) ====
        printf("Nhap ten file de luu danh sach lop (vi du: classA.txt): ");
        fgets(filename, sizeof(filename), stdin);
        filename[strcspn(filename, "\n")] = '\0';

        // ==== Nh?p danh sách sinh viên và lýu vào file c?a l?p týõng ?ng ====
        inputStudents(students, &count);
        saveToFile(filename, students, count);

    } else if (choice == 2) {
        // ==== Nh?p tên file l?p mu?n ð?c ====
        printf("Nhap ten file lop muon doc (vi du: classA.txt): ");
        fgets(filename, sizeof(filename), stdin);
        filename[strcspn(filename, "\n")] = '\0';

        // ==== Ð?c d? li?u t? file l?p và in ra ====
        count = readFromFile(filename, students);

        if (count > 0) {
            printf("Danh sach sinh vien trong lop (%s):\n", filename);
            printStudents(students, count);
            float avg = calcAverageGPA(students, count);
            printf("GPA trung binh cua lop la: %.2f\n", avg);
        }

    } else if (choice == 3) {
        // ==== Nh?p tên file l?p, ð?c danh sách, th?c hi?n t?m ki?m ID ====
        printf("Nhap ten file lop can tra cuu (vi du: classA.txt): ");
        fgets(filename, sizeof(filename), stdin);
        filename[strcspn(filename, "\n")] = '\0';
        count = readFromFile(filename, students);

        if (count > 0) {
            int searchID = inputSearchID();
            int idx = findStudentByID(students, count, searchID);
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
        // ==== Sinh d? li?u m?u cho c? 3 l?p ====
        generateAllDemoClasses();

    } else if (choice == 5) {
        // ==== Nh?p tên file l?p mu?n s?p x?p danh sách ====
        printf("Nhap ten file lop muon sap xep (vi du: classA.txt): ");
        fgets(filename, sizeof(filename), stdin);
        filename[strcspn(filename, "\n")] = '\0';
        count = readFromFile(filename, students);

        if (count > 0) {
            printf("Danh sach truoc khi sap xep:\n");
            printStudents(students, count);
            sortStudentsByGPADesc(students, count);
            printf("Danh sach sau khi sap xep GPA giam dan:\n");
            printStudents(students, count);
        } else {
            printf("Khong doc duoc du lieu tu file lop.\n");
        }
    } else if (choice == 6) {
        // ==== Thêm/xóa sinh viên trên b? nh?, không lýu file ====
        int done = 0;
        count = 0;
        while (!done) {
            printf("[A]dd/[D]elete/[P]rint/[Q]uit: ");
            char cmd;
            scanf(" %c", &cmd);
            getchar();
            if (cmd == 'A' || cmd == 'a') {
                struct Student s;
                printf("Nhap ID: "); scanf("%d", &s.id); getchar();
                printf("Nhap ten sinh vien: "); fgets(s.name, sizeof(s.name), stdin); s.name[strcspn(s.name, "\n")] = '\0';
                printf("Nhap tuoi: "); scanf("%d", &s.age); getchar();
                printf("Nhap GPA: "); scanf("%f", &s.gpa); getchar();
                addStudent(students, &count, s);
            } else if (cmd == 'D' || cmd == 'd') {
                printf("Nhap ID sinh vien muon xoa: ");
                int id; scanf("%d", &id); getchar();
                deleteStudentByID(students, &count, id);
            } else if (cmd == 'P' || cmd == 'p') {
                printStudents(students, count);
            } else if (cmd == 'Q' || cmd == 'q') {
                done = 1;
            } else {
                printf("Lenh khong hop le.\n");
            }
        }
    } else if (choice == 7) {
        // ==== Test case hàm add/xoa ====
        test_add_and_delete();
    } else {
        printf("Lua chon khong hop le.\n");
    }

    return 0;
}
