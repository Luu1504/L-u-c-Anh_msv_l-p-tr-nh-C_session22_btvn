#include <stdio.h>
#include <string.h>

struct NgaySinh {
    int ngay;
    int thang;
    int nam;
};

struct SinhVien {
    char maSV[20];
    char hoTen[50];
    struct NgaySinh ngaySinh;
    char diaChi[100];
    char dienThoai[15];
};

void nhapNgaySinh(struct NgaySinh *ns) {
    printf("Nhap ngay: ");
    scanf("%d", &ns->ngay);
    printf("Nhap thang: ");
    scanf("%d", &ns->thang);
    printf("Nhap nam: ");
    scanf("%d", &ns->nam);
}

void nhapSinhVien(struct SinhVien *sv) {
    printf("Nhap ma sinh vien: ");
    getchar();
    fgets(sv->maSV, 20, stdin);
    sv->maSV[strcspn(sv->maSV, "\n")] = 0;
    
    printf("Nhap ho ten: ");
    fgets(sv->hoTen, 50, stdin);
    sv->hoTen[strcspn(sv->hoTen, "\n")] = 0;
    
    printf("Nhap ngay sinh:\n");
    nhapNgaySinh(&sv->ngaySinh);
    
    printf("Nhap dia chi: ");
    getchar();
    fgets(sv->diaChi, 100, stdin);
    sv->diaChi[strcspn(sv->diaChi, "\n")] = 0;
    
    printf("Nhap so dien thoai: ");
    fgets(sv->dienThoai, 15, stdin);
    sv->dienThoai[strcspn(sv->dienThoai, "\n")] = 0;
}

void hienThiSinhVien(struct SinhVien sv) {
    printf("Ma SV: %s\n", sv.maSV);
    printf("Ho ten: %s\n", sv.hoTen);
    printf("Ngay sinh: %02d/%02d/%d\n", sv.ngaySinh.ngay, sv.ngaySinh.thang, sv.ngaySinh.nam);
    printf("Dia chi: %s\n", sv.diaChi);
    printf("Dien thoai: %s\n", sv.dienThoai);
    printf("------------------------\n");
}

void hienThiDanhSach(struct SinhVien ds[], int soLuong) {
    if(soLuong == 0) {
        printf("Danh sach sinh vien trong!\n");
        return;
    }
    
    printf("\nDANH SACH SINH VIEN:\n");
    for(int i = 0; i < soLuong; i++) {
        printf("Sinh vien %d:\n", i + 1);
        hienThiSinhVien(ds[i]);
    }
}

void timKiemTheoMa(struct SinhVien ds[], int soLuong) {
    if(soLuong == 0) {
        printf("Danh sach sinh vien trong!\n");
        return;
    }
    
    char ma[20];
    printf("Nhap ma sinh vien can tim: ");
    getchar();
    fgets(ma, 20, stdin);
    ma[strcspn(ma, "\n")] = 0;
    
    int timThay = 0;
    for(int i = 0; i < soLuong; i++) {
        if(strcmp(ds[i].maSV, ma) == 0) {
            printf("Tim thay sinh vien:\n");
            hienThiSinhVien(ds[i]);
            timThay = 1;
            break;
        }
    }
    
    if(!timThay) {
        printf("Khong tim thay sinh vien co ma: %s\n", ma);
    }
}

void xoaSinhVien(struct SinhVien ds[], int *soLuong) {
    if(*soLuong == 0) {
        printf("Danh sach sinh vien trong!\n");
        return;
    }
    
    char ma[20];
    printf("Nhap ma sinh vien can xoa: ");
    getchar();
    fgets(ma, 20, stdin);
    ma[strcspn(ma, "\n")] = 0;
    
    int viTri = -1;
    for(int i = 0; i < *soLuong; i++) {
        if(strcmp(ds[i].maSV, ma) == 0) {
            viTri = i;
            break;
        }
    }
    
    if(viTri == -1) {
        printf("Khong tim thay sinh vien co ma: %s\n", ma);
        return;
    }
    
    for(int i = viTri; i < *soLuong - 1; i++) {
        ds[i] = ds[i + 1];
    }
    
    (*soLuong)--;
    printf("Da xoa sinh vien thanh cong!\n");
}

int main() {
    struct SinhVien danhSach[100];
    int soSV = 0;
    int luaChon;
    
    do {
        printf("\nQUAN LY SINH VIEN\n");
        printf("1. Them sinh vien moi\n");
        printf("2. Hien thi danh sach sinh vien\n");
        printf("3. Tim kiem theo ma sinh vien\n");
        printf("4. Xoa sinh vien theo ma\n");
        printf("0. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &luaChon);
        
        switch(luaChon) {
            case 1:
                if(soSV < 100) {
                    printf("\nNhap thong tin sinh vien thu %d:\n", soSV + 1);
                    nhapSinhVien(&danhSach[soSV]);
                    soSV++;
                    printf("Them sinh vien thanh cong!\n");
                } else {
                    printf("Danh sach da day!\n");
                }
                break;
                
            case 2:
                hienThiDanhSach(danhSach, soSV);
                break;
                
            case 3:
                timKiemTheoMa(danhSach, soSV);
                break;
                
            case 4:
                xoaSinhVien(danhSach, &soSV);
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
