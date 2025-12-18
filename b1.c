#include <stdio.h>
#include <string.h>

// Định nghĩa struct Student
struct Student {
    int id;
    char name[50];
    int age;
    float gpa;
};

// Hàm in danh sách sinh viên dưới dạng bảng
void printStudentTable(struct Student students[], int count) {
    // In header của bảng
    printf("\n");
    printf("+------+----------------------------------+------+-------+\n");
    printf("| ID   | Ho Ten                          | Tuoi | GPA   |\n");
    printf("+------+----------------------------------+------+-------+\n");
    
    // In từng sinh viên
    for (int i = 0; i < count; i++) {
        printf("| %-4d | %-32s | %-4d | %-5.2f |\n", 
               students[i].id, 
               students[i].name, 
               students[i].age, 
               students[i].gpa);
    }
    
    // In footer của bảng
    printf("+------+----------------------------------+------+-------+\n");
    printf("\n");
}

int main() {
    // Khởi tạo 3 sinh viên
    struct Student students[3];
    
    // Sinh viên 1
    students[0].id = 1;
    strcpy(students[0].name, "Nguyen Van A");
    students[0].age = 20;
    students[0].gpa = 3.75;
    
    // Sinh viên 2
    students[1].id = 2;
    strcpy(students[1].name, "Tran Thi B");
    students[1].age = 21;
    students[1].gpa = 3.90;
    
    // Sinh viên 3
    students[2].id = 3;
    strcpy(students[2].name, "Le Van C");
    students[2].age = 19;
    students[2].gpa = 3.65;
    
    // In danh sách sinh viên
    printf("=== DANH SACH SINH VIEN ===\n");
    printStudentTable(students, 3);
    
    return 0;
}
