#include<stdio.h>
#include<string.h>

struct Date{
    int day, month, year;
};

struct SinhVien{
    char studentCode[100];
    char name[50];
    struct Date dateBirth;
    char address[100];
    char phoneNumber[15];  
};

void inputStudent(struct SinhVien svList[], int* size){
    printf("Moi ban nhap vao so luong sinh vien: ");
    scanf("%d", size);
    getchar();
    
    for(int i = 0; i < *size; i++){
        printf("\n******Nhap sinh vien thu %d*******\n", i+1);

        printf("Ma sinh vien: ");
        fgets(svList[i].studentCode, sizeof(svList[i].studentCode), stdin);
        svList[i].studentCode[strcspn(svList[i].studentCode, "\n")] = '\0';

        printf("Ten sinh vien: ");    
        fgets(svList[i].name, sizeof(svList[i].name), stdin);
        svList[i].name[strcspn(svList[i].name, "\n")] = '\0';
        
        printf("Ngay thang nam sinh (d m y): ");
        scanf("%d %d %d", &svList[i].dateBirth.day, &svList[i].dateBirth.month, &svList[i].dateBirth.year);
        getchar();

        printf("Dia chi: ");
        fgets(svList[i].address, sizeof(svList[i].address), stdin);
        svList[i].address[strcspn(svList[i].address, "\n")] = '\0';

        printf("So dien thoai: ");
        fgets(svList[i].phoneNumber, sizeof(svList[i].phoneNumber), stdin);
        svList[i].phoneNumber[strcspn(svList[i].phoneNumber, "\n")] = '\0';
    }
}

void displayStudent(struct SinhVien sv){
    printf("Ma SV: %s\n", sv.studentCode);
    printf("Ten SV: %s\n", sv.name);
    printf("Ngay sinh: %02d/%02d/%04d\n", sv.dateBirth.day, sv.dateBirth.month, sv.dateBirth.year);
    printf("Dia chi: %s\n", sv.address);
    printf("So dien thoai: %s\n", sv.phoneNumber);
}

void addStudent(struct SinhVien svList[], int *size){
    printf("\n=== Them sinh vien moi ===\n");

    struct SinhVien sv;

    printf("Ma sinh vien: ");
    fgets(sv.studentCode, sizeof(sv.studentCode), stdin);
    sv.studentCode[strcspn(sv.studentCode, "\n")] = '\0';

    printf("Ten sinh vien: ");
    fgets(sv.name, sizeof(sv.name), stdin);
    sv.name[strcspn(sv.name, "\n")] = '\0';

    printf("Ngay thang nam sinh (d m y): ");
    scanf("%d %d %d", &sv.dateBirth.day, &sv.dateBirth.month, &sv.dateBirth.year);
    getchar();

    printf("Dia chi: ");
    fgets(sv.address, sizeof(sv.address), stdin);
    sv.address[strcspn(sv.address, "\n")] = '\0';

    printf("So dien thoai: ");
    fgets(sv.phoneNumber, sizeof(sv.phoneNumber), stdin);
    sv.phoneNumber[strcspn(sv.phoneNumber, "\n")] = '\0';

    svList[*size] = sv;
    (*size)++;

    printf("*******Da them thanh cong********\n");
}

void deleteStudent(struct SinhVien svList[], int *size){
    char code[100];
    printf("Nhap ma sinh vien muon xoa: ");
    fgets(code, sizeof(code), stdin);
    code[strcspn(code, "\n")] = '\0';

    for(int i = 0; i < *size; i++){
        if(strcmp(svList[i].studentCode, code) == 0){
            for(int j = i; j < *size - 1; j++){
                svList[j] = svList[j+1];
            }
            (*size)--;
            printf("*******Da xoa sinh vien*******\n");
            return;
        }
    }
    printf("Khong tim thay sinh vien\n");
}

void updateStudent(struct SinhVien svList[], int size){
    char code[100];
    printf("Nhap ma sinh vien can cap nhat: ");
    fgets(code, sizeof(code), stdin);
    code[strcspn(code, "\n")] = '\0';

    for(int i = 0; i < size; i++){
        if(strcmp(svList[i].studentCode, code) == 0){
            printf("\n=== Cap nhat thong tin ===\n");

            printf("Ten sinh vien: ");
            fgets(svList[i].name, sizeof(svList[i].name), stdin);
            svList[i].name[strcspn(svList[i].name, "\n")] = '\0';

            printf("Ngay thang nam sinh (d m y): ");
            scanf("%d %d %d", &svList[i].dateBirth.day, &svList[i].dateBirth.month, &svList[i].dateBirth.year);
            getchar();

            printf("Dia chi: ");
            fgets(svList[i].address, sizeof(svList[i].address), stdin);
            svList[i].address[strcspn(svList[i].address, "\n")] = '\0';

            printf("So dien thoai: ");
            fgets(svList[i].phoneNumber, sizeof(svList[i].phoneNumber), stdin);
            svList[i].phoneNumber[strcspn(svList[i].phoneNumber, "\n")] = '\0';

            printf("*******Cap nhat thanh cong********\n");
            return;
        }
    }
    printf("Khong tim thay sinh vien\n");
}

void sortByName(struct SinhVien svList[], int size){
    for(int i = 0; i < size - 1; i++){
        for(int j = i + 1; j < size; j++){
            if(strcmp(svList[i].name, svList[j].name) > 0){
                struct SinhVien temp = svList[i];
                svList[i] = svList[j];
                svList[j] = temp;
            }
        }
    }
    printf("*******Da sap xep xong*******\n");
}

void searchStudent(struct SinhVien svList[], int size){
    char code[100];
    printf("Nhap ma sinh vien can tim: ");
    fgets(code, sizeof(code), stdin);
    code[strcspn(code, "\n")] = '\0';

    for(int i = 0; i < size; i++){
        if(strcmp(svList[i].studentCode, code) == 0){
            displayStudent(svList[i]);
            return;
        }
    }
    printf("Khong tim thay sinh vien!\n");
}

int main(){
    struct SinhVien svList[100];
    int size = 0;
    int choice;
    
    do{
        printf("\*************MENU***************\n");
        printf("\n1. Nhap danh sach sinh vien");
        printf("\n2. Hien thi danh sach sinh vien");
        printf("\n3. Them sinh vien");
        printf("\n4. Xoa sinh vien theo ma");
        printf("\n5. Cap nhat thong tin sinh vien");
        printf("\n6. Sap xep theo ten A-Z");
        printf("\n7. Tim kiem sinh vien theo ma");
        printf("\n8. Thoat");
        printf("\nNhap lua chon: ");
        scanf("%d", &choice);
        getchar();

        switch(choice){
            case 1:
                inputStudent(svList, &size);
                break;
            case 2:
                for(int i = 0; i < size; i++){
                    displayStudent(svList[i]);
                }
                break;
            case 3:
                addStudent(svList, &size);
                break;
            case 4:
                deleteStudent(svList, &size);
                break;
            case 5:
                updateStudent(svList, size);
                break;
            case 6:
                sortByName(svList, size);
                break;
            case 7:
                searchStudent(svList, size);
                break;
            case 8:
                printf("Da thoat chuong trinh\n");
                return 0;
            default:
                printf("Vui long nhap tu 1-8\n");
        }
    }while(1);

    return 0;
}

