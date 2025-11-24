#include<stdio.h>
#include<string.h>

struct Students {
    char name[50];
    int age;
    float grade;
};

int main() {
    struct Students students[100];
    int count = 0;
    int choice;

    do {
        printf("\n*************** MENU ***************");
        printf("\n1. Nhap thong tin hoc sinh");
        printf("\n2. Hien thi thong tin hoc sinh");
        printf("\n3. Tinh diem trung binh tat ca hoc sinh");
        printf("\n4. Thoat");
        printf("\nVui long chon: ");
        scanf("%d", &choice);
        getchar(); // clear buffer

        switch (choice) {

            case 1: {
                printf("\nTen: ");
                fgets(students[count].name, sizeof(students[count].name), stdin);

                printf("Tuoi: ");
                scanf("%d", &students[count].age);

                printf("Diem trung binh: ");
                scanf("%f", &students[count].grade);
                getchar(); // clear buffer

                count++;
                break;
            }

            case 2: {
                if (count == 0) {
                    printf("\nChua co du lieu!");
                } else {
                    for (int i = 0; i < count; i++) {
                        printf("\nHoc sinh thu %d", i + 1);
                        printf("\nTen: %s", students[i].name);
                        printf("Tuoi: %d\n", students[i].age);
                        printf("Diem trung binh: %.2f\n", students[i].grade);
                    }
                }
                break;
            }

            case 3: {
                if (count == 0) {
                    printf("\nKhong hop le!");
                } else {
                    float sum = 0;
                    for (int i = 0; i < count; i++) {
                        sum += students[i].grade;
                    }
                    printf("\nDiem trung binh tat ca hoc sinh: %.2f\n", sum / count);
                }
                break;
            }

            case 4:
                printf("\nThoat chuong trinh...\n");
                break;

            default:
                printf("\nLua chon khong hop le!");
        }

    } while (choice != 4);

    return 0;
}

