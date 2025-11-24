#include <stdio.h>
#include <string.h>

#define MAX 100

struct Contact {
    char name[50];
    char phoneNumber[15];
    char email[50];
};

/* Hàm ph?: loai bo ky tu newline ('\n') do fgets d? l?i */
void strip_newline(char *s) {
    s[strcspn(s, "\n")] = '\0';
}

/* Thêm liên h? m?i */
void addContact(struct Contact contacts[], int *count) {
    if (*count >= MAX) {
        printf("\nDanh sach da day!\n");
        return;
    }

    printf("\n--- Nhap thông tin liên he ---\n");
    printf("Tên: ");
    fgets(contacts[*count].name, sizeof(contacts[*count].name), stdin);
    strip_newline(contacts[*count].name);

    printf("So dien thoai: ");
    fgets(contacts[*count].phoneNumber, sizeof(contacts[*count].phoneNumber), stdin);
    strip_newline(contacts[*count].phoneNumber);

    printf("Email: ");
    fgets(contacts[*count].email, sizeof(contacts[*count].email), stdin);
    strip_newline(contacts[*count].email);

    (*count)++;
    printf("\nThem lien he thanh cong!\n");
}

/* Hi?n th? t?t c? liên h? */
void showContacts(struct Contact contacts[], int count) {
    if (count == 0) {
        printf("\nKhong co lien he nao!\n");
        return;
    }

    printf("\n--- Danh sach lien he ---\n");
    for (int i = 0; i < count; i++) {
        printf("\nLien he %d:\n", i + 1);
        printf("Ten: %s\n", contacts[i].name);
        printf("So dien thoai: %s\n", contacts[i].phoneNumber);
        printf("Email: %s\n", contacts[i].email);
    }
}

/* Tìm ki?m theo tên (so kh?p chính xác) */
void searchByName(struct Contact contacts[], int count) {
    char searchName[50];
    printf("\nNh?p tên c?n tìm: ");
    fgets(searchName, sizeof(searchName), stdin);
    strip_newline(searchName);

    int found = 0;
    printf("\n--- Ket qua tìm kiem ---\n");
    for (int i = 0; i < count; i++) {
        if (strcmp(contacts[i].name, searchName) == 0) {
            printf("\nLien he %d:\n", i + 1);
            printf("Tên: %s\n", contacts[i].name);
            printf("SÐT: %s\n", contacts[i].phoneNumber);
            printf("Email: %s\n", contacts[i].email);
            found = 1;
        }
    }

    if (!found)
        printf("Không tìm th?y liên h?!\n");
}

/* Xóa liên h? theo tên (xóa l?n xu?t hi?n d?u tiên kh?p tên) */
void deleteByName(struct Contact contacts[], int *count) {
    char deleteName[50];
    printf("\nNh?p tên liên h? c?n xóa: ");
    fgets(deleteName, sizeof(deleteName), stdin);
    strip_newline(deleteName);

    int pos = -1;
    for (int i = 0; i < *count; i++) {
        if (strcmp(contacts[i].name, deleteName) == 0) {
            pos = i;
            break;
        }
    }

    if (pos == -1) {
        printf("\nKhông tìm thay liên he da xóa!\n");
        return;
    }

    /* D?ch trái các ph?n t? sau v? trí pos */
    for (int i = pos; i < *count - 1; i++) {
        contacts[i] = contacts[i + 1];
    }

    (*count)--;
    printf("\nXóa liên he thành công!\n");
}

int main() {
    struct Contact contacts[MAX];
    int count = 0;
    int choice;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Thêm liên he moi\n");
        printf("2. Hien thi tat ca lien he\n");
        printf("3. Tìm kiem theo ten\n");
        printf("4. Xóa liên he theo tên\n");
        printf("5. Thoát\n");
        printf("Chon chuc nang: ");

        if (scanf("%d", &choice) != 1) {
            /* N?u nh?p không ph?i s?, b? qua dòng nh?p và l?p l?i */
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) { }
            choice = 0;
            continue;
        }

        /* Xóa ph?n còn l?i c?a dòng (khi dùng fgets sau scanf) */
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) { }

        switch (choice) {
            case 1:
                addContact(contacts, &count);
                break;
            case 2:
                showContacts(contacts, count);
                break;
            case 3:
                searchByName(contacts, count);
                break;
            case 4:
                deleteByName(contacts, &count);
                break;
            case 5:
                printf("\nThoát chuong trình!\n");
                break;
            default:
                printf("\nL?a ch?n không h?p l?!\n");
        }

    } while (choice != 5);

    return 0;
}

