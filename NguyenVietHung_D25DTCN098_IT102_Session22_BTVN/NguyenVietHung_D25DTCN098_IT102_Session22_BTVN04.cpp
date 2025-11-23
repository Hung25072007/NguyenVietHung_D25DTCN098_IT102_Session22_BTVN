#include <stdio.h>
#include <string.h>

struct Date {
    int day, month, year;
};

struct Order {
    char orderCode[50];
    char customerName[100];
    struct Date orderDate;
    float totalMoney;
    char status[20]; 
};

void inputOrder(struct Order orderList[], int *size) {
    int n;
    printf("Nhap so luong don hang muon them: ");
    scanf("%d", &n);
    getchar();

    for (int i = 0; i < n; i++) {
        printf("\n*******Don hang %d*********\n", *size + 1);

        printf("Ma don hang: ");
        fgets(orderList[*size].orderCode, sizeof(orderList[*size].orderCode), stdin);
        orderList[*size].orderCode[strcspn(orderList[*size].orderCode, "\n")] = '\0';

        printf("Ten khach hang: ");
        fgets(orderList[*size].customerName, sizeof(orderList[*size].customerName), stdin);
        orderList[*size].customerName[strcspn(orderList[*size].customerName, "\n")] = '\0';

        printf("Ngay dat hang (d m y): ");
        scanf("%d %d %d", &orderList[*size].orderDate.day, &orderList[*size].orderDate.month, &orderList[*size].orderDate.year);
        getchar();

        printf("Tong tien: ");
        scanf("%f", &orderList[*size].totalMoney);
        getchar();

        printf("Trang thai (Dang xu ly / Da giao / Huy): ");
        fgets(orderList[*size].status, sizeof(orderList[*size].status), stdin);
        orderList[*size].status[strcspn(orderList[*size].status, "\n")] = '\0';

        (*size)++;
    }
}

void displayOne(struct Order o) {
    printf("Ma don hang: %s\n", o.orderCode);
    printf("Khach hang: %s\n", o.customerName);
    printf("Ngay dat: %02d/%02d/%04d\n", o.orderDate.day, o.orderDate.month, o.orderDate.year);
    printf("Tong tien: %.2f\n", o.totalMoney);
    printf("Trang thai: %s\n", o.status);
}

void displayAll(struct Order orderList[], int size) {
    if (size == 0) {
        printf("Danh sach don hang rong\n");
        return;
    }
    for (int i = 0; i < size; i++) {
        displayOne(orderList[i]);
    }
}

void updateStatus(struct Order orderList[], int size) {
    char code[50];
    printf("Nhap ma don hang can cap nhat trang thai: ");
    fgets(code, sizeof(code), stdin);
    code[strcspn(code, "\n")] = '\0';

    for (int i = 0; i < size; i++) {
        if (strcmp(orderList[i].orderCode, code) == 0) {

            printf("Nhap trang thai moi (Dang xu ly / Da giao / Huy): ");
            fgets(orderList[i].status, sizeof(orderList[i].status), stdin);
            orderList[i].status[strcspn(orderList[i].status, "\n")] = '\0';

            printf("Cap nhat thanh cong\n");
            return;
        }
    }
    printf("Khong tim thay don hang\n");
}

void deleteOrder(struct Order orderList[], int *size) {
    char code[50];
    printf("Nhap ma don hang can xoa: ");
    fgets(code, sizeof(code), stdin);
    code[strcspn(code, "\n")] = '\0';

    for (int i = 0; i < *size; i++) {
        if (strcmp(orderList[i].orderCode, code) == 0) {
            for (int j = i; j < *size - 1; j++) {
                orderList[j] = orderList[j + 1];
            }
            (*size)--;
            printf("Da xoa don hang\n");
            return;
        }
    }
    printf("Khong tim thay don hang\n");
}

void sortByTotal(struct Order orderList[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (orderList[i].totalMoney > orderList[j].totalMoney) { 
			 struct Order temp = orderList[i];  
                orderList[i] = orderList[j];
                orderList[j] = temp;
            }
        }
    }
    printf("Da sap xep don hang theo tong tien tang dan\n");
}

void searchOrder(struct Order orderList[], int size) {
    char code[50];
    printf("Nhap ma don hang can tim: ");
    fgets(code, sizeof(code), stdin);
    code[strcspn(code, "\n")] = '\0';

    for (int i = 0; i < size; i++) {
        if (strcmp(orderList[i].orderCode, code) == 0) {
            displayOne(orderList[i]);
            return;
        }
    }
    printf("Khong tim thay don hang\n");
}

int main() {
    struct Order orderList[100];
    int size = 0;
    int choice;

    do {
        printf("\n************MENU************\n");
        printf("\n1. Nhap thong tin don hang");
        printf("\n2. Hien thi tat ca don hang");
        printf("\n3. Cap nhat trang thai don hang");
        printf("\n4. Xoa don hang theo ma");
        printf("\n5. Sap xep don hang theo tong tien (tang dan)");
        printf("\n6. Tim kiem don hang theo ma");
        printf("\n7. Thoat");
        printf("\nNhap lua chon: ");
        scanf("%d", &choice);
        getchar();

        switch(choice) {
            case 1:
                inputOrder(orderList, &size);
                break;
            case 2:
                displayAll(orderList, size);
                break;
            case 3:
                updateStatus(orderList, size);
                break;
            case 4:
                deleteOrder(orderList, &size);
                break;
            case 5:
                sortByTotal(orderList, size);
                break;
            case 6:
                searchOrder(orderList, size);
                break;
            case 7:
                printf("Thoat chuong trinh\n");
                return 0;
            default:
                printf("Lua chon khong hop le\n");
        }

    } while (1);

    return 0;
}

