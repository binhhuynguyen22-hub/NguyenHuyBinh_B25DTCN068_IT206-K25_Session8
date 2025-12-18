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
        printf("Canh bao: Danh sach sinh vien rong!\n");
        return 0.0;
    }
    
    float total = 0.0;
    for (int i = 0; i < count; i++) {
        total += students[i].gpa;
    }
    
    return total / count;
}

// ============================================================================
// HAM DOC DU LIEU TU FILE
// ============================================================================
/**
 * Doc du lieu sinh vien tu file theo ten file do nguoi dung nhap
 * 
 * BUOC XU LY CHI TIET:
 * 
 * BUOC 1: MO FILE
 * - Dung fopen(filename, "r") de mo file o che do doc
 * - Neu fopen tra ve NULL: file khong ton tai hoac khong co quyen doc
 * - In thong bao loi va tro ve 0
 * - Neu thành cong: in thong bao thanh cong
 * 
 * BUOC 2: DOC SO LUONG SINH VIEN
 * - Su dung fscanf(file, "%d", &count) de doc so luong tu dong dau
 * - Neu fscanf khong doc duoc: du lieu file sai format
 * - Kiem tra kha nang su dung feof(file) va ferror(file)
 * 
 * BUOC 3: KIEM TRA SO LUONG HOP LE
 * - Kiem tra count > 0 va count <= max_size
 * - Neu khong hop le: in thong bao loi va dong file
 * - Neu hop le: tien hanh doc du lieu chi tiet
 * 
 * BUOC 4: DOC DU LIEU TUNG SINH VIEN
 * - Lap qua count lan, moi lan doc 1 sinh vien
 * - Dung fscanf(file, "%d %s %d %f", id, name, age, gpa)
 * - Kiem tra neu fscanf tra ve < 4: du lieu chua day du
 * - Luu sinh vien vao mang
 * - In thong bao tien trinh doc
 * 
 * BUOC 5: DONG FILE VA GIAI PHONG TAI NGUYEN
 * - Dung fclose(file) de dong file
 * - Giai phong buffer
 * - Kiem tra fclose co tra ve 0 hay khong (0 = thanh cong)
 * 
 * BUOC 6: TRA VE KET QUA
 * - Tra ve so luong sinh vien da doc thanh cong
 * - Neu loi: tra ve so luong da doc duoc truoc do
 */
int readStudentsFromFile(const char *filename, struct Student students[], int max_size) {
    // ========== BUOC 1: MO FILE ==========
    printf("\n>>> BUOC 1: Mo file '%s'...\n", filename);
    FILE *file = fopen(filename, "r");
    
    // Kiem tra neu mo file that bai
    if (file == NULL) {
        printf("LOI: Khong the mo file '%s'!\n", filename);
        printf("Vui long kiem tra:\n");
        printf("  - Ten file co chinh xac khong?\n");
        printf("  - File co ton tai trong thu muc hien tai khong?\n");
        printf("  - Co quyen doc file khong?\n");
        return 0;
    }
    printf("    [OK] Mo file thanh cong!\n");
    
    // ========== BUOC 2: DOC SO LUONG SINH VIEN ==========
    printf("\n>>> BUOC 2: Doc so luong sinh vien...\n");
    int count;
    if (fscanf(file, "%d", &count) != 1) {
        printf("LOI: Khong the doc so luong sinh vien tu file!\n");
        printf("Kiem tra dong dau tien cua file co phai la so khong?\n");
        fclose(file);
        return 0;
    }
    printf("    [OK] So luong sinh vien: %d\n", count);
    
    // ========== BUOC 3: KIEM TRA SO LUONG HOP LE ==========
    printf("\n>>> BUOC 3: Kiem tra so luong hop le...\n");
    if (count <= 0 || count > max_size) {
        printf("LOI: So luong sinh vien khong hop le!\n");
        printf("Yeu cau: 0 < count <= %d\n", max_size);
        printf("Nhan duoc: %d\n", count);
        fclose(file);
        return 0;
    }
    printf("    [OK] So luong hop le (trong khoang 1 den %d)!\n", max_size);
    
    // ========== BUOC 4: DOC DU LIEU SINH VIEN ==========
    printf("\n>>> BUOC 4: Doc du lieu sinh vien tu file...\n");
    for (int i = 0; i < count; i++) {
        // Doc: id, name, age, gpa cho moi sinh vien
        int result = fscanf(file, "%d %s %d %f", 
                           &students[i].id, 
                           students[i].name, 
                           &students[i].age, 
                           &students[i].gpa);
        
        // Kiem tra neu doc that bai
        if (result != 4) {
            printf("LOI: Khong the doc day du du lieu cho sinh vien thu %d\n", i + 1);
            printf("Du lieu can: ID, TEN, TUOI, GPA (4 truong)\n");
            fclose(file);
            return i;  // Tra ve so sinh vien da doc duoc
        }
        
        printf("    [OK] Doc sinh vien %d: ID=%d, Ten=%s, Tuoi=%d, GPA=%.2f\n", 
               i + 1, students[i].id, students[i].name, students[i].age, students[i].gpa);
    }
    
    // ========== BUOC 5: DONG FILE ==========
    printf("\n>>> BUOC 5: Dong file...\n");
    if (fclose(file) != 0) {
        printf("LOI: Khong the dong file!\n");
        return 0;
    }
    printf("    [OK] Dong file thanh cong!\n");
    
    // ========== BUOC 6: TRA VE KET QUA ==========
    printf("\n>>> BUOC 6: Ket qua: Doc thanh cong %d sinh vien\n", count);
    return count;
}

// ============================================================================
// HAM HIEN THI THONG TIN TU FILE
// ============================================================================
/**
 * Ham tich hop: doc file va hien thi thong tin
 * - Goi ham readStudentsFromFile() de doc du lieu
 * - In danh sach sinh vien
 * - Tinh va in GPA trung binh
 */
void displayClassFromFile(const char *filename) {
    struct Student students[100];
    int count;
    
    printf("\n");
    printf("=================================================================\n");
    printf("       DOC DU LIEU TU FILE: %s\n", filename);
    printf("=================================================================\n");
    
    // Doc du lieu tu file
    count = readStudentsFromFile(filename, students, 100);
    
    if (count == 0) {
        printf("\nKhong the doc du lieu tu file!\n");
        return;
    }
    
    // Hien thi danh sach
    printf("\n");
    printf("--- DANH SACH SINH VIEN ---\n");
    printStudentTable(students, count);
    
    // Tinh va hien thi GPA trung binh
    float avgGPA = calculateAverageGPA(students, count);
    printf("\n*** GPA TRUNG BINH: %.2f ***\n", avgGPA);
    
    printf("\n=================================================================\n\n");
}

// ============================================================================
// CHUONG TRINH CHINH
// ============================================================================
int main() {
    char filename[100];
    int choice;
    
    printf("\n");
    printf("=====================================================================\n");
    printf("   CHUONG TRINH DOC DU LIEU SINH VIEN TU NHIEU FILE\n");
    printf("=====================================================================\n");
    printf("\nDu lieu co san: classA.txt, classB.txt, classC.txt\n");
    printf("Moi file chua du lieu sinh vien cua mot lop\n");
    printf("Format: SO_LUONG_SV, va tung dong: ID TEN TUOI GPA\n");
    
    while (1) {
        printf("\n");
        printf("========== MENU ==========\n");
        printf("1. Doc du lieu tu classA.txt (Lop A)\n");
        printf("2. Doc du lieu tu classB.txt (Lop B)\n");
        printf("3. Doc du lieu tu classC.txt (Lop C)\n");
        printf("4. Nhap ten file tuy y\n");
        printf("5. Thoat\n");
        printf("\nNhap lua chon (1-5): ");
        scanf("%d", &choice);
        getchar();  // Xoa ky tu newline
        
        switch (choice) {
            case 1:
                displayClassFromFile("classA.txt");
                break;
            
            case 2:
                displayClassFromFile("classB.txt");
                break;
            
            case 3:
                displayClassFromFile("classC.txt");
                break;
            
            case 4:
                printf("\nNhap ten file: ");
                fgets(filename, sizeof(filename), stdin);
                // Xoa ky tu newline o cuoi
                int len = strlen(filename);
                if (len > 0 && filename[len - 1] == '\n') {
                    filename[len - 1] = '\0';
                }
                displayClassFromFile(filename);
                break;
            
            case 5:
                printf("\nCam on da su dung chuong trinh. Tam biet!\n");
                return 0;
            
            default:
                printf("\nLua chon khong hop le! Vui long nhap lai (1-5).\n");
        }
    }
    
    return 0;
}
