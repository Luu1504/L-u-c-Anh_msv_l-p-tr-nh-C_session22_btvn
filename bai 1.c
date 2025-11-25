#include <stdio.h>

struct Student {
    char name[50];
    int age;
    float grade;
};

void nhapThongTin(struct Student *s) {
    printf("Nhap ten: ");
    getchar();
    fgets(s->name, 50, stdin);
    
    printf("Nhap tuoi: ");
    scanf("%d", &s->age);
    
    printf("Nhap diem: ");
    scanf("%f", &s->grade);
}

void hienThiThongTin(struct Student s) {
    printf("Ten: %s", s.name);
    printf("Tuoi: %d\n", s.age);
    printf("Diem: %.2f\n", s.grade);
    printf("------------------------\n");
}

float tinhDiemTrungBinh(struct Student ds[], int n) {
    if(n == 0) return 0;
    
    float tong = 0;
    for(int i = 0; i < n; i++) {
        tong += ds[i].grade;
    }
    return tong / n;
}

int main() {
    struct Student ds[100];
    int soLuong = 0;
    int luaChon;
    
    do {
        printf("\nMENU QUAN LY HOC SINH\n");
        printf("1. Nhap thong tin hoc sinh\n");
        printf("2. Hien thi thong tin hoc sinh\n");
        printf("3. Tinh diem trung binh\n");
        printf("0. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &luaChon);
        
        switch(luaChon) {
            case 1:
                if(soLuong < 100) {
                    printf("\nNhap thong tin hoc sinh thu %d:\n", soLuong + 1);
                    nhapThongTin(&ds[soLuong]);
                    soLuong++;
                    printf("Da them hoc sinh thanh cong!\n");
                } else {
                    printf("Danh sach da day!\n");
                }
                break;
                
            case 2:
                if(soLuong == 0) {
                    printf("Danh sach hoc sinh trong!\n");
                } else {
                    printf("\nDANH SACH HOC SINH:\n");
                    for(int i = 0; i < soLuong; i++) {
                        printf("Hoc sinh %d:\n", i + 1);
                        hienThiThongTin(ds[i]);
                    }
                }
                break;
                
            case 3:
                if(soLuong == 0) {
                    printf("Khong co hoc sinh nao de tinh diem!\n");
                } else {
                    float dtb = tinhDiemTrungBinh(ds, soLuong);
                    printf("Diem trung binh cua %d hoc sinh la: %.2f\n", soLuong, dtb);
                }
                break;
                
            case 0:
                printf("Cam on da su dung chuong trinh!\n");
                break;
                
            default:
                printf("Lua chon khong hop le!\n");
        }
    } while(luaChon != 0);
    
    return 0;
}
