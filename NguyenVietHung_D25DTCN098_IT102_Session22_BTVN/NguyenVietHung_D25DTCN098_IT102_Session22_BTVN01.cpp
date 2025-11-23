#include<stdio.h>
#include<string.h>

struct Student {
    char name[50];
    int age;
    float grade;
};

int main() {
    struct Student student1;
    int choice;

    do {
        printf("\n******************MENU****************\n");
        printf("1. Nhap thong tin hoc sinh\n");
        printf("2. Hien thi thong tin hoc sinh\n");
        printf("3. Tinh diem trung binh cua tat ca hoc sinh\n");
        printf("4. Thoat\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);
        getchar(); 

        switch(choice) {
            case 1: {
                printf("Nhap ten cua ban: ");
                fgets(student1.name, sizeof(student1.name), stdin);
                student1.name[strcspn(student1.name, "\n")] = '\0';

                printf("Nhap tuoi cua ban: ");
                scanf("%d", &student1.age);

                printf("Nhap diem cua ban: ");
                scanf("%f", &student1.grade);

                getchar();
                break;
            }

            case 2: {
                printf("\n**************Thong tin hoc sinh***************\n");
                printf("Name: %s | Age: %d | Grade: %.2f\n", student1.name, student1.age, student1.grade);
                break;
            }

            case 3: {
                printf("Diem trung binh cua hoc sinh: %.2f\n", student1.grade);
                break;
            }

            case 4: {
                printf("Thoat khoi chuong trinh.\n");
                return 0; 
            }

            default:
                printf("Lua chon khong hop le!\n");
        }

    } while(1);

    return 0;
}

