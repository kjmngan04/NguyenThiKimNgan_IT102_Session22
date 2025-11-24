#include <stdio.h>
#include <string.h>

struct Date {
    int ngay;
    int thang;
    int nam;
};

struct SinhVien {
    char maSV[20];
    char hoTen[50];
    struct Date ngaySinh;
    char diaChi[100];
    char dienThoai[20];
};

void nhapSinhVien(struct SinhVien *sv) {
    getchar(); // Xóa b? nh? d?m

    printf("\nNhap ma sinh vien: ");
    fgets(sv->maSV, sizeof(sv->maSV), stdin);
    sv->maSV[strcspn(sv->maSV, "\n")] = '\0';

    printf("Nhap ho va ten: ");
    fgets(sv->hoTen, sizeof(sv->hoTen), stdin);
    sv->hoTen[strcspn(sv->hoTen, "\n")] = '\0';

    printf("Nhap ngay sinh (ngay thang nam): ");
    scanf("%d %d %d", &sv->ngaySinh.ngay, &sv->ngaySinh.thang, &sv->ngaySinh.nam);
    getchar();

    printf("Nhap dia chi: ");
    fgets(sv->diaChi, sizeof(sv->diaChi), stdin);
    sv->diaChi[strcspn(sv->diaChi, "\n")] = '\0';

    printf("Nhap dien thoai: ");
    fgets(sv->dienThoai, sizeof(sv->dienThoai), stdin);
    sv->dienThoai[strcspn(sv->dienThoai, "\n")] = '\0';
}

void hienThiSinhVien(struct SinhVien sv) {
    printf("\nMa SV     : %s", sv.maSV);
    printf("\nHo Ten    : %s", sv.hoTen);
    printf("\nNgay sinh : %02d/%02d/%04d", sv.ngaySinh.ngay, sv.ngaySinh.thang, sv.ngaySinh.nam);
    printf("\nDia chi   : %s", sv.diaChi);
    printf("\nDien thoai: %s\n", sv.dienThoai);
}

int timTheoMa(struct SinhVien ds[], int n, char maSV[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(ds[i].maSV, maSV) == 0) {
            return i; 
        }
    }
    return -1;
}

void xoaSinhVien(struct SinhVien ds[], int *n, int index) {
    for (int i = index; i < *n - 1; i++) {
        ds[i] = ds[i + 1];
    }
    (*n)--;
}

int main() {
    struct SinhVien ds[100];
    int n = 0; 
    int choice;

    do {
        printf("\n===== MENU QUAN LY SINH VIEN =====");
        printf("\n1. Them sinh vien");
        printf("\n2. Hien thi danh sach sinh vien");
        printf("\n3. Tim kiem theo ma sinh vien");
        printf("\n4. Xoa sinh vien theo ma");
        printf("\n5. Thoat");
        printf("\n==================================");
        printf("\nNhap lua chon: ");
        scanf("%d", &choice);

        if (choice == 1) {
            // thêm sinh viên
            printf("\n--- Them sinh vien ---\n");
            nhapSinhVien(&ds[n]);
            n++;
        }

        else if (choice == 2) {
            // hi?n th? toàn b?
            printf("\n===== DANH SACH SINH VIEN =====\n");
            for (int i = 0; i < n; i++) {
                printf("\nSinh vien thu %d:\n", i + 1);
                hienThiSinhVien(ds[i]);
            }
        }

        else if (choice == 3) {
            // tìm theo mã
            getchar(); 
            char ma[20];
            printf("\nNhap ma sinh vien can tim: ");
            fgets(ma, sizeof(ma), stdin);
            ma[strcspn(ma, "\n")] = '\0';

            int index = timTheoMa(ds, n, ma);
            if (index != -1) {
                printf("\n--- Thong tin sinh vien ---\n");
                hienThiSinhVien(ds[index]);
            } else {
                printf("\nKhong tim thay sinh vien!\n");
            }
        }

        else if (choice == 4) {
            // xóa theo mã
            getchar();
            char ma[20];
            printf("\nNhap ma sinh vien can xoa: ");
            fgets(ma, sizeof(ma), stdin);
            ma[strcspn(ma, "\n")] = '\0';

            int index = timTheoMa(ds, n, ma);
            if (index != -1) {
                xoaSinhVien(ds, &n, index);
                printf("\nDa xoa thanh cong!\n");
            } else {
                printf("\nKhong tim thay sinh vien!\n");
            }
        }

        else if (choice == 5) {
            printf("\nThoat chuong trinh...\n");
        }

        else {
            printf("\nLua chon khong hop le! Moi nhap lai.\n");
        }

    } while (choice != 5);

    return 0;
}

