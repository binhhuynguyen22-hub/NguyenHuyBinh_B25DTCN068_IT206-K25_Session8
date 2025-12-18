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

// Hàm lưu danh sách sinh viên vào file
int saveToFile(struct Student students[], int count, const char *filename) {
    FILE *file = fopen(filename, "w");
    
    if (file == NULL) {
        printf("Khong the mo file %s de ghi!\n", filename);
        return 0; // Thất bại
    }
    
    // Ghi header
    fprintf(file, "ID\tHo Ten\t\t\t\tTuoi\tGPA\n");
    fprintf(file, "-----------------------------------------------------------\n");
    
    // Ghi từng sinh viên
    for (int i = 0; i < count; i++) {
        fprintf(file, "%d\t%-32s\t%d\t%.2f\n", 
                students[i].id, 
                students[i].name, 
                students[i].age, 
                students[i].gpa);
    }
    
    fclose(file);
    return 1; // Thành công
}

/**
 * Tìm kiếm sinh viên theo ID trong danh sách
 * 
 * @param students Mảng chứa danh sách sinh viên
 * @param count Số lượng sinh viên trong mảng
 * @param id ID của sinh viên cần tìm (có thể là số âm, dương hoặc không tồn tại)
 * @return Con trỏ tới struct Student nếu tìm thấy, NULL nếu không tìm thấy
 * 
 * @note Hàm sẽ tìm kiếm tuyến tính (linear search) qua toàn bộ danh sách
 * @note ID âm vẫn có thể được tìm thấy nếu tồn tại trong danh sách
 * 
 * @example
 *   struct Student students[5] = {{1, "Nguyen Van A", 20, 3.5}, ...};
 *   struct Student *found = searchStudentById(students, 5, 1);
 *   if (found != NULL) {
 *       printf("Tim thay: %s\n", found->name);
 *   }
 */
struct Student* searchStudentById(struct Student students[], int count, int id) {
    // Duyệt qua toàn bộ danh sách
    for (int i = 0; i < count; i++) {
        // So sánh ID
        if (students[i].id == id) {
            return &students[i]; // Trả về con trỏ tới sinh viên tìm thấy
        }
    }
    // Không tìm thấy
    return NULL;
}

/**
 * In thông tin một sinh viên
 * 
 * @param student Con trỏ tới struct Student cần in
 * 
 * @note Nếu student là NULL, hàm sẽ không in gì
 */
void printStudent(struct Student *student) {
    if (student != NULL) {
        printf("\nThong tin sinh vien:\n");
        printf("  ID: %d\n", student->id);
        printf("  Ho ten: %s\n", student->name);
        printf("  Tuoi: %d\n", student->age);
        printf("  GPA: %.2f\n", student->gpa);
    }
}

// Hàm đọc danh sách sinh viên từ file
int loadFromFile(struct Student students[], int maxCount, const char *filename) {
    FILE *file = fopen(filename, "r");
    
    if (file == NULL) {
        printf("Khong the mo file %s de doc!\n", filename);
        return 0; // Thất bại
    }
    
    char line[256];
    int count = 0;
    int lineNumber = 0;
    
    // Đọc từng dòng trong file
    while (fgets(line, sizeof(line), file) != NULL && count < maxCount) {
        lineNumber++;
        
        // Bỏ qua dòng header (dòng 1) và dòng phân cách (dòng 2)
        if (lineNumber <= 2) {
            continue;
        }
        
        // Xóa ký tự newline ở cuối
        int len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
            len--;
        }
        
        // Bỏ qua dòng trống
        if (len <= 0) {
            continue;
        }
        
        // Parse dữ liệu từ dòng
        // Định dạng: ID\tName (có thể có tab và khoảng trắng)\t\tAge\tGPA
        struct Student student;
        
        // Tìm tất cả các số trong dòng (ID, Age, GPA)
        int numbers[3];
        int numCount = 0;
        char *ptr = line;
        
        // Đọc tất cả các số trong dòng
        while (*ptr != '\0' && numCount < 3) {
            if (*ptr >= '0' && *ptr <= '9') {
                int num = 0;
                // Đọc số nguyên
                while (*ptr >= '0' && *ptr <= '9') {
                    num = num * 10 + (*ptr - '0');
                    ptr++;
                }
                // Nếu có dấu chấm phía sau, đây là GPA (số thập phân)
                if (*ptr == '.') {
                    // Bỏ qua phần đọc số thập phân, sẽ xử lý riêng
                    ptr++;
                    while (*ptr >= '0' && *ptr <= '9') ptr++;
                }
                if (numCount < 3) {
                    numbers[numCount] = num;
                    numCount++;
                }
            } else {
                ptr++;
            }
        }
        
        // Cần có ít nhất 2 số (ID và Age), có thể có 3 (ID, Age, và phần nguyên của GPA)
        if (numCount < 2) continue;
        
        student.id = numbers[0];
        student.age = numbers[1];
        
        // Đọc GPA (số thập phân)
        ptr = line;
        float gpa;
        // Tìm số thập phân cuối cùng (GPA)
        char *lastDot = strrchr(line, '.');
        if (lastDot != NULL) {
            // Đọc GPA từ vị trí trước dấu chấm
            char *gpaStart = lastDot - 1;
            while (gpaStart >= line && *gpaStart >= '0' && *gpaStart <= '9') {
                gpaStart--;
            }
            gpaStart++;
            if (sscanf(gpaStart, "%f", &student.gpa) == 1) {
                // GPA đã được đọc
            } else {
                student.gpa = 0.0;
            }
        } else {
            // Không có dấu chấm, GPA là số nguyên
            if (numCount >= 3) {
                student.gpa = (float)numbers[2];
            } else {
                student.gpa = 0.0;
            }
        }
        
        // Tìm và đọc tên (phần giữa ID và Age)
        // Tìm vị trí sau ID
        ptr = line;
        while (*ptr != '\0' && (*ptr < '0' || *ptr > '9')) ptr++;
        while (*ptr >= '0' && *ptr <= '9') ptr++; // Bỏ qua ID
        while (*ptr == '\t' || *ptr == ' ') ptr++;
        
        char *nameStart = ptr;
        
        // Tìm vị trí trước Age (số thứ hai - không phải phần của GPA)
        // Tìm số đầu tiên sau ID mà không phải là phần của số thập phân
        char *nameEnd = nameStart;
        while (*nameEnd != '\0') {
            if (*nameEnd >= '0' && *nameEnd <= '9') {
                // Kiểm tra xem có phải là Age không (số ngắn, không có dấu chấm ngay sau)
                char *check = nameEnd;
                int digitCount = 0;
                while (*check >= '0' && *check <= '9') {
                    digitCount++;
                    check++;
                }
                // Nếu là số 1-3 chữ số và không có dấu chấm ngay sau, đây là Age
                if (digitCount >= 1 && digitCount <= 3 && *check != '.') {
                    // Kiểm tra phía trước có phải là tab/space không (đảm bảo đây là Age, không phải phần của tên)
                    char *before = nameEnd - 1;
                    while (before >= nameStart && (*before == ' ' || *before == '\t')) {
                        before--;
                    }
                    // Nếu trước số là tab hoặc đã đến đầu, đây là Age
                    if (before < nameStart || *before == '\t') {
                        nameEnd--;
                        // Xóa khoảng trắng/tab ở cuối tên
                        while (nameEnd >= nameStart && (*nameEnd == ' ' || *nameEnd == '\t')) {
                            nameEnd--;
                        }
                        nameEnd++;
                        break;
                    }
                }
            }
            nameEnd++;
        }
        
        // Copy tên
        int nameLen = nameEnd - nameStart;
        if (nameLen > 49) nameLen = 49;
        if (nameLen > 0) {
            strncpy(student.name, nameStart, nameLen);
            student.name[nameLen] = '\0';
        } else {
            student.name[0] = '\0';
        }
        
        // Xóa khoảng trắng thừa ở đầu và cuối tên
        // Xóa ở cuối
        len = strlen(student.name);
        while (len > 0 && (student.name[len - 1] == ' ' || student.name[len - 1] == '\t')) {
            student.name[len - 1] = '\0';
            len--;
        }
        // Xóa ở đầu
        ptr = student.name;
        while (*ptr == ' ' || *ptr == '\t') ptr++;
        if (ptr != student.name) {
            memmove(student.name, ptr, strlen(ptr) + 1);
        }
        
        // Lưu sinh viên vào mảng
        students[count] = student;
        count++;
    }
    
    fclose(file);
    return count; // Trả về số lượng sinh viên đã đọc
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
    
    // Lưu danh sách vào file
    if (saveToFile(students, count, "students.txt")) {
        printf("Da luu danh sach sinh vien vao file students.txt thanh cong!\n");
    } else {
        printf("Loi khi luu danh sach sinh vien vao file!\n");
    }
    
    // Đọc danh sách từ file và in ra màn hình
    printf("\n=== DOC TU FILE VA IN DANH SACH ===\n");
    struct Student loadedStudents[5];
    int loadedCount = loadFromFile(loadedStudents, 5, "students.txt");
    
    if (loadedCount > 0) {
        printf("Da doc duoc %d sinh vien tu file students.txt\n", loadedCount);
        printStudentTable(loadedStudents, loadedCount);
    } else {
        printf("Khong doc duoc du lieu tu file hoac file trong!\n");
    }
    
    // Tìm kiếm sinh viên theo ID
    printf("\n=== TIM KIEM SINH VIEN THEO ID ===\n");
    int searchId;
    printf("Nhap ID sinh vien can tim: ");
    scanf("%d", &searchId);
    
    // Tìm trong danh sách đã nhập
    struct Student *found = searchStudentById(students, count, searchId);
    
    if (found != NULL) {
        printf("\nTim thay sinh vien trong danh sach da nhap:\n");
        printStudent(found);
    } else {
        printf("\nKhong tim thay sinh vien co ID = %d trong danh sach da nhap\n", searchId);
        
        // Thử tìm trong danh sách đã đọc từ file
        if (loadedCount > 0) {
            found = searchStudentById(loadedStudents, loadedCount, searchId);
            if (found != NULL) {
                printf("Tim thay sinh vien trong danh sach da doc tu file:\n");
                printStudent(found);
            } else {
                printf("Khong tim thay sinh vien co ID = %d trong danh sach tu file\n", searchId);
            }
        }
    }
    
    return 0;
}
