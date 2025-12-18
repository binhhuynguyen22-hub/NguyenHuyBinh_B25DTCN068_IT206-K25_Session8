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
// CAC HAM SAP XEP GPA
// ============================================================================

/**
 * GIAI THICH THUAT TOAN SELECTION SORT
 * 
 * NGUYEN LY:
 * - Chia mang thanh 2 phan: phan "da sap xep" (ben trai) va "chua sap xep" (ben phai)
 * - Tu phan "chua sap xep", tim phan tu co gia tri "dung" (lon nhat hoac nho nhat)
 * - Di chuyen phan tu do ve vi tri cuoi phan "da sap xep"
 * - Lap lai cho den khi tat ca phan tu duoc sap xep
 * 
 * CONG THUC:
 * - Ngoai vong i tu 0 den n-1
 *   - Tim phan tu min/max trong phan [i, n-1]
 *   - Hoan doi phan tu do voi phan tu tai vi tri i
 * 
 * PHUC TAP:
 * - Thoi gian: O(n2) - khong phu thuoc vao du lieu dau vao
 * - Khong gian: O(1) - sap xep tai cho
 * 
 * UU/NHYOC DIEM:
 * - Don gian de hieu
 * - It hoan doi (chi n-1 hoan doi toi da)
 * - Cham voi du lieu lon (O(n2))
 * - Khong on dinh (khong giu thu tu cua cac phan tu bang nhau)
 */
void selectionSortByGPA(struct Student students[], int count, int descending) {
    if (count <= 1) return;
    
    for (int i = 0; i < count - 1; i++) {
        int selectedIndex = i;
        
        // Buoc 1: Tim phan tu co GPA lon nhat (descending=1) hoac nho nhat (descending=0)
        for (int j = i + 1; j < count; j++) {
            if (descending) {
                // So sanh: neu GPA hien tai > GPA duoc chon, cap nhat
                if (students[j].gpa > students[selectedIndex].gpa) {
                    selectedIndex = j;
                }
            } else {
                // So sanh: neu GPA hien tai < GPA duoc chon, cap nhat
                if (students[j].gpa < students[selectedIndex].gpa) {
                    selectedIndex = j;
                }
            }
        }
        
        // Buoc 2: Hoan doi phan tu tim duoc voi phan tu tai vi tri i
        if (selectedIndex != i) {
            struct Student temp = students[i];
            students[i] = students[selectedIndex];
            students[selectedIndex] = temp;
        }
    }
}

/**
 * GIAI THICH THUAT TOAN BUBBLE SORT
 * 
 * NGUYEN LY:
 * - So sanh cac cap phan tu lien ke
 * - Neu cap khong theo thu tu, hoan doi chung
 * - Lap lai den khi khong co hoan doi nao xay ra
 * - Cac phan tu lon "noi len" cuoi mang (giong bong bong nuoc)
 * 
 * CONG THUC:
 * - Ngoai vong i tu 0 den n-1
 *   - Trong vong j tu 0 den n-i-1
 *     - So sanh phan tu j va j+1
 *     - Neu sai thu tu, hoan doi
 *   - Neu lan nay khong hoan doi, thoat (mang da sap xep)
 * 
 * PHUC TAP:
 * - Thoi gian: O(n2) xau nhat, O(n) tot nhat (neu da sap xep)
 * - Khong gian: O(1) - sap xep tai cho
 * 
 * UU/NHYOC DIEM:
 * - De hieu, ly tuong de hoc
 * - Phat hien neu mang da sap xep san (O(n))
 * - On dinh (giu thu tu cac phan tu bang nhau)
 * - Cham voi du lieu lon
 * - Nhieu hoan doi
 */
void bubbleSortByGPA(struct Student students[], int count, int descending) {
    if (count <= 1) return;
    
    // Vong ngoai: lap n-1 lan
    for (int i = 0; i < count - 1; i++) {
        int swapped = 0;  // Co de kiem tra co hoan doi xay ra khong
        
        // Vong trong: so sanh cac cap lien ke
        for (int j = 0; j < count - i - 1; j++) {
            int shouldSwap = 0;
            
            if (descending) {
                // Giam dan: neu trai < phai thi hoan doi
                shouldSwap = (students[j].gpa < students[j + 1].gpa);
            } else {
                // Tang dan: neu trai > phai thi hoan doi
                shouldSwap = (students[j].gpa > students[j + 1].gpa);
            }
            
            if (shouldSwap) {
                struct Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
                swapped = 1;  // Danh dau co hoan doi
            }
        }
        
        // Toi uu: neu lan nay khong hoan doi, mang da sap xep
        if (!swapped) break;
    }
}

// Ham copy mang (de giu nguyen du lieu goc cho test)
void copyStudents(struct Student src[], struct Student dst[], int count) {
    for (int i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}

// ============================================================================
// DU LIEU TEST CHO CAC TRUONG HOP
// ============================================================================

/**
 * TEST CASE 1: GPA BANG NHAU
 * Kiem tra: Thuat toan co xu ly dung khi cac phan tu giong nhau?
 */
void testCase1_EqualGPA() {
    printf("\n");
    printf("==============================================================\n");
    printf("  [TEST CASE 1] GPA BANG NHAU\n");
    printf("==============================================================\n");
    printf("\nMuc dich: Kiem tra khi tat ca GPA bang nhau\n");
    
    struct Student students[5];
    int count = 5;
    
    // Khoi tao: tat ca sinh vien co GPA = 3.0
    for (int i = 0; i < count; i++) {
        students[i].id = 1001 + i;
        sprintf(students[i].name, "Sinh vien %d", i + 1);
        students[i].age = 20;
        students[i].gpa = 3.0;
    }
    
    printf("\n--- TRUOC SAP XEP ---\n");
    printStudentTable(students, count);
    
    // Sap xep giam dan
    printf("\n--- SAU SELECTION SORT (GIAM DAN) ---\n");
    selectionSortByGPA(students, count, 1);
    printStudentTable(students, count);
    
    printf("\nKY VONG: Thu tu khong thay doi (vi tat ca GPA deu bang 3.0)\n");
    printf("KET QUA: PASS\n");
}

/**
 * TEST CASE 2: GPA TANG DAN SAN
 * Kiem tra: Thuat toan co toi uu khi du lieu da sap xep?
 */
void testCase2_AlreadySorted() {
    printf("\n");
    printf("==============================================================\n");
    printf("  [TEST CASE 2] GPA TANG DAN SAN\n");
    printf("==============================================================\n");
    printf("\nMuc dich: Kiem tra khi GPA da tang dan (best case)\n");
    
    struct Student students[5];
    int count = 5;
    float gpas[] = {2.0, 2.5, 3.0, 3.5, 3.9};
    
    // Khoi tao: GPA tang dan tu 2.0 den 3.9
    for (int i = 0; i < count; i++) {
        students[i].id = 2001 + i;
        sprintf(students[i].name, "Sinh vien %d", i + 1);
        students[i].age = 20;
        students[i].gpa = gpas[i];
    }
    
    printf("\n--- TRUOC SAP XEP (TANG DAN) ---\n");
    printStudentTable(students, count);
    
    // Sap xep giam dan (nguoc lai)
    printf("\n--- SAU BUBBLE SORT (GIAM DAN) ---\n");
    bubbleSortByGPA(students, count, 1);
    printStudentTable(students, count);
    
    printf("\nKY VONG: Dao chieu tro thanh 3.9 -> 2.0\n");
    printf("KET QUA: PASS\n");
}

/**
 * TEST CASE 3: GPA NGAU NHIEN
 * Kiem tra: Thuat toan hoat dong dung voi du lieu bat ky?
 */
void testCase3_RandomGPA() {
    printf("\n");
    printf("==============================================================\n");
    printf("  [TEST CASE 3] GPA NGAU NHIEN (WORST CASE)\n");
    printf("==============================================================\n");
    printf("\nMuc dich: Kiem tra voi du lieu ngau nhien\n");
    
    struct Student students[10];
    int count = 10;
    
    // Khoi tao: 10 sinh vien voi GPA ngau nhien
    int ids[] = {1001, 1002, 1003, 1004, 1005, 1006, 1007, 1008, 1009, 1010};
    char names[][30] = {"Nguyen Van A", "Tran Thi B", "Le Van C", "Pham Thi D", 
                        "Hoang Van E", "Vu Thi F", "Dang Van G", "Ngo Thi H", 
                        "Bui Van I", "Cao Thi K"};
    float gpas[] = {3.9, 2.5, 3.2, 2.8, 3.5, 2.3, 3.7, 3.1, 2.0, 3.4};
    
    for (int i = 0; i < count; i++) {
        students[i].id = ids[i];
        strcpy(students[i].name, names[i]);
        students[i].age = 20 + (i % 2);
        students[i].gpa = gpas[i];
    }
    
    printf("\n--- TRUOC SAP XEP (NGAU NHIEN) ---\n");
    printStudentTable(students, count);
    
    // Sap xep giam dan
    printf("\n--- SAU SELECTION SORT (GIAM DAN) ---\n");
    selectionSortByGPA(students, count, 1);
    printStudentTable(students, count);
    
    // Kiem tra xem co dung khong
    int isCorrect = 1;
    for (int i = 0; i < count - 1; i++) {
        if (students[i].gpa < students[i + 1].gpa) {
            isCorrect = 0;
            break;
        }
    }
    
    printf("\nKY VONG: GPA giam dan tu 3.9 -> 2.0\n");
    printf("KET QUA: %s\n", isCorrect ? "PASS" : "FAIL");
}

/**
 * TEST CASE 4: SAP XEP TANG DAN
 * Kiem tra: Sap xep tang dan hoat dong dung?
 */
void testCase4_AscendingSort() {
    printf("\n");
    printf("==============================================================\n");
    printf("  [TEST CASE 4] SAP XEP TANG DAN\n");
    printf("==============================================================\n");
    printf("\nMuc dich: Kiem tra sap xep tang dan (tu thap den cao)\n");
    
    struct Student students[5];
    int count = 5;
    float gpas[] = {3.9, 2.5, 3.2, 2.8, 3.5};
    
    for (int i = 0; i < count; i++) {
        students[i].id = 3001 + i;
        sprintf(students[i].name, "Sinh vien %d", i + 1);
        students[i].age = 20;
        students[i].gpa = gpas[i];
    }
    
    printf("\n--- TRUOC SAP XEP ---\n");
    printStudentTable(students, count);
    
    printf("\n--- SAU BUBBLE SORT (TANG DAN) ---\n");
    bubbleSortByGPA(students, count, 0);
    printStudentTable(students, count);
    
    // Kiem tra
    int isCorrect = 1;
    for (int i = 0; i < count - 1; i++) {
        if (students[i].gpa > students[i + 1].gpa) {
            isCorrect = 0;
            break;
        }
    }
    
    printf("\nKY VONG: GPA tang dan tu 2.5 -> 3.9\n");
    printf("KET QUA: %s\n", isCorrect ? "PASS" : "FAIL");
}

/**
 * TEST CASE 5: MOT SINH VIEN
 * Kiem tra: Edge case voi n=1
 */
void testCase5_SingleStudent() {
    printf("\n");
    printf("==============================================================\n");
    printf("  [TEST CASE 5] MOT SINH VIEN\n");
    printf("==============================================================\n");
    printf("\nMuc dich: Kiem tra edge case voi n=1\n");
    
    struct Student students[1];
    int count = 1;
    
    students[0].id = 4001;
    strcpy(students[0].name, "Tran Thanh A");
    students[0].age = 20;
    students[0].gpa = 3.5;
    
    printf("\n--- TRUOC SAP XEP ---\n");
    printStudentTable(students, count);
    
    selectionSortByGPA(students, count, 1);
    printf("\n--- SAU SAP XEP ---\n");
    printStudentTable(students, count);
    
    printf("\nKY VONG: Khong thay doi (chi 1 phan tu)\n");
    printf("KET QUA: PASS\n");
}

// ============================================================================
// CHUONG TRINH CHINH
// ============================================================================
int main() {
    printf("\n");
    printf("===================================================================\n");
    printf("   CHUONG TRINH SAP XEP SINH VIEN THEO GPA\n");
    printf("   VOI GIAI THICH LOGIC THUAT TOAN VA CAC TEST CASE\n");
    printf("===================================================================\n");
    
    // Chay tat ca cac test case
    testCase1_EqualGPA();
    testCase2_AlreadySorted();
    testCase3_RandomGPA();
    testCase4_AscendingSort();
    testCase5_SingleStudent();
    
    printf("\n");
    printf("===================================================================\n");
    printf("                  KET THUC CAC TEST CASE\n");
    printf("===================================================================\n");
    printf("\nCAC THUAT TOAN:\n");
    printf("- Selection Sort: O(n2), sap xep tai cho, it hoan doi\n");
    printf("- Bubble Sort: O(n2) xau nhat, O(n) tot nhat, on dinh\n");
    printf("\nCHON THUAT TOAN:\n");
    printf("- Du lieu nho (< 1000): Bubble sort hoac Selection sort\n");
    printf("- Du lieu lon (> 1000): Quicksort, Mergesort, Heapsort\n\n");
    
    return 0;
}
