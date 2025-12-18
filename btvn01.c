#include <stdio.h>

struct Student {
    int id;
    char name[50];
    int age;
    float gpa;
};

void printStudents(struct Student students[], int n) {
    printf("%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    for (int i = 0; i < n; i++) {
        printf("%-5d %-20s %-5d %-5.2f\n", students[i].id, students[i].name, students[i].age, students[i].gpa);
    }
}

int main() {
    struct Student students[3] = {
        {1, "Nguyen Van A", 20, 3.6},
        {2, "Tran Thi B", 19, 3.8},
        {3, "Le Van C", 21, 3.5}
    };

    printStudents(students, 3);
    return 0;
}
