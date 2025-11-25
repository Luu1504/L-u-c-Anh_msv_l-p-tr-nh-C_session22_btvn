#include <stdio.h>
#include <string.h>

struct NgayDat {
    int ngay;
    int thang;
    int nam;
};

struct DonHang {
    char maDon[20];
    char tenKhach[50];
    struct NgayDat ngayDat;
    float tongTien;
    char trangThai[20];
};

void nhapNgayDat(struct NgayDat *nd) {
    printf("Nhap ngay: ");
    scanf("%d", &nd->ngay);
    printf("Nhap thang: ");
    scanf("%d", &nd->thang);
    printf("Nhap nam: ");
    scanf("%d", &nd->nam);
}

void nhapDonHang(struct DonHang *dh) {
    printf("Nhap ma don hang: ");
    getchar();
    fgets(dh->maDon, 20, stdin);
    dh->maDon[strcspn(dh->maDon, "\n")] = 0;
    
    printf("Nhap ten khach hang: ");
    fgets(dh->tenKhach, 50, stdin);
    dh->tenKhach[strcspn(dh->tenKhach, "\n")] = 0;
    
    printf("Nhap ngay dat hang:\n");
    nhapNgayDat(&dh->ngayDat);
    
    printf("Nhap tong tien: ");
    scanf("%f", &dh->tongTien);
    
    printf("Chon trang thai (1: Dang xu ly, 2: Da giao, 3: Huy): ");
    int choice;
    scanf("%d", &choice);
    
    switch(choice) {
        case 1:
            strcpy(dh->trangThai, "Dang xu ly");
            break;
        case 2:
            strcpy(dh->trangThai, "Da giao");
            break;
        case 3:
            strcpy(dh->trangThai, "Huy");
            break;
        default:
            strcpy(dh->trangThai, "Dang xu ly");
    }
}

void hienThiDonHang(struct DonHang dh) {
    printf("Ma don: %s\n", dh.maDon);
    printf("Ten khach: %s\n", dh.tenKhach);
    printf("Ngay dat: %02d/%02d/%d\n", dh.ngayDat.ngay, dh.ngayDat.thang, dh.ngayDat.nam);
    printf("Tong tien: %.2f\n", dh.tongTien);
    printf("Trang thai: %s\n", dh.trangThai);
    printf("------------------------\n");
}

void hienThiTatCaDonHang(struct DonHang ds[], int soLuong) {
    if(soLuong == 0) {
        printf("Danh sach don hang trong!\n");
        return;
    }
    
    printf("\nDANH SACH DON HANG:\n");
    for(int i = 0; i < soLuong; i++) {
        printf("Don hang %d:\n", i + 1);
        hienThiDonHang(ds[i]);
    }
}

void themDonHang(struct DonHang ds[], int *soLuong) {
    if(*soLuong >= 100) {
        printf("Danh sach don hang da day!\n");
        return;
    }
    
    printf("\nNhap thong tin don hang moi:\n");
    nhapDonHang(&ds[*soLuong]);
    (*soLuong)++;
    printf("Them don hang thanh cong!\n");
}

void timKiemTheoMa(struct DonHang ds[], int soLuong) {
    if(soLuong == 0) {
        printf("Danh sach don hang trong!\n");
        return;
    }
    
    char ma[20];
    printf("Nhap ma don hang can tim: ");
    getchar();
    fgets(ma, 20, stdin);
    ma[strcspn(ma, "\n")] = 0;
    
    int timThay = 0;
    for(int i = 0; i < soLuong; i++) {
        if(strcmp(ds[i].maDon, ma) == 0) {
            printf("Tim thay don hang:\n");
            hienThiDonHang(ds[i]);
            timThay = 1;
            break;
        }
    }
    
    if(!timThay) {
        printf("Khong tim thay don hang co ma: %s\n", ma);
    }
}

void capNhatTrangThai(struct DonHang ds[], int soLuong) {
    if(soLuong == 0) {
        printf("Danh sach don hang trong!\n");
        return;
    }
    
    char ma[20];
    printf("Nhap ma don hang can cap nhat: ");
    getchar();
    fgets(ma, 20, stdin);
    ma[strcspn(ma, "\n")] = 0;
    
    int timThay = 0;
    for(int i = 0; i < soLuong; i++) {
        if(strcmp(ds[i].maDon, ma) == 0) {
            printf("Don hang hien tai:\n");
            hienThiDonHang(ds[i]);
            
            printf("Chon trang thai moi (1: Dang xu ly, 2: Da giao, 3: Huy): ");
            int choice;
            scanf("%d", &choice);
            
            switch(choice) {
                case 1:
                    strcpy(ds[i].trangThai, "Dang xu ly");
                    break;
                case 2:
                    strcpy(ds[i].trangThai, "Da giao");
                    break;
                case 3:
                    strcpy(ds[i].trangThai, "Huy");
                    break;
                default:
                    printf("Lua chon khong hop le!\n");
                    return;
            }
            
            printf("Cap nhat trang thai thanh cong!\n");
            timThay = 1;
            break;
        }
    }
    
    if(!timThay) {
        printf("Khong tim thay don hang co ma: %s\n", ma);
    }
}

void xoaDonHang(struct DonHang ds[], int *soLuong) {
    if(*soLuong == 0) {
        printf("Danh sach don hang trong!\n");
        return;
    }
    
    char ma[20];
    printf("Nhap ma don hang can xoa: ");
    getchar();
    fgets(ma, 20, stdin);
    ma[strcspn(ma, "\n")] = 0;
    
    int viTri = -1;
    for(int i = 0; i < *soLuong; i++) {
        if(strcmp(ds[i].maDon, ma) == 0) {
            viTri = i;
            break;
        }
    }
    
    if(viTri == -1) {
        printf("Khong tim thay don hang co ma: %s\n", ma);
        return;
    }
    
    for(int i = viTri; i < *soLuong - 1; i++) {
        ds[i] = ds[i + 1];
    }
    
    (*soLuong)--;
    printf("Da xoa don hang thanh cong!\n");
}

float tinhTongDoanhThu(struct DonHang ds[], int soLuong) {
    float tong = 0;
    for(int i = 0; i < soLuong; i++) {
        if(strcmp(ds[i].trangThai, "Da giao") == 0) {
            tong += ds[i].tongTien;
        }
    }
    return tong;
}

int main() {
    struct DonHang danhSach[100];
    int soDonHang = 0;
    int luaChon;
    
    do {
        printf("\nQUAN LY DON HANG\n");
        printf("1. Them don hang moi\n");
        printf("2. Hien thi tat ca don hang\n");
        printf("3. Tim kiem theo ma don hang\n");
        printf("4. Cap nhat trang thai don hang\n");
        printf("5. Xoa don hang\n");
        printf("6. Tinh tong doanh thu\n");
        printf("0. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &luaChon);
        
        switch(luaChon) {
            case 1:
                themDonHang(danhSach, &soDonHang);
                break;
                
            case 2:
                hienThiTatCaDonHang(danhSach, soDonHang);
                break;
                
            case 3:
                timKiemTheoMa(danhSach, soDonHang);
                break;
                
            case 4:
                capNhatTrangThai(danhSach, soDonHang);
                break;
                
            case 5:
                xoaDonHang(danhSach, &soDonHang);
                break;
                
            case 6:
                if(soDonHang == 0) {
                    printf("Danh sach don hang trong!\n");
                } else {
                    float doanhThu = tinhTongDoanhThu(danhSach, soDonHang);
                    printf("Tong doanh thu tu cac don da giao: %.2f\n", doanhThu);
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
