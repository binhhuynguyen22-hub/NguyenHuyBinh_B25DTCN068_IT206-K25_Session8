#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/*
================================================================================
CHUONG TRINH QUAN LY SINH VIEN - B10.C
================================================================================
LUONG CHAY CHUONG TRINH:

1. KHOI TAO DU LIEU:
   - Khoi tao mang 10 sinh vien voi du lieu ban dau
   - count = 10 (so luong sinh vien hien tai)
   - max_size = 100 (so luong toi da co the chua)

2. MENU CHINH (While loop):
   - Hien thi 7 chuc nang cho nguoi dung
   - Nhap lua chon (1-7)
   - Thuc hien chuc nang tuong ung:
     * Chuc nang 1: Xem danh sach sinh vien (O(n))
     * Chuc nang 2: Them sinh vien moi (O(n) - kiem tra ID trung)
     * Chuc nang 3: Xoa sinh vien (O(n) - tim va dich chuyen)
     * Chuc nang 4: Sua sinh vien (O(n) - tim va cap nhat)
     * Chuc nang 5: Tinh GPA trung binh (O(n) - cong toan bo GPA)
     * Chuc nang 6: Sap xep theo GPA (O(n^2) - bubble sort)
     * Chuc nang 7: Thoat chuong trinh (break)

3. SAU KHI THUC HIEN:
   - Hien thi ket qua (thanh cong/that bai)
   - Tro ve menu chinh (tiep tuc vong lap)
   - Cho den khi nguoi dung chon 7 (thoat)

================================================================================
DO PHUC TAP:
- Xem/Tim: O(n)
- Them: O(n) - kiem tra trung ID
- Xoa: O(n) - dich chuyen phan tu
- Sua: O(n) - tim va cap nhat
- GPA TB: O(n) - tinh tong
- Sap xep: O(n^2) - bubble sort

================================================================================
DU LIEU TEST: 10 sinh vien giả lập
ID: 1001-1010 | Tuoi: 20-25 | GPA: 2.5-3.9
================================================================================
*/

struct Student {
    int id;
    char name[50];
    int age;
    float gpa;
};

// ============================================================================
// HAM 1: IN BANG THONG TIN SINH VIEN
// ============================================================================
// Muc dich: Hien thi danh sach sinh vien duoi dang bang
// Tham so:
//   - students[]: mang chua thong tin sinh vien
//   - count: so luong sinh vien hien tai
// Do phuc tap: O(n) - duyet toan bo danh sach
// Chi chu:
//   - Neu danh sach rong (count = 0), thong bao "Danh sach rong"
//   - In tieu de cot va duong phan cach
//   - In tung dong du lieu
//   - Hien thi tong so sinh vien
void printStudentTable(struct Student students[], int count) {
    if (count == 0) {
        printf("\n!!! DANH SACH RONG !!!\n");
        return;
    }
    
    printf("\n");
    printf("+------+----------------------------+-------+-------+\n");
    printf("| ID   | Ten                        | Tuoi  | GPA   |\n");
    printf("+------+----------------------------+-------+-------+\n");
    
    for (int i = 0; i < count; i++) {
        printf("| %04d | %-26s | %5d | %5.2f |\n",
            students[i].id,
            students[i].name,
            students[i].age,
            students[i].gpa);
    }
    
    printf("+------+----------------------------+-------+-------+\n");
    printf("Tong cong: %d sinh vien\n", count);
}

// ============================================================================
// HAM 2: THEM SINH VIEN MOI
// ============================================================================
// Muc dich: Them sinh vien vao mang voi kiem tra ID trung va day mang
// Tham so:
//   - students[]: mang chua thong tin sinh vien
//   - count: con tro tro den so luong sinh vien
//   - max_size: so luong toi da
//   - newStudent: thong tin sinh vien moi
// Tra ve: 1 neu them thanh cong, 0 neu that bai
// Do phuc tap: O(n) - kiem tra toan bo ID trong danh sach
// BUOC XU LY:
//   BUOC 1: Kiem tra mang co day khong (count >= max_size)
//   BUOC 2: Tim kiem xem ID co ton tai khong (duyet toan bo)
//   BUOC 3: Neu khong trung va mang chua day, them vao cuoi va tang count
int addStudent(struct Student students[], int *count, int max_size, struct Student newStudent) {
    // BUOC 1: Kiem tra mang co day
    if (*count >= max_size) {
        printf("LỖI: Mang day, khong the them!\n");
        return 0;
    }
    
    // BUOC 2: Kiem tra ID trung
    for (int i = 0; i < *count; i++) {
        if (students[i].id == newStudent.id) {
            printf("LỖI: ID %d da ton tai trong danh sach!\n", newStudent.id);
            return 0;
        }
    }
    
    // BUOC 3: Them sinh vien vao cuoi mang
    students[*count] = newStudent;
    (*count)++;
    printf("Thanh cong: Them sinh vien ID %d - %s\n", newStudent.id, newStudent.name);
    return 1;
}

// ============================================================================
// HAM 3: XOA SINH VIEN THEO ID
// ============================================================================
// Muc dich: Xoa sinh vien khoi mang theo ID voi dich chuyen phan tu
// Tham so:
//   - students[]: mang chua thong tin sinh vien
//   - count: con tro tro den so luong sinh vien
//   - id: ID sinh vien can xoa
// Tra ve: 1 neu xoa thanh cong, 0 neu that bai
// Do phuc tap: O(n) - dich chuyen phan tu
// BUOC XU LY:
//   BUOC 1: Tim kiem sinh vien theo ID (duyet toan bo)
//   BUOC 2: Neu tim thay, dich chuyen cac phan tu phia sau len
//   BUOC 3: Giam count va tra ve thanh cong
int deleteStudentById(struct Student students[], int *count, int id) {
    // BUOC 1: Tim kiem sinh vien theo ID
    int index = -1;
    for (int i = 0; i < *count; i++) {
        if (students[i].id == id) {
            index = i;
            break;
        }
    }
    
    // Neu khong tim thay
    if (index == -1) {
        printf("LỖI: Khong tim thay sinh vien ID %d!\n", id);
        return 0;
    }
    
    // BUOC 2: Dich chuyen phan tu
    for (int i = index; i < *count - 1; i++) {
        students[i] = students[i + 1];
    }
    
    // BUOC 3: Giam count
    (*count)--;
    printf("Thanh cong: Xoa sinh vien ID %d\n", id);
    return 1;
}

// ============================================================================
// HAM 4: SUA THONG TIN SINH VIEN
// ============================================================================
// Muc dich: Cap nhat thong tin sinh vien (ten, tuoi, GPA) theo ID
// Tham so:
//   - students[]: mang chua thong tin sinh vien
//   - count: so luong sinh vien
//   - id: ID sinh vien can sua
//   - updatedInfo: thong tin cap nhat (khong doi ID)
// Tra ve: 1 neu sua thanh cong, 0 neu that bai
// Do phuc tap: O(n) - tim sinh vien
// BUOC XU LY:
//   BUOC 1: Tim kiem sinh vien theo ID
//   BUOC 2: Luu thong tin cu (truoc sua)
//   BUOC 3: Cap nhat thong tin (ten, tuoi, GPA)
//   BUOC 4: In bang so sanh truoc/sau sua
int editStudentById(struct Student students[], int count, int id, struct Student updatedInfo) {
    // BUOC 1: Tim kiem sinh vien theo ID
    int index = -1;
    for (int i = 0; i < count; i++) {
        if (students[i].id == id) {
            index = i;
            break;
        }
    }
    
    // Neu khong tim thay
    if (index == -1) {
        printf("LỖI: Khong tim thay sinh vien ID %d!\n", id);
        return 0;
    }
    
    // BUOC 2: Luu thong tin cu
    struct Student oldStudent = students[index];
    
    // BUOC 3: Cap nhat thong tin (ID khong doi)
    strcpy(students[index].name, updatedInfo.name);
    students[index].age = updatedInfo.age;
    students[index].gpa = updatedInfo.gpa;
    
    // BUOC 4: In bang so sanh
    printf("\nThang tin cap nhat:\n");
    printf("+----------+----------------------------+-------+-------+\n");
    printf("| Thuoc   | Ten                        | Tuoi  | GPA   |\n");
    printf("+----------+----------------------------+-------+-------+\n");
    printf("| Truoc   | %-26s | %5d | %5.2f |\n",
        oldStudent.name, oldStudent.age, oldStudent.gpa);
    printf("| Sau     | %-26s | %5d | %5.2f |\n",
        students[index].name, students[index].age, students[index].gpa);
    printf("+----------+----------------------------+-------+-------+\n");
    
    return 1;
}

// ============================================================================
// HAM 5: TINH GPA TRUNG BINH
// ============================================================================
// Muc dich: Tinh diem GPA trung binh cua tat ca sinh vien
// Tham so:
//   - students[]: mang chua thong tin sinh vien
//   - count: so luong sinh vien
// Tra ve: gia tri GPA trung binh
// Do phuc tap: O(n) - tinh tong tat ca GPA
// CHI CHU:
//   - Neu danh sach rong, tra ve 0.0
//   - Cong toan bo GPA, chia cho count
float calculateAverageGPA(struct Student students[], int count) {
    if (count == 0) return 0.0;
    
    float sum = 0.0;
    for (int i = 0; i < count; i++) {
        sum += students[i].gpa;
    }
    return sum / count;
}

// ============================================================================
// HAM 6: SAP XEP THEO GPA (BUBBLE SORT)
// ============================================================================
// Muc dich: Sap xep sinh vien theo GPA tang dan bang bubble sort
// Tham so:
//   - students[]: mang chua thong tin sinh vien
//   - count: so luong sinh vien
// Do phuc tap: O(n^2) trong truong hop xau, O(n) trong truong hop tot
// TIEN TRINH:
//   - Duyet tuan tu so lan = count-1
//   - Moi lan duyet: so sanh 2 phan tu lien ke
//   - Neu GPA nguoi hien tai > GPA nguoi tiep theo: hoan doi
//   - Sau moi duyet, phan tu lon nhat ve cuoi
//   - Lap tuc cho den khi khong con hoan doi (toi uu bang flag)
void bubbleSortByGPA(struct Student students[], int count) {
    for (int i = 0; i < count - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < count - i - 1; j++) {
            if (students[j].gpa > students[j + 1].gpa) {
                // Hoan doi
                struct Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
                swapped = 1;
            }
        }
        if (!swapped) break;  // Toi uu: dung som neu da sap xep
    }
    printf("Da sap xep theo GPA tang dan (Bubble Sort)\n");
}

// ============================================================================
// HAM 7: MENU CHINH
// ============================================================================
// Muc dich: Hien thi menu va xu ly lua chon cua nguoi dung
// Tham so: Khong co
// Do phuc tap: Phu thuoc vao lua chon
// LUONG MENU:
//   1. Xem danh sach sinh vien
//   2. Them sinh vien moi
//   3. Xoa sinh vien
//   4. Sua thong tin sinh vien
//   5. Tinh GPA trung binh
//   6. Sap xep theo GPA
//   7. Thoat chuong trinh
void displayMenu() {
    printf("\n");
    printf("================================================================\n");
    printf("       CHUONG TRINH QUAN LY SINH VIEN - MENU CHINH\n");
    printf("================================================================\n");
    printf("1. Xem danh sach sinh vien\n");
    printf("2. Them sinh vien moi\n");
    printf("3. Xoa sinh vien\n");
    printf("4. Sua thong tin sinh vien\n");
    printf("5. Tinh GPA trung binh\n");
    printf("6. Sap xep theo GPA\n");
    printf("7. Thoat chuong trinh\n");
    printf("================================================================\n");
    printf("Chon chuc nang (1-7): ");
}

// ============================================================================
// HAM CHINH - MAIN
// ============================================================================
// Muc dich: Khoi tao du lieu va dieu khien vong lap menu
// CONG VIEC:
//   1. Khoi tao 10 sinh vien test
//   2. Vong lap chinh: Hien thi menu, nhan lua chon, thuc hien chuc nang
//   3. Lap lai tro ve menu cho den khi chon thoat
int main() {
    struct Student students[100];
    int count = 10;
    int max_size = 100;
    
    // ========================================================================
    // BUOC 1: KHOI TAO 10 SINH VIEN GIA LAP CHO TEST
    // ========================================================================
    // DU LIEU: ID (1001-1010), Ten, Tuoi (20-25), GPA (2.5-3.9)
    
    students[0].id = 1001; strcpy(students[0].name, "Nguyen An"); students[0].age = 20; students[0].gpa = 3.5;
    students[1].id = 1002; strcpy(students[1].name, "Tran Binh"); students[1].age = 21; students[1].gpa = 3.8;
    students[2].id = 1003; strcpy(students[2].name, "Le Chi"); students[2].age = 20; students[2].gpa = 3.2;
    students[3].id = 1004; strcpy(students[3].name, "Pham Dung"); students[3].age = 22; students[3].gpa = 2.9;
    students[4].id = 1005; strcpy(students[4].name, "Hoang Lan"); students[4].age = 21; students[4].gpa = 3.7;
    students[5].id = 1006; strcpy(students[5].name, "Vu Minh"); students[5].age = 23; students[5].gpa = 3.1;
    students[6].id = 1007; strcpy(students[6].name, "Dinh Nam"); students[6].age = 22; students[6].gpa = 3.6;
    students[7].id = 1008; strcpy(students[7].name, "Bui Oanh"); students[7].age = 20; students[7].gpa = 2.8;
    students[8].id = 1009; strcpy(students[8].name, "Dang Phu"); students[8].age = 21; students[8].gpa = 3.4;
    students[9].id = 1010; strcpy(students[9].name, "Ngo Thanh"); students[9].age = 24; students[9].gpa = 3.9;
    
    printf("\n");
    printf("================================================================\n");
    printf("   KHOI DONG CHUONG TRINH QUAN LY SINH VIEN B10.C\n");
    printf("   Du lieu test: 10 sinh vien co san (ID 1001-1010)\n");
    printf("================================================================\n");
    
    // ========================================================================
    // BUOC 2: VONG LAP MENU CHINH
    // ========================================================================
    // Lap tuc cho den khi chon thoat (chuc nang 7)
    
    int choice;
    
    while (1) {
        displayMenu();
        scanf("%d", &choice);
        
        // Xu ly lua chon
        if (choice == 1) {
            // ===== CHUC NANG 1: XEM DANH SACH =====
            // Do phuc tap: O(n)
            // Chi tiet: In bang voi ID, Ten, Tuoi, GPA
            printf("\n===== DANH SACH SINH VIEN =====\n");
            printStudentTable(students, count);
        }
        
        else if (choice == 2) {
            // ===== CHUC NANG 2: THEM SINH VIEN =====
            // Do phuc tap: O(n) - kiem tra ID trung
            // Chi tiet: Kiem tra ID trung va mang day
            printf("\n===== THEM SINH VIEN MOI =====\n");
            
            int id, age;
            float gpa;
            char name[50];
            
            printf("Nhap ID: ");
            scanf("%d", &id);
            printf("Nhap ten (khong co dau cach): ");
            scanf("%s", name);
            printf("Nhap tuoi: ");
            scanf("%d", &age);
            printf("Nhap GPA: ");
            scanf("%f", &gpa);
            
            struct Student newStudent;
            newStudent.id = id;
            newStudent.age = age;
            newStudent.gpa = gpa;
            strcpy(newStudent.name, name);
            
            addStudent(students, &count, max_size, newStudent);
            printStudentTable(students, count);
        }
        
        else if (choice == 3) {
            // ===== CHUC NANG 3: XOA SINH VIEN =====
            // Do phuc tap: O(n) - tim va dich chuyen
            // Chi tiet: Dich chuyen cac phan tu phia sau len
            printf("\n===== XOA SINH VIEN =====\n");
            
            int id;
            printf("Nhap ID sinh vien can xoa: ");
            scanf("%d", &id);
            
            deleteStudentById(students, &count, id);
            printStudentTable(students, count);
        }
        
        else if (choice == 4) {
            // ===== CHUC NANG 4: SUA SINH VIEN =====
            // Do phuc tap: O(n) - tim sinh vien
            // Chi tiet: Cap nhat ten, tuoi, GPA (khong doi ID)
            printf("\n===== SUA THONG TIN SINH VIEN =====\n");
            
            int id, age;
            float gpa;
            char name[50];
            
            printf("Nhap ID sinh vien can sua: ");
            scanf("%d", &id);
            printf("Nhap ten moi (khong co dau cach): ");
            scanf("%s", name);
            printf("Nhap tuoi moi: ");
            scanf("%d", &age);
            printf("Nhap GPA moi: ");
            scanf("%f", &gpa);
            
            struct Student updated;
            updated.id = id;
            updated.age = age;
            updated.gpa = gpa;
            strcpy(updated.name, name);
            
            editStudentById(students, count, id, updated);
            printStudentTable(students, count);
        }
        
        else if (choice == 5) {
            // ===== CHUC NANG 5: TINH GPA TRUNG BINH =====
            // Do phuc tap: O(n)
            // Chi tiet: Cong toan bo GPA va chia cho so luong
            printf("\n===== THONG KE GPA =====\n");
            
            float avgGPA = calculateAverageGPA(students, count);
            printf("GPA trung binh cua tat ca sinh vien: %.2f\n", avgGPA);
            
            printf("\nChi tiet tung sinh vien:\n");
            for (int i = 0; i < count; i++) {
                printf("  %04d - %s: %.2f (Chenh: %+.2f)\n",
                    students[i].id,
                    students[i].name,
                    students[i].gpa,
                    students[i].gpa - avgGPA);
            }
        }
        
        else if (choice == 6) {
            // ===== CHUC NANG 6: SAP XEP THEO GPA =====
            // Do phuc tap: O(n^2) worst case, O(n) best case
            // Chi tiet: Bubble sort, hoan doi neu GPA lon hon
            printf("\n===== SAP XEP THEO GPA =====\n");
            
            bubbleSortByGPA(students, count);
            printf("\n(Sap xep tang dan - GPA thap nhat -> cao nhat)\n");
            printStudentTable(students, count);
        }
        
        else if (choice == 7) {
            // ===== CHUC NANG 7: THOAT =====
            // Thoat chuong trinh voi thong bao
            printf("\n================================================================\n");
            printf("            Cam on da su dung chuong trinh!\n");
            printf("            Tam biet!\n");
            printf("================================================================\n");
            break;
        }
        
        else {
            // Lua chon khong hop le
            printf("\n!!! LUA CHON KHONG HOP LE (1-7) !!!\n");
        }
    }
    
    return 0;
}

/*
================================================================================
GIẢI THÍCH CHI TIẾT LUỒNG CHẠY CHƯƠNG TRÌNH
================================================================================

GIAI DOAN 1: KHOI TONG (0-2 giay)
-----------
1. main() bat dau chay
2. Khai bao mang students[100] va cac bien: count, max_size
3. Khoi tao 10 sinh vien test vao mang:
   - students[0]: ID=1001, name="Nguyen An", age=20, gpa=3.5
   - students[1]: ID=1002, name="Tran Binh", age=21, gpa=3.8
   - ... (toi 10 sinh vien)
4. In thong bao khoi dong chuong trinh
5. Chuyen toi GIAI DOAN 2

GIAI DOAN 2: VONG LAP MENU (Tro lai sau moi tac vu)
----------
Lap tuc cho den khi chon thoat:

A) Hien thi MENU CHINH:
   - In 7 tuy chon (Xem, Them, Xoa, Sua, GPA, Sap xep, Thoat)
   - Nhap lua chon tu ban phim

B) XU LY LUA CHON:

   CHOICE 1 - XEM DANH SACH (O(n)):
   ┌─ Goi printStudentTable(students, count)
   ├─ In bang tieu de
   ├─ Duyet i = 0 den count-1:
   │  └─ In dong i: ID | Ten | Tuoi | GPA
   ├─ In duong phan cach cuoi
   └─ Tro ve menu (A)

   CHOICE 2 - THEM SINH VIEN (O(n)):
   ┌─ Nhap ID, ten, tuoi, GPA tu ban phim
   ├─ Goi addStudent(students, &count, max_size, newStudent)
   │  ├─ Kiem tra: count >= max_size? -> ERROR neu day
   │  ├─ Duyet i = 0 den count-1:
   │  │  └─ students[i].id == ID nhap vao? -> ERROR neu trung
   │  └─ Them vao students[count], count++, SUCCESS
   ├─ In ket qua thanh cong/that bai
   ├─ Hien thi danh sach moi
   └─ Tro ve menu (A)

   CHOICE 3 - XOA SINH VIEN (O(n)):
   ┌─ Nhap ID can xoa
   ├─ Goi deleteStudentById(students, &count, id)
   │  ├─ Duyet i = 0 den count-1:
   │  │  └─ Tim i: students[i].id == id? -> luu index
   │  ├─ Neu khong tim thay -> ERROR
   │  ├─ Neu tim thay:
   │  │  ├─ Duyet j = index den count-2:
   │  │  │  └─ students[j] = students[j+1] (dich chuyen)
   │  │  └─ count--, SUCCESS
   │  └─ In ket qua
   ├─ Hien thi danh sach moi
   └─ Tro ve menu (A)

   CHOICE 4 - SUA SINH VIEN (O(n)):
   ┌─ Nhap ID, ten moi, tuoi moi, GPA moi
   ├─ Goi editStudentById(students, count, id, updated)
   │  ├─ Duyet i = 0 den count-1:
   │  │  └─ Tim i: students[i].id == id? -> luu index
   │  ├─ Neu khong tim thay -> ERROR
   │  ├─ Neu tim thay:
   │  │  ├─ Luu thong tin cu: oldStudent = students[index]
   │  │  ├─ Cap nhat: name, age, gpa (ID khong doi)
   │  │  ├─ In bang so sanh TRUOC va SAU sua
   │  │  └─ SUCCESS
   │  └─ Return 1
   ├─ Hien thi danh sach moi
   └─ Tro ve menu (A)

   CHOICE 5 - TINH GPA TRUNG BINH (O(n)):
   ┌─ Goi calculateAverageGPA(students, count)
   │  ├─ sum = 0
   │  ├─ Duyet i = 0 den count-1:
   │  │  └─ sum += students[i].gpa
   │  └─ Return sum / count
   ├─ In GPA trung binh
   ├─ Duyet tung sinh vien:
   │  └─ In: ID - Ten: GPA (Chenh so voi TB)
   └─ Tro ve menu (A)

   CHOICE 6 - SAP XEP THEO GPA (O(n^2)):
   ┌─ Goi bubbleSortByGPA(students, count)
   │  ├─ Duyet i = 0 den count-2:
   │  │  ├─ swapped = 0
   │  │  ├─ Duyet j = 0 den count-i-2:
   │  │  │  ├─ Neu students[j].gpa > students[j+1].gpa:
   │  │  │  │  ├─ Hoan doi: temp, students[j], students[j+1]
   │  │  │  │  └─ swapped = 1
   │  │  │  └─ j++
   │  │  ├─ Neu swapped == 0: break (da sap xep)
   │  │  └─ i++
   │  └─ In thong bao sap xep xong
   ├─ Hien thi danh sach da sap xep
   └─ Tro ve menu (A)

   CHOICE 7 - THOAT:
   ┌─ In thong bao thoat
   ├─ break (thoat vong while)
   └─ return 0 (ket thuc chuong trinh)

   CHOICE KHAC:
   ┌─ In thong bao lua chon khong hop le
   └─ Tro ve menu (A)

GIAI DOAN 3: KET THUC
----------
1. break khoi vong while (choice == 7)
2. return 0 khoi main()
3. Chuong trinh ket thuc, tra lai control cho he dieu hanh

================================================================================
CÂU HỎI THƯỜNG GẶP:
================================================================================

Q: So sanh voi b9.c khac gi?
A: b9.c chi co cac ham va test case
   b10.c them menu INTERACTIVE - nguoi dung nhap du lieu tu ban phim

Q: 10 sinh vien test o dau?
A: Khoi tao san trong main() bang cau lenh: students[i] = {...}
   Khong can doc tu file

Q: Tai sao co flag "swapped" trong bubble sort?
A: Toi uu: Neu trong mot vong lap, khong co hoan doi
   -> danh sach da sap xep, dung som khong can lap them

Q: Do phuc tap O(n) la gi?
A: Thoi gian chay TUYEN TINH theo so phan tu (n)
   VD: 100 phan tu -> 100 phep tinh

================================================================================
*/
