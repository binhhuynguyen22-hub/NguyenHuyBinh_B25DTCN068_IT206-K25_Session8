#include <stdio.h>
#include <string.h>

// Định nghĩa struct Student
struct Student {
    int id;
    char name[50];
    int age;
    float gpa;
};

// Hàm nhập thông tin một sinh viên
void inputStudent(struct Student *student) {
    printf("Nhap ID: ");
    scanf("%d", &student->id);
    getchar(); // Xóa ký tự newline còn lại trong buffer
    
    printf("Nhap ho ten: ");
    fgets(student->name, sizeof(student->name), stdin);
    // Xóa ký tự newline ở cuối chuỗi nếu có
    int len = strlen(student->name);
    if (len > 0 && student->name[len - 1] == '\n') {
        student->name[len - 1] = '\0';
    }
    
    printf("Nhap tuoi: ");
    scanf("%d", &student->age);
    
    printf("Nhap GPA: ");
    scanf("%f", &student->gpa);
    getchar(); // Xóa ký tự newline còn lại trong buffer
}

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
    struct Student students[5];
    int count;
    
    printf("=== NHAP THONG TIN SINH VIEN ===\n");
    printf("Nhap so luong sinh vien (toi da 5): ");
    scanf("%d", &count);
    getchar(); // Xóa ký tự newline còn lại trong buffer
    
    // Kiểm tra số lượng hợp lệ
    if (count < 1 || count > 5) {
        printf("So luong khong hop le! Chi cho phep tu 1 den 5 sinh vien.\n");
        return 1;
    }
    
    // Nhập thông tin từng sinh viên
    for (int i = 0; i < count; i++) {
        printf("\n--- Sinh vien %d ---\n", i + 1);
        inputStudent(&students[i]);
    }
    
    // In danh sách sinh viên
    printf("\n=== DANH SACH SINH VIEN ===\n");
    printStudentTable(students, count);
    
    return 0;
}
