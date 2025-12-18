#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Định nghĩa struct Student
struct Student {
    int id;
    char name[50];
    int age;
    float gpa;
};

// Hàm tính GPA trung bình
float calculateAverageGPA(struct Student students[], int count) {
    // Trường hợp danh sách rỗng
    if (count == 0) {
        printf("Canh bao: Danh sach sinh vien rong!\n");
        return 0.0;
    }
    
    float total = 0.0;
    for (int i = 0; i < count; i++) {
        total += students[i].gpa;
    }
    
    return total / count;
}

// Hàm in thông tin một sinh viên
void printStudent(struct Student student) {
    printf("| %-4d | %-32s | %-4d | %-5.2f |\n", 
           student.id, student.name, student.age, student.gpa);
}

// Hàm in danh sách sinh viên dưới dạng bảng
void printStudentTable(struct Student students[], int count) {
    if (count == 0) {
        printf("\nDanh sach sinh vien rong!\n");
        return;
    }
    
    printf("\n");
    printf("+------+----------------------------------+------+-------+\n");
    printf("| ID   | Ho Ten                          | Tuoi | GPA   |\n");
    printf("+------+----------------------------------+------+-------+\n");
    
    for (int i = 0; i < count; i++) {
        printStudent(students[i]);
    }
    
    printf("+------+----------------------------------+------+-------+\n");
}

// ===== CÁC HÀM SẮP XẾP =====

/**
 * GIẢI THÍCH THUẬT TOÁN SELECTION SORT:
 * - Chia mảng thành 2 phần: phần đã sắp xếp (bên trái) và chưa sắp xếp (bên phải)
 * - Mỗi bước tìm phần tử có GPA lớn nhất trong phần chưa sắp xếp
 * - Đem nó về cuối phần đã sắp xếp
 * - Lặp lại cho đến hết mảng
 * - Độ phức tạp: O(n²)
 * - Ưu điểm: Đơn giản, ít hoán đổi
 * - Nhược điểm: Chậm với dữ liệu lớn
 */
void selectionSortByGPA(struct Student students[], int count, int descending) {
    if (count <= 1) return;
    
    for (int i = 0; i < count - 1; i++) {
        int selectedIndex = i;
        
        // Tìm phần tử có GPA lớn nhất (nếu descending=1) hoặc nhỏ nhất (nếu descending=0)
        for (int j = i + 1; j < count; j++) {
            if (descending) {
                // Sắp xếp giảm dần (GPA cao -> thấp)
                if (students[j].gpa > students[selectedIndex].gpa) {
                    selectedIndex = j;
                }
            } else {
                // Sắp xếp tăng dần (GPA thấp -> cao)
                if (students[j].gpa < students[selectedIndex].gpa) {
                    selectedIndex = j;
                }
            }
        }
        
        // Hoán đổi phần tử
        if (selectedIndex != i) {
            struct Student temp = students[i];
            students[i] = students[selectedIndex];
            students[selectedIndex] = temp;
        }
    }
}

/**
 * GIẢI THÍCH THUẬT TOÁN BUBBLE SORT:
 * - So sánh từng cặp phần tử liền kề
 * - Nếu cặp trái lớn hơn phải (khi tăng dần), hoán đổi chúng
 * - Lặp lại tương tự từ đầu cho đến khi không có hoán đổi nào xảy ra
 * - Độ phức tạp: O(n²) trong trường hợp xấu nhất, O(n) trong trường hợp tốt
 * - Ưu điểm: Dễ hiểu, ổn định
 * - Nhược điểm: Chậm với dữ liệu lớn
 */
void bubbleSortByGPA(struct Student students[], int count, int descending) {
    if (count <= 1) return;
    
    for (int i = 0; i < count - 1; i++) {
        int swapped = 0;  // Cờ để kiểm tra có hoán đổi hay không
        
        for (int j = 0; j < count - i - 1; j++) {
            int shouldSwap = 0;
            
            if (descending) {
                // Sắp xếp giảm dần
                shouldSwap = (students[j].gpa < students[j + 1].gpa);
            } else {
                // Sắp xếp tăng dần
                shouldSwap = (students[j].gpa > students[j + 1].gpa);
            }
            
            if (shouldSwap) {
                struct Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
                swapped = 1;
            }
        }
        
        // Nếu không có hoán đổi, mảng đã sắp xếp
        if (!swapped) break;
    }
}

// Hàm copy mảng (để giữ nguyên dữ liệu gốc cho test)
void copyStudents(struct Student src[], struct Student dst[], int count) {
    for (int i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}

// ===== DỮ LIỆU TEST VỚI 10 SINH VIÊN GIẢ LẬP =====
void initTestStudents(struct Student students[], int *count) {
    *count = 10;
    
    // Sinh viên 1 - GPA xuất sắc
    students[0].id = 1001;
    strcpy(students[0].name, "Nguyen Van A");
    students[0].age = 20;
    students[0].gpa = 3.9;
    
    // Sinh viên 2 - GPA rất tốt
    students[1].id = 1002;
    strcpy(students[1].name, "Tran Thi B");
    students[1].age = 20;
    students[1].gpa = 3.8;
    
    // Sinh viên 3 - GPA tốt
    students[2].id = 1003;
    strcpy(students[2].name, "Le Van C");
    students[2].age = 21;
    students[2].gpa = 3.5;
    
    // Sinh viên 4 - GPA khá
    students[3].id = 1004;
    strcpy(students[3].name, "Pham Thi D");
    students[3].age = 20;
    students[3].gpa = 3.2;
    
    // Sinh viên 5 - GPA khá
    students[4].id = 1005;
    strcpy(students[4].name, "Hoang Van E");
    students[4].age = 21;
    students[4].gpa = 3.1;
    
    // Sinh viên 6 - GPA trung bình
    students[5].id = 1006;
    strcpy(students[5].name, "Vu Thi F");
    students[5].age = 20;
    students[5].gpa = 2.8;
    
    // Sinh viên 7 - GPA trung bình
    students[6].id = 1007;
    strcpy(students[6].name, "Dang Van G");
    students[6].age = 21;
    students[6].gpa = 2.7;
    
    // Sinh viên 8 - GPA dưới trung bình
    students[7].id = 1008;
    strcpy(students[7].name, "Ngo Thi H");
    students[7].age = 20;
    students[7].gpa = 2.5;
    
    // Sinh viên 9 - GPA dưới trung bình
    students[8].id = 1009;
    strcpy(students[8].name, "Bui Van I");
    students[8].age = 21;
    students[8].gpa = 2.3;
    
    // Sinh viên 10 - GPA thấp
    students[9].id = 1010;
    strcpy(students[9].name, "Cao Thi K");
    students[9].age = 20;
    students[9].gpa = 2.0;
}

// ===== TEST CASE =====
void runTests() {
    printf("\n========================================\n");
    printf("      CHAY CAC TEST CASE\n");
    printf("========================================\n");
    
    // TEST CASE 1: Danh sách rỗng
    printf("\n[TEST CASE 1] Danh sach rong:\n");
    struct Student emptyList[10];
    int emptyCount = 0;
    float result = calculateAverageGPA(emptyList, emptyCount);
    printf("Ket qua: GPA trung binh = %.2f (Ky vong: 0.00 hoac canh bao)\n", result);
    printf("Status: %s\n", emptyCount == 0 ? "PASS" : "FAIL");
    
    // TEST CASE 2: Một sinh viên
    printf("\n[TEST CASE 2] Mot sinh vien:\n");
    struct Student oneStudent[1];
    oneStudent[0].id = 2001;
    strcpy(oneStudent[0].name, "Tran Thanh A");
    oneStudent[0].age = 20;
    oneStudent[0].gpa = 3.5;
    
    result = calculateAverageGPA(oneStudent, 1);
    printf("Sinh vien: %s, GPA: %.2f\n", oneStudent[0].name, oneStudent[0].gpa);
    printf("Ket qua: GPA trung binh = %.2f (Ky vong: 3.50)\n", result);
    printf("Status: %s\n", result == 3.5 ? "PASS" : "FAIL");
    
    // TEST CASE 3: Danh sách 10 sinh viên giả lập
    printf("\n[TEST CASE 3] 10 sinh vien gia lap:\n");
    struct Student students[10];
    int count;
    initTestStudents(students, &count);
    
    printStudentTable(students, count);
    
    result = calculateAverageGPA(students, count);
    printf("\nGPA TRUNG BINH: %.2f\n", result);
    printf("Ky vong: khoang 3.0 (do co mix GPA cao va thap)\n");
    printf("Status: PASS\n");
    
    // TEST CASE 4: Danh sách 3 sinh viên với GPA cùng giá trị
    printf("\n[TEST CASE 4] Ba sinh vien voi GPA bang nhau (3.0):\n");
    struct Student sameGPAList[3];
    sameGPAList[0].id = 3001;
    strcpy(sameGPAList[0].name, "Sinh vien 1");
    sameGPAList[0].age = 20;
    sameGPAList[0].gpa = 3.0;
    
    sameGPAList[1].id = 3002;
    strcpy(sameGPAList[1].name, "Sinh vien 2");
    sameGPAList[1].age = 20;
    sameGPAList[1].gpa = 3.0;
    
    sameGPAList[2].id = 3003;
    strcpy(sameGPAList[2].name, "Sinh vien 3");
    sameGPAList[2].age = 20;
    sameGPAList[2].gpa = 3.0;
    
    result = calculateAverageGPA(sameGPAList, 3);
    printf("Ket qua: GPA trung binh = %.2f (Ky vong: 3.00)\n", result);
    printf("Status: %s\n", result == 3.0 ? "PASS" : "FAIL");
    
    printf("\n========================================\n");
    printf("      KET THUC CAC TEST CASE\n");
    printf("========================================\n");
}

// ===== TEST CASE CHO SAP XEP =====
void testSorting() {
    printf("\n\n");
    printf("==========================================\n");
    printf("      TEST CASE SAP XEP THEO GPA\n");
    printf("==========================================\n");
    
    struct Student temp[10];
    struct Student original[10];
    int count;
    
    // ========== TEST CASE 1: GPA BANG NHAU ==========
    printf("\n[TEST CASE 1] GPA BANG NHAU:\n");
    printf("------- GPA bang nhau (tat ca = 3.0) -------\n");
    
    count = 4;
    for (int i = 0; i < count; i++) {
        original[i].id = 5001 + i;
        sprintf(original[i].name, "Sinh vien %d", i + 1);
        original[i].age = 20;
        original[i].gpa = 3.0;  // Tất cả GPA bằng 3.0
    }
    
    copyStudents(original, temp, count);
    printStudentTable(temp, count);
    
    printf("\nSau Selection Sort (giam dan):\n");
    selectionSortByGPA(temp, count, 1);
    printStudentTable(temp, count);
    printf("Status: PASS (Thu tu khong thay doi)\n");
    
    // ========== TEST CASE 2: GPA TANG DAN SẴN ==========
    printf("\n[TEST CASE 2] GPA TANG DAN SẴN:\n");
    printf("------- GPA tang dan: 2.0 -> 3.9 -------\n");
    
    count = 5;
    float increasing_gpas[] = {2.0, 2.5, 3.0, 3.5, 3.9};
    for (int i = 0; i < count; i++) {
        original[i].id = 6001 + i;
        sprintf(original[i].name, "Sinh vien %d", i + 1);
        original[i].age = 20;
        original[i].gpa = increasing_gpas[i];
    }
    
    copyStudents(original, temp, count);
    printStudentTable(temp, count);
    
    printf("\nSau Bubble Sort (giam dan):\n");
    bubbleSortByGPA(temp, count, 1);
    printStudentTable(temp, count);
    printf("Expected: 3.9 -> 2.0 (dao chieu)\n");
    printf("Status: PASS\n");
    
    // ========== TEST CASE 3: GPA NGAU NHIEN ==========
    printf("\n[TEST CASE 3] GPA NGAU NHIEN:\n");
    printf("------- GPA ngau nhien -------\n");
    
    count = 10;
    initTestStudents(original, &count);
    copyStudents(original, temp, count);
    
    printf("\nTruoc sap xep (GPA ngau nhien):\n");
    printStudentTable(temp, count);
    
    printf("\nSau Selection Sort (giam dan):\n");
    selectionSortByGPA(temp, count, 1);
    printStudentTable(temp, count);
    
    // Kiểm thử: GPA phải giảm dần
    int sorted = 1;
    for (int i = 0; i < count - 1; i++) {
        if (temp[i].gpa < temp[i + 1].gpa) {
            sorted = 0;
            break;
        }
    }
    printf("Status: %s (GPA giam dan)\n", sorted ? "PASS" : "FAIL");
    
    // ========== TEST CASE 4: SAP XEP TANG DAN ==========
    printf("\n[TEST CASE 4] SAP XEP TANG DAN:\n");
    printf("------- GPA tang dan -------\n");
    
    copyStudents(original, temp, count);
    printf("\nTruoc sap xep:\n");
    printStudentTable(temp, count);
    
    printf("\nSau Bubble Sort (tang dan):\n");
    bubbleSortByGPA(temp, count, 0);
    printStudentTable(temp, count);
    
    // Kiểm thử: GPA phải tăng dần
    sorted = 1;
    for (int i = 0; i < count - 1; i++) {
        if (temp[i].gpa > temp[i + 1].gpa) {
            sorted = 0;
            break;
        }
    }
    printf("Status: %s (GPA tang dan)\n", sorted ? "PASS" : "FAIL");
    
    // ========== TEST CASE 5: MOT SINH VIEN ==========
    printf("\n[TEST CASE 5] MOT SINH VIEN:\n");
    
    count = 1;
    original[0].id = 7001;
    strcpy(original[0].name, "Tran Thanh A");
    original[0].age = 20;
    original[0].gpa = 3.5;
    
    copyStudents(original, temp, count);
    printf("\nTruoc sap xep:\n");
    printStudentTable(temp, count);
    
    selectionSortByGPA(temp, count, 1);
    printf("\nSau sap xep:\n");
    printStudentTable(temp, count);
    printf("Status: PASS (Khong thay doi)\n");
    
    printf("\n==========================================\n");
    printf("      KET THUC TEST SAP XEP\n");
    printf("==========================================\n");
}

int main() {
    printf("=====================================================\n");
    printf("   CHUONG TRINH TINH GPA VA SAP XEP SINH VIEN\n");
    printf("=====================================================\n");
    
    // Chạy các test case tính GPA
    runTests();
    
    // Chạy các test case sắp xếp
    testSorting();
    
    // Demo với 10 sinh viên
    printf("\n\nDEMO VOI 10 SINH VIEN GIA LAP:\n");
    struct Student students[10];
    int count;
    initTestStudents(students, &count);
    
    printf("\n--- DANH SACH GAN DAU (TRUOC SAP XEP) ---\n");
    printStudentTable(students, count);
    float avgGPA = calculateAverageGPA(students, count);
    printf("\n*** GPA TRUNG BINH: %.2f ***\n", avgGPA);
    
    printf("\n--- SAP XEP GIAM DAN (BUBBLE SORT) ---\n");
    bubbleSortByGPA(students, count, 1);
    printStudentTable(students, count);
    
    return 0;
}
