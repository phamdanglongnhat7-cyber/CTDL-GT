#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

struct LopHoc {
    int MaLop;              
    string TenLop;          
    int SiSo;               
    string Gvcn;            
    string PhongHoc;        
    string HocLucPhoBien;   
};

struct Node {
    LopHoc data;
    Node* next;
};

struct List {
    Node* head;
    Node* tail;
};

void init(List &l) {
    l.head = l.tail = NULL;
}

Node* createNode(LopHoc x) {
    Node* p = new Node;
    if (p == NULL) return NULL;
    p->data = x;
    p->next = NULL;
    return p;
}

void nhapThongTinLop(LopHoc &x) {
    cout << "Nhap ma lop (int): "; cin >> x.MaLop;
    cin.ignore();
    cout << "Nhap ten lop (string): "; getline(cin, x.TenLop);
    cout << "Nhap si so (int): "; cin >> x.SiSo;
    cin.ignore();
    cout << "Nhap ten GVCN (string): "; getline(cin, x.Gvcn);
    cout << "Nhap phong hoc (string): "; getline(cin, x.PhongHoc);
    cout << "Nhap hoc luc pho bien (Gioi/Kha/TB): "; getline(cin, x.HocLucPhoBien);
}

void inTieuDe() {
    cout << setfill('-');
    cout << "+" << setw(10) << "-" << "+" << setw(20) << "-" << "+" << setw(10) << "-" 
         << "+" << setw(25) << "-" << "+" << setw(15) << "-" << "+" << setw(15) << "-" << "+\n";
    cout << setfill(' ');
    cout << "|" << setw(9) << left << "Ma Lop" 
         << "|" << setw(19) << left << "Ten Lop" 
         << "|" << setw(9) << left << "Si So" 
         << "|" << setw(24) << left << "GVCN" 
         << "|" << setw(14) << left << "Phong" 
         << "|" << setw(14) << left << "Hoc Luc" << "|\n";
    cout << setfill('-');
    cout << "+" << setw(10) << "-" << "+" << setw(20) << "-" << "+" << setw(10) << "-" 
         << "+" << setw(25) << "-" << "+" << setw(15) << "-" << "+" << setw(15) << "-" << "+\n";
    cout << setfill(' ');
}

void inMotLop(LopHoc x) {
    cout << "|" << setw(9) << left << x.MaLop 
         << "|" << setw(19) << left << x.TenLop 
         << "|" << setw(9) << left << x.SiSo 
         << "|" << setw(24) << left << x.Gvcn 
         << "|" << setw(14) << left << x.PhongHoc 
         << "|" << setw(14) << left << x.HocLucPhoBien << "|\n";
}

void duyetDanhSach(List l) {
    if (l.head == NULL) {
        cout << "Danh sach rong!\n";
        return;
    }
    inTieuDe();
    for (Node* p = l.head; p != NULL; p = p->next) {
        inMotLop(p->data);
    }
    cout << setfill('-');
    cout << "+" << setw(10) << "-" << "+" << setw(20) << "-" << "+" << setw(10) << "-" 
         << "+" << setw(25) << "-" << "+" << setw(15) << "-" << "+" << setw(15) << "-" << "+\n";
    cout << setfill(' ');
}

void CN1_ChenDau(List &l, LopHoc x) {
    Node* p = createNode(x);
    if (l.head == NULL) l.head = l.tail = p;
    else { p->next = l.head; l.head = p; }
}

void CN2_ChenCuoi(List &l, LopHoc x) {
    Node* p = createNode(x);
    if (l.head == NULL) l.head = l.tail = p;
    else { l.tail->next = p; l.tail = p; }
}

void CN3_TaoDuLieuMau(List &l) {
    CN2_ChenCuoi(l, {101, "CNTT 1", 45, "Nguyen Van A", "A1-201", "Gioi"});
    CN2_ChenCuoi(l, {105, "An Toan TT", 38, "Le Thi B", "B2-105", "Kha"});
    CN2_ChenCuoi(l, {103, "Khoa Hoc Du Lieu", 42, "Tran Van C", "A1-403", "Gioi"});
    CN2_ChenCuoi(l, {102, "He Thong TT", 50, "Pham Minh D", "C1-102", "TB"});
    CN2_ChenCuoi(l, {104, "Phan Mem 2", 30, "Hoang Duc E", "B2-302", "Kha"});
    cout << "Da tu dong them 5 lop hoc mau thanh cong!\n";
}

void CN4_XoaDau(List &l) {
    if (l.head == NULL) return;
    Node* p = l.head;
    l.head = l.head->next;
    if (l.head == NULL) l.tail = NULL;
    delete p;
    cout << "Da xoa lop dau tien.\n";
}

void CN5_XoaCuoi(List &l) {
    if (l.head == NULL) return;
    if (l.head == l.tail) { delete l.head; l.head = l.tail = NULL; return; }
    Node* p = l.head;
    while (p->next != l.tail) p = p->next;
    delete l.tail;
    l.tail = p;
    l.tail->next = NULL;
    cout << "Da xoa lop cuoi cung.\n";
}

Node* CN6_TimTuyenTinh_Ma(List l, int ma) {
    Node* p = l.head;
    while (p != NULL) {
        if (p->data.MaLop == ma) return p;
        p = p->next;
    }
    return NULL;
}

void CN7_SapXepChen_SiSo(List &l) {
    if (l.head == NULL || l.head->next == NULL) return;
    Node* sorted = NULL;
    Node* curr = l.head;
    while (curr != NULL) {
        Node* next = curr->next;
        if (sorted == NULL || sorted->data.SiSo >= curr->data.SiSo) {
            curr->next = sorted;
            sorted = curr;
        } else {
            Node* temp = sorted;
            while (temp->next != NULL && temp->next->data.SiSo < curr->data.SiSo) {
                temp = temp->next;
            }
            curr->next = temp->next;
            temp->next = curr;
        }
        curr = next;
    }
    l.head = sorted;
    Node* t = l.head;
    while (t != NULL && t->next != NULL) t = t->next;
    l.tail = t;
    cout << "Da sap xep chen (Insertion Sort) theo si so tang dan.\n";
}

void CN8_SapXepChon_Ma(List &l) {
    for (Node* p = l.head; p != NULL; p = p->next) {
        Node* minNode = p;
        for (Node* q = p->next; q != NULL; q = q->next) {
            if (q->data.MaLop < minNode->data.MaLop) minNode = q;
        }
        if (minNode != p) swap(p->data, minNode->data);
    }
    cout << "Da sap xep chon (Selection Sort) theo ma lop tang dan.\n";
}

void CN9_SapXepNoiBot_SiSoGiam(List &l) {
    if (l.head == NULL) return;
    bool swapped;
    Node* ptr1;
    Node* lptr = NULL;
    do {
        swapped = false;
        ptr1 = l.head;
        while (ptr1->next != lptr) {
            if (ptr1->data.SiSo < ptr1->next->data.SiSo) {
                swap(ptr1->data, ptr1->next->data);
                swapped = true;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);
    cout << "Da sap xep noi bot (Bubble Sort) theo si so giam dan.\n";
}

int CN10_DemSoLop(List l) {
    int dem = 0;
    for (Node* p = l.head; p != NULL; p = p->next) dem++;
    return dem;
}

void CN11_TimKiemTenLop(List l, string ten) {
    bool flag = false;
    for (Node* p = l.head; p != NULL; p = p->next) {
        if (p->data.TenLop.find(ten) != string::npos) {
            if (!flag) { inTieuDe(); flag = true; }
            inMotLop(p->data);
        }
    }
    if (!flag) cout << "Khong tim thay lop co ten chua: " << ten << endl;
}

void CN12_SuaGVCN(List &l, int ma, string gvcnMoi) {
    Node* p = CN6_TimTuyenTinh_Ma(l, ma);
    if (p != NULL) {
        p->data.Gvcn = gvcnMoi;
        cout << "Cap nhat GVCN thanh cong!\n";
    } else cout << "Khong tim thay ma lop nay.\n";
}

void CN13_ThongKeHocLuc(List l) {
    int gioi = 0, kha = 0, tb = 0;
    for (Node* p = l.head; p != NULL; p = p->next) {
        if (p->data.HocLucPhoBien == "Gioi" || p->data.HocLucPhoBien == "gioi") gioi++;
        else if (p->data.HocLucPhoBien == "Kha" || p->data.HocLucPhoBien == "kha") kha++;
        else tb++;
    }
    cout << "--- Thong ke hoc luc pho bien ---\n";
    cout << "Gioi: " << gioi << " | Kha: " << kha << " | Trung binh: " << tb << endl;
}

void CN14_LocSiSoLonHon(List l, int x) {
    bool flag = false;
    for (Node* p = l.head; p != NULL; p = p->next) {
        if (p->data.SiSo > x) {
            if (!flag) { inTieuDe(); flag = true; }
            inMotLop(p->data);
        }
    }
    if (!flag) cout << "Khong co lop nao co si so lon hon " << x << endl;
}

void CN15_TimLopMaxSiSo(List l) {
    if (l.head == NULL) return;
    Node* maxNode = l.head;
    for (Node* p = l.head->next; p != NULL; p = p->next) {
        if (p->data.SiSo > maxNode->data.SiSo) maxNode = p;
    }
    cout << "Lop co si so dong nhat la:\n";
    inTieuDe(); inMotLop(maxNode->data);
}

void CN16_TimLopMinSiSo(List l) {
    if (l.head == NULL) return;
    Node* minNode = l.head;
    for (Node* p = l.head->next; p != NULL; p = p->next) {
        if (p->data.SiSo < minNode->data.SiSo) minNode = p;
    }
    cout << "Lop co si so it nhat la:\n";
    inTieuDe(); inMotLop(minNode->data);
}

double CN17_TinhSiSoTrungBinh(List l) {
    int tong = 0, dem = 0;
    for (Node* p = l.head; p != NULL; p = p->next) {
        tong += p->data.SiSo;
        dem++;
    }
    return dem == 0 ? 0 : (double)tong / dem;
}

void CN18_XoaTheoMa(List &l, int ma) {
    if (l.head == NULL) return;
    if (l.head->data.MaLop == ma) { CN4_XoaDau(l); return; }
    Node* prev = l.head;
    Node* curr = l.head->next;
    while (curr != NULL && curr->data.MaLop != ma) {
        prev = curr;
        curr = curr->next;
    }
    if (curr != NULL) {
        prev->next = curr->next;
        if (curr == l.tail) l.tail = prev;
        delete curr;
        cout << "Da xoa lop co ma " << ma << endl;
    } else cout << "Khong tim thay ma lop can xoa.\n";
}

void CN19_GiaiPhong(List &l) {
    Node* p;
    while (l.head != NULL) {
        p = l.head;
        l.head = l.head->next;
        delete p;
    }
    l.tail = NULL;
    cout << "Da giai phong toan bo bo nho cua danh sach.\n";
}

void CN20_Thoat() {
    cout << "================================================\n";
    cout << "CAM ON BAN DA SU DUNG CHUONG TRINH QUAN LY LOP HOC!\n";
    cout << "================================================\n";
}

int main() {
    List ds;
    init(ds);
    int luaChon;
    LopHoc x;
    int tempMa, tempSiSo;
    string tempStr;

    do {
        cout << "\n================== MENU QUAN LY LOP HOC (DU 20 CHUC NANG) ==================\n";
        cout << "1. Chen lop vao DAU danh sach          | 11. Tim kiem theo TEN lop\n";
        cout << "2. Chen lop vao CUOI danh sach         | 12. Sua ten GVCN theo Ma Lop\n";
        cout << "3. Tu dong nap DU LIEU MAU (5 lop)     | 13. Thong ke so luong theo HOC LUC\n";
        cout << "4. Xoa lop o DAU danh sach             | 14. Loc cac lop co si so lon hon X\n";
        cout << "5. Xoa lop o CUOI danh sach            | 15. Tim lop co SI SO CAO NHAT\n";
        cout << "6. Tim kiem TUYEN TINH theo Ma lop     | 16. Tim lop co SI SO THAP NHAT\n";
        cout << "7. SAP XEP CHEN (Insertion) theo Si so | 17. Tinh SI SO TRUNG BINH cac lop\n";
        cout << "8. SAP XEP CHON (Selection) theo Ma    | 18. XOA lop theo Ma lop bat ky\n";
        cout << "9. SAP XEP NOI BOT (Bubble) giam Si so | 19. GIAI PHONG toan bo danh sach\n";
        cout << "10. DEM tong so luong lop hien tai     | 20. THOAT CHUONG TRINH\n";
        cout << "0. Xem toan bo DANH SACH lop hien tai\n";
        cout << "---------------------------------------------------------------------------\n";
        cout << "Nhap lua chon cua ban (0 -> 20): ";
        cin >> luaChon;

        switch(luaChon) {
            case 0:
                cout << "\n--- DANH SACH LOP HOC HIEN TAI ---\n";
                duyetDanhSach(ds);
                break;
            case 1:
                cout << "Nhap thong tin lop can chen vao dau:\n";
                nhapThongTinLop(x);
                CN1_ChenDau(ds, x);
                break;
            case 2:
                cout << "Nhap thong tin lop can chen vao cuoi:\n";
                nhapThongTinLop(x);
                CN2_ChenCuoi(ds, x);
                break;
            case 3:
                CN3_TaoDuLieuMau(ds);
                break;
            case 4:
                CN4_XoaDau(ds);
                break;
            case 5:
                CN5_XoaCuoi(ds);
                break;
            case 6:
                cout << "Nhap ma lop can tim: "; cin >> tempMa;
                {
                    Node* res = CN6_TimTuyenTinh_Ma(ds, tempMa);
                    if(res != NULL) {
                        cout << "Tim thay lop:\n"; inTieuDe(); inMotLop(res->data);
                    } else cout << "Khong tim thay ma lop nay!\n";
                }
                break;
            case 7:
                CN7_SapXepChen_SiSo(ds);
                break;
            case 8:
                CN8_SapXepChon_Ma(ds);
                break;
            case 9:
                CN9_SapXepNoiBot_SiSoGiam(ds);
                break;
            case 10:
                cout << "Tong so lop hoc hien tai: " << CN10_DemSoLop(ds) << endl;
                break;
            case 11:
                cout << "Nhap chuoi ky tu ten lop can tim: ";
                cin.ignore(); 
                getline(cin, tempStr);
                CN11_TimKiemTenLop(ds, tempStr);
                break;
            case 12:
                cout << "Nhap ma lop can sua GVCN: "; cin >> tempMa;
                cout << "Nhap ten GVCN moi: ";
                cin.ignore(); 
                getline(cin, tempStr);
                CN12_SuaGVCN(ds, tempMa, tempStr);
                break;
            case 13:
                CN13_ThongKeHocLuc(ds);
                break;
            case 14:
                cout << "Nhap muc si so X de loc: "; cin >> tempSiSo;
                CN14_LocSiSoLonHon(ds, tempSiSo);
                break;
            case 15:
                CN15_TimLopMaxSiSo(ds);
                break;
            case 16:
                CN16_TimLopMinSiSo(ds);
                break;
            case 17:
                cout << "Si so trung binh cua cac lop la: " << fixed << setprecision(2) << CN17_TinhSiSoTrungBinh(ds) << endl;
                break;
            case 18:
                cout << "Nhap ma lop can xoa: "; cin >> tempMa;
                CN18_XoaTheoMa(ds, tempMa);
                break;
            case 19:
                CN19_GiaiPhong(ds);
                break;
            case 20:
                CN19_GiaiPhong(ds); 
                CN20_Thoat();
                break;
            default:
                cout << "Lua chon khong hop le, vui long nhap lai!\n";
        }
    } while (luaChon != 20);

    return 0;
}