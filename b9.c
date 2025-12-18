#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Dinh nghia struct Student
struct Student {
    int id;
    char name[50];
    int age;
    float gpa;
};

// ============================================================================
// HAM IN DANH SACH SINH VIEN
// ============================================================================
/**
 * In danh sach sinh vien duoi dang bang co dinh dang dep
 * Kiem tra neu danh sach rong thi in thong bao
 */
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
        printf("| %-4d | %-32s | %-4d | %-5.2f |\n", 
               students[i].id, students[i].name, students[i].age, students[i].gpa);
    }
    
    printf("+------+----------------------------------+------+-------+\n");
}

// ============================================================================
// HAM TINH GPA TRUNG BINH
// ============================================================================
/**
 * Tinh GPA trung binh cua danh sach sinh vien
 * - Kiem tra danh sach co rong khong
 * - Cong tat ca GPA
 * - Chia cho so luong sinh vien
 */
float calculateAverageGPA(struct Student students[], int count) {
    if (count == 0) {
        return 0.0;
    }
    
    float total = 0.0;
    for (int i = 0; i < count; i++) {
        total += students[i].gpa;
    }
    
    return total / count;
}

// ============================================================================
// HAM THEM SINH VIEN MOI
// ============================================================================
/**
 * HAM: addStudent
 * 
 * MUC DICH:
 *   Them mot sinh vien moi vao danh sach
 * 
 * THAM SO:
 *   @param students    - Mang chua danh sach sinh vien
 *   @param count       - Con tro den so luong sinh vien hien tai
 *   @param max_size    - Kich thuoc toi da cua mang
 *   @param newStudent  - Con tro toi struct Student moi can them
 * 
 * KIEU TRA VE:
 *   @return int        - Tra ve 1 neu them thanh cong, 0 neu that bai
 * 
 * XU LY CHI TIET:
 *   BUOC 1: Kiem tra mang co day khong
 *   - Neu count >= max_size: mang day, khong the them
 *   - In thong bao loi va tra ve 0
 *   
 *   BUOC 2: Kiem tra ID co trung khong
 *   - Duyet qua tat ca sinh vien co san
 *   - Neu tim thay sinh vien co cung ID: ID bi trung
 *   - In thong bao loi va tra ve 0 (khong them)
 *   - Neu khong tim thay: tien hanh them
 *   
 *   BUOC 3: Them sinh vien vao cuoi danh sach
 *   - Copy thong tin tu newStudent vao students[count]
 *   - Tang count len 1
 *   - In thong bao thanh cong
 *   - Tra ve 1
 * 
 * KHAM KHAO:
 *   - Tang do phuc tap: O(n) vi phai duyet check trung ID
 *   - An toan: Da kiem tra mang day va ID trung
 * 
 * GIAI PHAP DI KIP:
 *   - Su dung hash table de tang toc doc tim ID (O(1))
 *   - Tao database de luu tru du lieu dai han
 */
int addStudent(struct Student students[], int *count, int max_size, 
               struct Student newStudent) {
    // BUOC 1: KIEM TRA MANG CO DAY KHONG
    printf("\n>>> BUOC 1: Kiem tra khong gian trong mang...\n");
    if (*count >= max_size) {
        printf("LOI: Danh sach sinh vien da day!\n");
        printf("Khong the them sinh vien moi (toi da %d sinh vien)\n", max_size);
        return 0;
    }
    printf("    [OK] Mang con trong gian (hien tai: %d / %d)\n", *count, max_size);
    
    // BUOC 2: KIEM TRA ID CO TRUNG KHONG
    printf("\n>>> BUOC 2: Kiem tra ID co trung khong...\n");
    for (int i = 0; i < *count; i++) {
        if (students[i].id == newStudent.id) {
            printf("LOI: ID %d da ton tai!\n", newStudent.id);
            printf("Sinh vien: %s (ID: %d) co san trong danh sach\n", 
                   students[i].name, students[i].id);
            printf("Vui long su dung ID khac!\n");
            return 0;
        }
    }
    printf("    [OK] ID %d khong trung lap, co the them\n", newStudent.id);
    
    // BUOC 3: THEM SINH VIEN VAO CUOI DANH SACH
    printf("\n>>> BUOC 3: Them sinh vien vao danh sach...\n");
    students[*count] = newStudent;
    (*count)++;
    printf("    [OK] Da them sinh vien thanh cong!\n");
    printf("    Thong tin: ID=%d, Ten=%s, Tuoi=%d, GPA=%.2f\n", 
           newStudent.id, newStudent.name, newStudent.age, newStudent.gpa);
    printf("    Danh sach hien co %d sinh vien\n", *count);
    
    return 1;
}

// ============================================================================
// HAM XOA SINH VIEN THEO ID
// ============================================================================
/**
 * HAM: deleteStudentById
 * 
 * MUC DICH:
 *   Xoa mot sinh vien khoi danh sach theo ID
 * 
 * THAM SO:
 *   @param students - Mang chua danh sach sinh vien
 *   @param count    - Con tro den so luong sinh vien hien tai
 *   @param id       - ID cua sinh vien can xoa
 * 
 * KIEU TRA VE:
 *   @return int     - Tra ve 1 neu xoa thanh cong, 0 neu that bai
 * 
 * XU LY CHI TIET:
 *   BUOC 1: Tim kiem sinh vien co ID tuong ung
 *   - Duyet qua tat ca sinh vien trong danh sach
 *   - Neu tim thay: ghi nho vi tri (index)
 *   - Neu khong tim thay: danh sach khong co sinh vien nay
 *   - In thong bao loi va tra ve 0
 *   
 *   BUOC 2: Xoa bang cach dich chuyen phan tu
 *   - Dich chuyen tat ca phan tu sau vi tri tim thay len tren 1 vi tri
 *   - Cach: Tu vi tri tim thay, copy phan tu tiep theo de ghi de
 *   - Lap cho den het danh sach
 *   - Giam count di 1
 *   
 *   BUOC 3: Hoan thanh xoa
 *   - In thong bao sinh vien da xoa
 *   - In danh sach moi sau khi xoa
 *   - Tra ve 1 (thanh cong)
 * 
 * KHAM KHAO:
 *   - Tang do phuc tap: O(n) vi phai tim va dich chuyen
 *   - An toan: Da kiem tra ID ton tai truoc khi xoa
 * 
 * GIAI PHAP DI KIP:
 *   - Su dung linked list de O(1) xoa (chi can cap nhat con tro)
 *   - Thay vi xoa that: danh dau la deleted (soft delete)
 * 
 * VI DU:
 *   Danh sach ban dau: [1001, 1002, 1003, 1004]
 *   Xoa ID 1003: [1001, 1002, 1004]
 */
int deleteStudentById(struct Student students[], int *count, int id) {
    // BUOC 1: TIM KIEM SINH VIEN CO ID TUONG UNG
    printf("\n>>> BUOC 1: Tim kiem sinh vien co ID %d...\n", id);
    int foundIndex = -1;
    
    for (int i = 0; i < *count; i++) {
        if (students[i].id == id) {
            foundIndex = i;
            printf("    [OK] Tim thay sinh vien: %s (vi tri: %d)\n", 
                   students[i].name, i);
            break;
        }
    }
    
    if (foundIndex == -1) {
        printf("LOI: Khong tim thay sinh vien co ID %d!\n", id);
        printf("Danh sach hien chua co sinh vien nay\n");
        printf("Vui long kiem tra ID va thu lai\n");
        return 0;
    }
    
    // BUOC 2: XOA BANG CACH DICH CHUYEN PHAN TU
    printf("\n>>> BUOC 2: Dich chuyen phan tu va xoa...\n");
    struct Student deletedStudent = students[foundIndex];
    
    // Dich chuyen cac phan tu sau vi tri tim thay len tren 1 vi tri
    for (int i = foundIndex; i < *count - 1; i++) {
        students[i] = students[i + 1];
    }
    (*count)--;
    
    printf("    [OK] Da xoa sinh vien thanh cong!\n");
    
    // BUOC 3: HOAN THANH XOA
    printf("\n>>> BUOC 3: Thong tin sinh vien da xoa:\n");
    printf("    ID=%d, Ten=%s, Tuoi=%d, GPA=%.2f\n", 
           deletedStudent.id, deletedStudent.name, 
           deletedStudent.age, deletedStudent.gpa);
    printf("    Danh sach hien co %d sinh vien\n", *count);
    
    return 1;
}

// ============================================================================
// HAM SUA SINH VIEN THEO ID
// ============================================================================
/**
 * HAM: editStudentById
 * 
 * MUC DICH:
 *   Sua thong tin sinh vien theo ID
 * 
 * THAM SO:
 *   @param students    - Mang chua danh sach sinh vien
 *   @param count       - So luong sinh vien hien tai
 *   @param id          - ID cua sinh vien can sua
 *   @param updatedInfo - Con tro toi struct Student chua thong tin moi
 * 
 * KIEU TRA VE:
 *   @return int        - Tra ve 1 neu sua thanh cong, 0 neu that bai
 * 
 * XU LY CHI TIET:
 *   BUOC 1: Tim kiem sinh vien co ID tuong ung
 *   - Duyet qua tat ca sinh vien trong danh sach
 *   - Neu tim thay: ghi nho thong tin cu
 *   - Neu khong tim thay: in loi va tra ve 0
 *   
 *   BUOC 2: Cap nhat thong tin
 *   - Chi cap nhat: ten, tuoi, GPA (khong sua ID)
 *   - Luu lai thong tin cu de in thay doi
 *   - Copy thong tin moi vao record
 *   
 *   BUOC 3: Hoan thanh sua
 *   - In thong tin cu va thong tin moi de so sanh
 *   - Tra ve 1 (thanh cong)
 * 
 * KHAM KHAO:
 *   - Tang do phuc tap: O(n) vi phai tim sinh vien
 *   - An toan: Khong the thay doi ID (tranh duplicate)
 * 
 * VI DU:
 *   Sinh vien: ID=1001, Ten=Nguyen Van A, Tuoi=20, GPA=3.5
 *   Sua thanh: Ten=Nguyen Van B, Tuoi=21, GPA=3.8
 */
int editStudentById(struct Student students[], int count, int id, 
                    struct Student updatedInfo) {
    // BUOC 1: TIM KIEM SINH VIEN CO ID TUONG UNG
    printf("\n>>> BUOC 1: Tim kiem sinh vien co ID %d...\n", id);
    int foundIndex = -1;
    
    for (int i = 0; i < count; i++) {
        if (students[i].id == id) {
            foundIndex = i;
            printf("    [OK] Tim thay sinh vien: %s (vi tri: %d)\n", 
                   students[i].name, i);
            break;
        }
    }
    
    if (foundIndex == -1) {
        printf("LOI: Khong tim thay sinh vien co ID %d!\n", id);
        printf("Danh sach hien khong co sinh vien nay\n");
        printf("Vui long kiem tra ID va thu lai\n");
        return 0;
    }
    
    // BUOC 2: CAP NHAT THONG TIN
    printf("\n>>> BUOC 2: Cap nhat thong tin...\n");
    struct Student oldInfo = students[foundIndex];
    
    // Cap nhat: ten, tuoi, GPA (khong sua ID)
    strcpy(students[foundIndex].name, updatedInfo.name);
    students[foundIndex].age = updatedInfo.age;
    students[foundIndex].gpa = updatedInfo.gpa;
    
    printf("    [OK] Da sua sinh vien thanh cong!\n");
    
    // BUOC 3: HOAN THANH SUA
    printf("\n>>> BUOC 3: Thong tin thay doi:\n");
    printf("    TRUOC: ID=%d, Ten=%s, Tuoi=%d, GPA=%.2f\n", 
           oldInfo.id, oldInfo.name, oldInfo.age, oldInfo.gpa);
    printf("    SAU:   ID=%d, Ten=%s, Tuoi=%d, GPA=%.2f\n", 
           students[foundIndex].id, students[foundIndex].name, 
           students[foundIndex].age, students[foundIndex].gpa);
    
    return 1;
}

// ============================================================================
// CAC HAM TEST CASE
// ============================================================================

/**
 * TEST CASE 1: THEM SINH VIEN TRUNG ID
 * Kiem tra: Chuong trinh co tu choi them khi ID bi trung?
 */
void testCase1_AddDuplicateID() {
    printf("\n");
    printf("==============================================================\n");
    printf("  [TEST CASE 1] THEM SINH VIEN TRUNG ID\n");
    printf("==============================================================\n");
    printf("\nMuc dich: Kiem tra khi them sinh vien co ID da ton tai\n");
    
    struct Student students[10];
    int count = 2;
    
    // Khoi tao 2 sinh vien co san
    students[0].id = 1001;
    strcpy(students[0].name, "Nguyen Van A");
    students[0].age = 20;
    students[0].gpa = 3.9;
    
    students[1].id = 1002;
    strcpy(students[1].name, "Tran Thi B");
    students[1].age = 20;
    students[1].gpa = 3.7;
    
    printf("\n--- DANH SACH BAN DAU ---\n");
    printStudentTable(students, count);
    
    // Thu them sinh vien moi voi ID trung (1001)
    struct Student newStudent;
    newStudent.id = 1001;  // ID TRUNG VOI SINH VIEN DANG CO
    strcpy(newStudent.name, "Le Van C");
    newStudent.age = 21;
    newStudent.gpa = 3.5;
    
    printf("\n--- THU THEM SINH VIEN VOI ID TRUNG (1001) ---\n");
    int result = addStudent(students, &count, 10, newStudent);
    
    printf("\nKY VONG: Khong the them (tra ve 0)\n");
    printf("KET QUA: %s\n", result == 0 ? "PASS (Tiep nhan)" : "FAIL (Tu choi)");
    printf("\n--- DANH SACH SAU ---\n");
    printStudentTable(students, count);
}

/**
 * TEST CASE 2: THEM SINH VIEN MOI THANH CONG
 * Kiem tra: Co the them sinh vien khi ID khong trung?
 */
void testCase2_AddNewStudent() {
    printf("\n");
    printf("==============================================================\n");
    printf("  [TEST CASE 2] THEM SINH VIEN MOI THANH CONG\n");
    printf("==============================================================\n");
    printf("\nMuc dich: Kiem tra them sinh vien khi ID hop le\n");
    
    struct Student students[10];
    int count = 1;
    
    // Khoi tao 1 sinh vien co san
    students[0].id = 1001;
    strcpy(students[0].name, "Nguyen Van A");
    students[0].age = 20;
    students[0].gpa = 3.9;
    
    printf("\n--- DANH SACH BAN DAU ---\n");
    printStudentTable(students, count);
    
    // Them sinh vien moi voi ID khong trung
    struct Student newStudent;
    newStudent.id = 1002;  // ID KHONG TRUNG
    strcpy(newStudent.name, "Tran Thi B");
    newStudent.age = 20;
    newStudent.gpa = 3.7;
    
    printf("\n--- THU THEM SINH VIEN MOI VOI ID 1002 ---\n");
    int result = addStudent(students, &count, 10, newStudent);
    
    printf("\nKY VONG: Them thanh cong (tra ve 1)\n");
    printf("KET QUA: %s\n", result == 1 ? "PASS (Thanh cong)" : "FAIL (That bai)");
    printf("\n--- DANH SACH SAU ---\n");
    printStudentTable(students, count);
}

/**
 * TEST CASE 3: XOA SINH VIEN KHONG TON TAI
 * Kiem tra: Chuong trinh co xu ly dung khi xoa ID khong ton tai?
 */
void testCase3_DeleteNonexistent() {
    printf("\n");
    printf("==============================================================\n");
    printf("  [TEST CASE 3] XOA SINH VIEN KHONG TON TAI\n");
    printf("==============================================================\n");
    printf("\nMuc dich: Kiem tra khi xoa sinh vien co ID khong ton tai\n");
    
    struct Student students[10];
    int count = 2;
    
    // Khoi tao 2 sinh vien co san
    students[0].id = 1001;
    strcpy(students[0].name, "Nguyen Van A");
    students[0].age = 20;
    students[0].gpa = 3.9;
    
    students[1].id = 1002;
    strcpy(students[1].name, "Tran Thi B");
    students[1].age = 20;
    students[1].gpa = 3.7;
    
    printf("\n--- DANH SACH BAN DAU ---\n");
    printStudentTable(students, count);
    
    // Thu xoa sinh vien voi ID khong ton tai (9999)
    printf("\n--- THU XOA SINH VIEN VOI ID KHONG TON TAI (9999) ---\n");
    int result = deleteStudentById(students, &count, 9999);
    
    printf("\nKY VONG: Khong the xoa (tra ve 0)\n");
    printf("KET QUA: %s\n", result == 0 ? "PASS (Tu choi)" : "FAIL (Xoa bi sai)");
    printf("\n--- DANH SACH SAU ---\n");
    printStudentTable(students, count);
}

/**
 * TEST CASE 4: XOA SINH VIEN TON TAI
 * Kiem tra: Co the xoa sinh vien khi ID ton tai?
 */
void testCase4_DeleteExistingStudent() {
    printf("\n");
    printf("==============================================================\n");
    printf("  [TEST CASE 4] XOA SINH VIEN TON TAI\n");
    printf("==============================================================\n");
    printf("\nMuc dich: Kiem tra xoa sinh vien khi ID ton tai\n");
    
    struct Student students[10];
    int count = 3;
    
    // Khoi tao 3 sinh vien
    students[0].id = 1001;
    strcpy(students[0].name, "Nguyen Van A");
    students[0].age = 20;
    students[0].gpa = 3.9;
    
    students[1].id = 1002;
    strcpy(students[1].name, "Tran Thi B");
    students[1].age = 20;
    students[1].gpa = 3.7;
    
    students[2].id = 1003;
    strcpy(students[2].name, "Le Van C");
    students[2].age = 21;
    students[2].gpa = 3.5;
    
    printf("\n--- DANH SACH BAN DAU ---\n");
    printStudentTable(students, count);
    
    // Xoa sinh vien voi ID = 1002
    printf("\n--- THU XOA SINH VIEN VOI ID 1002 (TRaN THI B) ---\n");
    int result = deleteStudentById(students, &count, 1002);
    
    printf("\nKY VONG: Xoa thanh cong (tra ve 1), so luong giam 1\n");
    printf("KET QUA: %s\n", result == 1 ? "PASS (Thanh cong)" : "FAIL (That bai)");
    printf("\n--- DANH SACH SAU XOA ---\n");
    printStudentTable(students, count);
}

/**
 * TEST CASE 5: SUA SINH VIEN TON TAI
 * Kiem tra: Co the sua thong tin sinh vien khi ID ton tai?
 */
void testCase5_EditExistingStudent() {
    printf("\n");
    printf("==============================================================\n");
    printf("  [TEST CASE 5] SUA SINH VIEN TON TAI\n");
    printf("==============================================================\n");
    printf("\nMuc dich: Kiem tra sua thong tin sinh vien khi ID ton tai\n");
    
    struct Student students[10];
    int count = 2;
    
    // Khoi tao 2 sinh vien
    students[0].id = 1001;
    strcpy(students[0].name, "Nguyen Van A");
    students[0].age = 20;
    students[0].gpa = 3.5;
    
    students[1].id = 1002;
    strcpy(students[1].name, "Tran Thi B");
    students[1].age = 20;
    students[1].gpa = 3.7;
    
    printf("\n--- DANH SACH BAN DAU ---\n");
    printStudentTable(students, count);
    
    // Sua sinh vien voi ID = 1001
    printf("\n--- THU SUA SINH VIEN VOI ID 1001 ---\n");
    printf("Thay doi: Ten, Tuoi va GPA\n");
    struct Student updatedInfo;
    strcpy(updatedInfo.name, "Nguyen Van A (Update)");
    updatedInfo.age = 21;
    updatedInfo.gpa = 3.9;
    
    int result = editStudentById(students, count, 1001, updatedInfo);
    
    printf("\nKY VONG: Sua thanh cong (tra ve 1)\n");
    printf("KET QUA: %s\n", result == 1 ? "PASS (Thanh cong)" : "FAIL (That bai)");
    printf("\n--- DANH SACH SAU SUA ---\n");
    printStudentTable(students, count);
}

/**
 * TEST CASE 6: SUA SINH VIEN KHONG TON TAI
 * Kiem tra: Chuong trinh co xu ly dung khi sua ID khong ton tai?
 */
void testCase6_EditNonexistent() {
    printf("\n");
    printf("==============================================================\n");
    printf("  [TEST CASE 6] SUA SINH VIEN KHONG TON TAI\n");
    printf("==============================================================\n");
    printf("\nMuc dich: Kiem tra khi sua sinh vien co ID khong ton tai\n");
    
    struct Student students[10];
    int count = 2;
    
    // Khoi tao 2 sinh vien
    students[0].id = 1001;
    strcpy(students[0].name, "Nguyen Van A");
    students[0].age = 20;
    students[0].gpa = 3.5;
    
    students[1].id = 1002;
    strcpy(students[1].name, "Tran Thi B");
    students[1].age = 20;
    students[1].gpa = 3.7;
    
    printf("\n--- DANH SACH BAN DAU ---\n");
    printStudentTable(students, count);
    
    // Thu sua sinh vien voi ID khong ton tai (9999)
    printf("\n--- THU SUA SINH VIEN VOI ID KHONG TON TAI (9999) ---\n");
    struct Student updatedInfo;
    strcpy(updatedInfo.name, "Test");
    updatedInfo.age = 25;
    updatedInfo.gpa = 3.0;
    
    int result = editStudentById(students, count, 9999, updatedInfo);
    
    printf("\nKY VONG: Khong the sua (tra ve 0)\n");
    printf("KET QUA: %s\n", result == 0 ? "PASS (Tu choi)" : "FAIL (Sua bi sai)");
    printf("\n--- DANH SACH SAU ---\n");
    printStudentTable(students, count);
}

/**
 * TEST CASE 7: DEMO VOI DU LIEU CU THE (INTERACTIVE)
 * Input: Them ID 4 (Dung, 22, 6.5), Xoa ID 2, Sua ID 1
 * Output: Danh sach co 1 An (updated), 3 Chi, 4 Dung
 */
void testCase7_InteractiveDemo() {
    printf("\n");
    printf("==============================================================\n");
    printf("  [TEST CASE 7] DEMO VOI DU LIEU CU THE\n");
    printf("==============================================================\n");
    printf("\nMuc dich: Demo them, xoa va sua voi du lieu thuc te\n");
    printf("Input: Them ID 4, Xoa ID 2, Sua ID 1\n");
    printf("Expected Output: Danh sach co 1 An (updated), 3 Chi, 4 Dung\n");
    
    struct Student students[10];
    int count = 3;
    
    // Khoi tao 3 sinh vien ban dau: 1 An, 2 Binh, 3 Chi
    students[0].id = 1;
    strcpy(students[0].name, "An");
    students[0].age = 20;
    students[0].gpa = 8.0;
    
    students[1].id = 2;
    strcpy(students[1].name, "Binh");
    students[1].age = 21;
    students[1].gpa = 7.5;
    
    students[2].id = 3;
    strcpy(students[2].name, "Chi");
    students[2].age = 19;
    students[2].gpa = 9.0;
    
    printf("\n--- DANH SACH BAN DAU (3 SINH VIEN) ---\n");
    printStudentTable(students, count);
    printf("Tong GPA trung binh: %.2f\n", calculateAverageGPA(students, count));
    
    // STEP 1: Them sinh vien moi
    printf("\n");
    printf("BUOC 1: THEM SINH VIEN MOI\n");
    printf("------- Input: ID 4, Ten Dung, Tuoi 22, GPA 6.5 -------\n");
    struct Student newStudent;
    newStudent.id = 4;
    strcpy(newStudent.name, "Dung");
    newStudent.age = 22;
    newStudent.gpa = 6.5;
    
    int addResult = addStudent(students, &count, 10, newStudent);
    printf("Ket qua: %s\n", addResult == 1 ? "Thanh cong" : "That bai");
    
    printf("\n--- DANH SACH SAU KHI THEM (4 SINH VIEN) ---\n");
    printStudentTable(students, count);
    printf("Tong GPA trung binh: %.2f\n", calculateAverageGPA(students, count));
    
    // STEP 2: Xoa sinh vien
    printf("\n");
    printf("BUOC 2: XOA SINH VIEN\n");
    printf("------- Input: Xoa ID 2 (Binh) -------\n");
    int deleteResult = deleteStudentById(students, &count, 2);
    printf("Ket qua: %s\n", deleteResult == 1 ? "Thanh cong" : "That bai");
    
    printf("\n--- DANH SACH SAU KHI XOA (3 SINH VIEN) ---\n");
    printStudentTable(students, count);
    printf("Tong GPA trung binh: %.2f\n", calculateAverageGPA(students, count));
    
    // Kiem tra ket qua
    printf("\n--- KIEM TRA KET QUA ---\n");
    int isCorrect = (count == 3 && 
                     students[0].id == 1 && 
                     students[1].id == 3 && 
                     students[2].id == 4);
    
    printf("Expected: 3 sinh vien voi ID [1, 3, 4]\n");
    printf("Actual: %d sinh vien voi ID [", count);
    for (int i = 0; i < count; i++) {
        printf("%d", students[i].id);
        if (i < count - 1) printf(", ");
    }
    printf("]\n");
    printf("KET QUA: %s\n", isCorrect ? "PASS" : "FAIL");
}

// ============================================================================
// CHUONG TRINH CHINH
// ============================================================================
int main() {
    struct Student students[100];
    int count = 2;
    int choice, id, age;
    float gpa;
    char name[50];
    
    // Du lieu ban dau
    students[0].id = 1001;
    strcpy(students[0].name, "An");
    students[0].age = 20;
    students[0].gpa = 3.5;
    
    students[1].id = 1002;
    strcpy(students[1].name, "Binh");
    students[1].age = 21;
    students[1].gpa = 3.8;
    
    while (1) {
        printf("\n");
        printf("===================================================================\n");
        printf("        CHUONG TRINH QUAN LY SINH VIEN\n");
        printf("===================================================================\n");
        printf("1. Them sinh vien\n");
        printf("2. Xoa sinh vien\n");
        printf("3. Sua sinh vien\n");
        printf("4. Xem danh sach\n");
        printf("5. Thoat\n");
        printf("===================================================================\n");
        printf("Chon chuc nang (1-5): ");
        scanf("%d", &choice);
        
        if (choice == 1) {
            printf("\n--- THEM SINH VIEN ---\n");
            printf("Nhap ID: ");
            scanf("%d", &id);
            printf("Nhap ten: ");
            scanf("%s", name);
            printf("Nhap tuoi: ");
            scanf("%d", &age);
            printf("Nhap GPA: ");
            scanf("%f", &gpa);
            
            struct Student newStudent;
            newStudent.id = id;
            strcpy(newStudent.name, name);
            newStudent.age = age;
            newStudent.gpa = gpa;
            
            if (addStudent(students, &count, 100, newStudent)) {
                printf("Them thanh cong!\n");
                printStudentTable(students, count);
            }
        }
        else if (choice == 2) {
            printf("\n--- XOA SINH VIEN ---\n");
            printf("Nhap ID can xoa: ");
            scanf("%d", &id);
            
            if (deleteStudentById(students, &count, id)) {
                printf("Xoa thanh cong!\n");
                printStudentTable(students, count);
            }
        }
        else if (choice == 3) {
            printf("\n--- SUA SINH VIEN ---\n");
            printf("Nhap ID can sua: ");
            scanf("%d", &id);
            
            struct Student updated;
            updated.id = id;
            printf("Nhap ten moi: ");
            scanf("%s", updated.name);
            printf("Nhap tuoi moi: ");
            scanf("%d", &updated.age);
            printf("Nhap GPA moi: ");
            scanf("%f", &updated.gpa);
            
            editStudentById(students, count, id, updated);
            printStudentTable(students, count);
        }
        else if (choice == 4) {
            printf("\n--- DANH SACH SINH VIEN ---\n");
            printStudentTable(students, count);
        }
        else if (choice == 5) {
            printf("\nTam biet!\n");
            break;
        }
        else {
            printf("Lua chon khong hop le!\n");
        }
    }
    
    return 0;
}
