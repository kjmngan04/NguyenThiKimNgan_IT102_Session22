
#include <stdio.h>
#include <string.h>

struct Date {
    int ngay;
    int thang;
    int nam;
};

struct DonHang {
    char maDH[20];
    char tenKH[50];
    struct Date ngayDat;
    float tongTien;
    char trangThai[20]; // "Ðang x? lý", "Ðã giao", "H?y"
};

void nhapDonHang(struct DonHang *dh) {
    getchar(); // clear buffer

    printf("\nNhap ma don hang: ");
    fgets(dh->maDH, sizeof(dh->maDH), stdin);
    dh->maDH[strcspn(dh->maDH, "\n")] = '\0';

    printf("Nhap ten khach hang: ");
    fgets(dh->tenKH, sizeof(dh->tenKH), stdin);
    dh->tenKH[strcspn(dh->tenKH, "\n")] = '\0';

    printf("Nhap ngay dat hang (ngay thang nam): ");
    scanf("%d %d %d", &dh->ngayDat.ngay, &dh->ngayDat.thang, &dh->ngayDat.nam);

    printf("Nhap tong tien: ");
    scanf("%f", &dh->tongTien);
    getchar();

    printf("Nhap trang thai (Dang xu ly / Da giao / Huy): ");
    fgets(dh->trangThai, sizeof(dh->trangThai), stdin);
    dh->trangThai[strcspn(dh->trangThai, "\n")] = '\0';
}

void hienThiDonHang(struct DonHang dh) {
    printf("\nMa DH       : %s", dh.maDH);
    printf("\nTen KH      : %s", dh.tenKH);
    printf("\nNgay dat    : %02d/%02d/%04d", dh.ngayDat.ngay, dh.ngayDat.thang, dh.ngayDat.nam);
    printf("\nTong tien   : %.2f", dh.tongTien);
    printf("\nTrang thai  : %s\n", dh.trangThai);
}

int timTheoMa(struct DonHang ds[], int n, char maDH[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(ds[i].maDH, maDH) == 0)
            return i;
    }
    return -1;
}

void capNhatTrangThai(struct DonHang *dh) {
    printf("\nNhap trang thai moi (Dang xu ly / Da giao / Huy): ");
    getchar();
    fgets(dh->trangThai, sizeof(dh->trangThai), stdin);
    dh->trangThai[strcspn(dh->trangThai, "\n")] = '\0';

    printf("\nCap nhat thanh cong!\n");
}

void xoaDonHang(struct DonHang ds[], int *n, int index) {
    for (int i = index; i < *n - 1; i++) {
        ds[i] = ds[i + 1];
    }
    (*n)--;
}

void sapXepTheoTongTien(struct DonHang ds[], int n, int tangDan) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            int dk = tangDan ? (ds[i].tongTien > ds[j].tongTien)
                             : (ds[i].tongTien < ds[j].tongTien);
            if (dk) {
                struct DonHang temp = ds[i];
                ds[i] = ds[j];
                ds[j] = temp;
            }
        }
    }
}

int main() {
    struct DonHang ds[100];
    int n = 0;
    int choice;

    do {
        printf("\n===== MENU QUAN LY DON HANG =====");
        printf("\n1. Nhap thong tin don hang");
        printf("\n2. Hien thi danh sach don hang");
        printf("\n3. Cap nhat trang thai don hang");
        printf("\n4. Xoa don hang theo ma");
        printf("\n5. Sap xep don hang theo tong tien");
        printf("\n6. Tim kiem don hang theo ma");
        printf("\n7. Thoat");
        printf("\n==================================");
        printf("\nNhap lua chon: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("\n--- Nhap don hang moi ---\n");
            nhapDonHang(&ds[n]);
            n++;
        }

        else if (choice == 2) {
            printf("\n===== DANH SACH DON HANG =====\n");
            for (int i = 0; i < n; i++) {
                printf("\nDon hang %d:\n", i + 1);
                hienThiDonHang(ds[i]);
            }
        }

        else if (choice == 3) {
            getchar();
            char ma[20];
            printf("\nNhap ma don hang can cap nhat: ");
            fgets(ma, sizeof(ma), stdin);
            ma[strcspn(ma, "\n")] = '\0';

            int index = timTheoMa(ds, n, ma);
            if (index != -1) {
                capNhatTrangThai(&ds[index]);
            } else {
                printf("\nKhong tim thay don hang!\n");
            }
        }

        else if (choice == 4) {
            getchar();
            char ma[20];
            printf("\nNhap ma don hang can xoa: ");
            fgets(ma, sizeof(ma), stdin);
            ma[strcspn(ma, "\n")] = '\0';

            int index = timTheoMa(ds, n, ma);
            if (index != -1) {
                xoaDonHang(ds, &n, index);
                printf("\nXoa thanh cong!\n");
            } else {
                printf("\nKhong tim thay don hang!\n");
            }
        }

        else if (choice == 5) {
            int opt;
            printf("\n1. Sap xep tang dan");
            printf("\n2. Sap xep giam dan");
            printf("\nNhap lua chon: ");
            scanf("%d", &opt);

            sapXepTheoTongTien(ds, n, opt == 1);
            printf("\nSap xep thanh cong!\n");
        }

        else if (choice == 6) {
            getchar();
            char ma[20];
            printf("\nNhap ma don hang can tim: ");
            fgets(ma, sizeof(ma), stdin);
            ma[strcspn(ma, "\n")] = '\0';

            int index = timTheoMa(ds, n, ma);
            if (index != -1) {
                hienThiDonHang(ds[index]);
            } else {
                printf("\nKhong tim thay don hang!\n");
            }
        }

        else if (choice == 7) {
            printf("\nThoat chuong trinh...\n");
        }

        else {
            printf("\nLua chon khong hop le!\n");
        }

    } while (choice != 7);

    return 0;
}

