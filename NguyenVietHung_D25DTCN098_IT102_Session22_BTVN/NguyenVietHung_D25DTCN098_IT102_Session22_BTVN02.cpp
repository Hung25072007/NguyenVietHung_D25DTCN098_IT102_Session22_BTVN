#include <stdio.h>
#include <string.h>

struct Contact {
    char name[50];
    char phoneNumber[15];
    char email[50];
};

void addContact(struct Contact contacts[], int *n) {
    printf("\nNhap thong tin lien he moi\n");
    getchar(); 

    printf("Nhap ten: ");
    fgets(contacts[*n].name, sizeof(contacts[*n].name), stdin);
    contacts[*n].name[strcspn(contacts[*n].name, "\n")] = '\0';

    printf("Nhap so dien thoai: ");
    fgets(contacts[*n].phoneNumber, sizeof(contacts[*n].phoneNumber), stdin);
    contacts[*n].phoneNumber[strcspn(contacts[*n].phoneNumber, "\n")] = '\0';

    printf("Nhap email: ");
    fgets(contacts[*n].email, sizeof(contacts[*n].email), stdin);
    contacts[*n].email[strcspn(contacts[*n].email, "\n")] = '\0';

    (*n)++;
    printf("\nDa them lien he thanh cong\n");
}

void displayContacts(struct Contact contacts[], int n) {
    if (n == 0) {
        printf("\nDanh sach lien he trong!\n");
        return;
    }

    printf("\n************DANH SACH LIEN HE************\n");
    for (int i = 0; i < n; i++) {
        printf("\nLien he %d:\n", i + 1);
        printf("Ten: %s\n", contacts[i].name);
        printf("So dien thoai: %s\n", contacts[i].phoneNumber);
        printf("Email: %s\n", contacts[i].email);
    }
}

void searchContact(struct Contact contacts[], int n) {
    char key[50];
    getchar(); 
    printf("\nNhap ten can tim: ");
    fgets(key, sizeof(key), stdin);
    key[strcspn(key, "\n")] = '\0';

    for (int i = 0; i < n; i++) {
        if (strcmp(contacts[i].name, key) == 0) {
            printf("\n*****Tim thay lien he******\n");
            printf("Ten: %s\n", contacts[i].name);
            printf("So dien thoai: %s\n", contacts[i].phoneNumber);
            printf("Email: %s\n", contacts[i].email);
            return;
        }
    }
    printf("\nKhong tim thay lien he\n");
}

void deleteContact(struct Contact contacts[], int *n) {
    char key[50];
    getchar(); 

    printf("\nNhap ten can xoa: ");
    fgets(key, sizeof(key), stdin);
    key[strcspn(key, "\n")] = '\0';

    for (int i = 0; i < *n; i++) {
        if (strcmp(contacts[i].name, key) == 0) {
            for (int j = i; j < *n - 1; j++) {
                contacts[j] = contacts[j + 1];
            }
            (*n)--;
            printf("\nDa xoa lien he thanh cong\n");
            return;
        }
    }

    printf("\nKhong tim thay lien he de xoa\n");
}

int main() {
    struct Contact contacts[100];
    int n = 0;
    int choice;

    do {
        printf("\n****************MENU****************\n");
        printf("1. Them lien he moi\n");
        printf("2. Hien thi tat ca lien he\n");
        printf("3. Tim kiem theo ten\n");
        printf("4. Xoa lien he theo ten\n");
        printf("5. Thoat\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addContact(contacts, &n);
                break;
            case 2:
                displayContacts(contacts, n);
                break;
            case 3:
                searchContact(contacts, n);
                break;
            case 4:
                deleteContact(contacts, &n);
                break;
            case 5:
                printf("Thoat khoi chuong trinh\n");
                return 0;
            default:
                printf("Lua chon khong hop le!\n");
        }
    } while (1);

    return 0;
}

