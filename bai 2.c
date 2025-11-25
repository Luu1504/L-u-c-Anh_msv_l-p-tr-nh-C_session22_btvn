#include <stdio.h>
#include <string.h>

struct Contact {
    char name[50];
    char phoneNumber[15];
    char email[50];
};

void themLienHe(struct Contact ds[], int *soLuong) {
    if(*soLuong >= 100) {
        printf("Danh ba da day!\n");
        return;
    }
    
    printf("Nhap ten: ");
    getchar();
    fgets(ds[*soLuong].name, 50, stdin);
    ds[*soLuong].name[strcspn(ds[*soLuong].name, "\n")] = 0;
    
    printf("Nhap so dien thoai: ");
    fgets(ds[*soLuong].phoneNumber, 15, stdin);
    ds[*soLuong].phoneNumber[strcspn(ds[*soLuong].phoneNumber, "\n")] = 0;
    
    printf("Nhap email: ");
    fgets(ds[*soLuong].email, 50, stdin);
    ds[*soLuong].email[strcspn(ds[*soLuong].email, "\n")] = 0;
    
    (*soLuong)++;
    printf("Them lien he thanh cong!\n");
}

void hienThiTatCa(struct Contact ds[], int soLuong) {
    if(soLuong == 0) {
        printf("Danh ba trong!\n");
        return;
    }
    
    printf("\nDANH SACH LIEN HE:\n");
    for(int i = 0; i < soLuong; i++) {
        printf("Lien he %d:\n", i + 1);
        printf("Ten: %s\n", ds[i].name);
        printf("So DT: %s\n", ds[i].phoneNumber);
        printf("Email: %s\n", ds[i].email);
        printf("------------------------\n");
    }
}

void timKiemTheoTen(struct Contact ds[], int soLuong) {
    if(soLuong == 0) {
        printf("Danh ba trong!\n");
        return;
    }
    
    char ten[50];
    printf("Nhap ten can tim: ");
    getchar();
    fgets(ten, 50, stdin);
    ten[strcspn(ten, "\n")] = 0;
    
    int timThay = 0;
    for(int i = 0; i < soLuong; i++) {
        if(strstr(ds[i].name, ten) != NULL) {
            printf("Tim thay:\n");
            printf("Ten: %s\n", ds[i].name);
            printf("So DT: %s\n", ds[i].phoneNumber);
            printf("Email: %s\n", ds[i].email);
            printf("------------------------\n");
            timThay = 1;
        }
    }
    
    if(!timThay) {
        printf("Khong tim thay lien he nao!\n");
    }
}

void xoaLienHe(struct Contact ds[], int *soLuong) {
    if(*soLuong == 0) {
        printf("Danh ba trong!\n");
        return;
    }
    
    char ten[50];
    printf("Nhap ten can xoa: ");
    getchar();
    fgets(ten, 50, stdin);
    ten[strcspn(ten, "\n")] = 0;
    
    int viTri = -1;
    for(int i = 0; i < *soLuong; i++) {
        if(strcmp(ds[i].name, ten) == 0) {
            viTri = i;
            break;
        }
    }
    
    if(viTri == -1) {
        printf("Khong tim thay lien he!\n");
        return;
    }
    
    for(int i = viTri; i < *soLuong - 1; i++) {
        ds[i] = ds[i + 1];
    }
    
    (*soLuong)--;
    printf("Da xoa lien he thanh cong!\n");
}

int main() {
    struct Contact danhBa[100];
    int soLienHe = 0;
    int luaChon;
    
    do {
        printf("\nQUAN LY DANH BA\n");
        printf("1. Them lien he moi\n");
        printf("2. Hien thi tat ca lien he\n");
        printf("3. Tim kiem theo ten\n");
        printf("4. Xoa lien he theo ten\n");
        printf("0. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &luaChon);
        
        switch(luaChon) {
            case 1:
                themLienHe(danhBa, &soLienHe);
                break;
                
            case 2:
                hienThiTatCa(danhBa, soLienHe);
                break;
                
            case 3:
                timKiemTheoTen(danhBa, soLienHe);
                break;
                
            case 4:
                xoaLienHe(danhBa, &soLienHe);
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
