#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <windows.h>

#define MAU_CHINH 11
#define MAU_LOI 12
#define MAU_THANHCONG 10
#define MAU_CANHBAO 14
#define MAU_TRANG 15

#define TRANG_THAI_DI_LAM 1
#define TRANG_THAI_NGHI_LAM 0

struct Employee {
    char id[20];
    char name[50];
    char position[30];
    long baseSalary;
    int workDays;
};

struct TimeSheet {
    char empId[20];
    char date[11];  
    int status;     
};

struct Employee employees[100];
struct TimeSheet timeSheets[1000];
int empCount = 0;
int timeSheetCount = 0;

char *trangThaiChamCong[] = {"NGHI LAM", "DI LAM"};

void TextColor(int colorCode);
void removeNewline(char* str);
void formatNumber(long n, char *outStr);
int findEmployeeIndex(char* id);
void screenLoading();
int isValidDate(char* date);
int isDateExist(char* empId, char* date);
void themDuLieuMau();

void nhapChuoi(char* prompt, char* outStr, int size);
void nhapMaNV(char* prompt, char* outStr, int size);
void nhapTenNhanVien(char* prompt, char* outStr, int size);
void nhapChucVu(char* prompt, char* outStr, int size);
long nhapSoLong(char* prompt);

void AddEmployee();
void UpdateEmployee();
void DeleteEmployee();
void DisplayList();
void SearchEmployee();
void SortEmployees();
void TimeKeeping();
void ViewWorkReport();

int main() {
    screenLoading();
    themDuLieuMau();

    int choice;
    char buffer[100];
    
    time_t t;
    struct tm *tm;
    char timeStr[100];

    while (1) {
        t = time(NULL);
        tm = localtime(&t);
        sprintf(timeStr, ">> Time: %02d:%02d:%02d | Date: %02d/%02d/%04d",
                tm->tm_hour, tm->tm_min, tm->tm_sec, 
                tm->tm_mday, tm->tm_mon + 1, tm->tm_year + 1900);
        system("cls");

        TextColor(MAU_TRANG);
        printf("\n\t +------------------------------------------------------+\n");
        printf("\t | "); TextColor(MAU_CHINH);
        printf("%-52s", "  QUAN LY NHAN SU & CHAM CONG (RIKKEI EDUCATION)");
        TextColor(MAU_TRANG); printf(" |\n");
        printf("\t | %-52s |\n", timeStr);
        printf("\t +------------------------------------------------------+\n");
        printf("\t | %-52s |\n", "1. Them nhan vien moi");
        printf("\t | %-52s |\n", "2. Cap nhat ho so");
        printf("\t | %-52s |\n", "3. Sa thai nhan vien");
        printf("\t | %-52s |\n", "4. Hien thi danh sach");
        printf("\t | %-52s |\n", "5. Tim kiem theo ten");
        printf("\t | %-52s |\n", "6. Sap xep theo luong");
        printf("\t | %-52s |\n", "7. Cham cong ngay");
        printf("\t | %-52s |\n", "8. Xem bang cong theo thang");
        printf("\t | "); TextColor(MAU_LOI);
        printf("%-52s", "0. Thoat");
        TextColor(MAU_TRANG); printf(" |\n");
        printf("\t +------------------------------------------------------+\n");

        TextColor(MAU_CANHBAO);
        printf("\t Nhap lua chon: ");
        TextColor(MAU_TRANG);
        
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            continue;
        }
        removeNewline(buffer);
        
        if(strlen(buffer) == 0) {
            choice = -1; 
        } else {
            choice = atoi(buffer);
            if (choice == 0 && strcmp(buffer, "0") != 0) {
                choice = -1;
            }
        }

        switch (choice) {
            case 1: AddEmployee(); break;
            case 2: UpdateEmployee(); break;
            case 3: DeleteEmployee(); break;
            case 4: DisplayList(); break;
            case 5: SearchEmployee(); break;
            case 6: SortEmployees(); break;
            case 7: TimeKeeping(); break;
            case 8: ViewWorkReport(); break;
            case 0:
                TextColor(MAU_THANHCONG); 
                printf("\n\t >> Ket thuc chuong trinh!\n"); 
                TextColor(MAU_TRANG);
                exit(0);
            default:
                TextColor(MAU_LOI); 
                printf("\t >> Loi: Lua chon khong hop le!\n"); 
                TextColor(MAU_TRANG);
                Sleep(800);
        }
    }
    return 0;
}

void themDuLieuMau() {
    if (empCount > 0) return;
    
    TextColor(MAU_CANHBAO);
    printf("\n\t Dang them du lieu mau...\n");
    TextColor(MAU_TRANG);
    
    struct Employee nvMau[] = {
        {"NV001", "Nong Van Son", "Giam doc", 25000000, 8},
        {"NV002", "Nguyen Tuan Dat", "Pho giam doc", 20000000, 10},
        {"NV003", "Tran Thanh Tu", "Truong phong", 15000000, 12},
        {"NV004", "Doan Huy Hoang", "Ke toan truong", 12000000, 9},
        {"NV005", "Le Minh Duy", "Nhan vien", 8000000, 15},
        {"NV006", "Le Tuan Dao", "Chuyen vien IT", 11000000, 11},
        {"NV007", "Nguyen Duc", "Ky su phan mem", 13000000, 13},
        {"NV008", "MS.TRANG", "Thu ky", 7000000, 7},
        {"NV009", "Ho Xuan Mai", "Bao ve", 5000000, 20},
        {"NV010", "Tung Duong", "Lao Cong", 6000000, 8}
    };
    
    for (int i = 0; i < 10; i++) {
        employees[empCount] = nvMau[i];
        empCount++;
    }
    
    struct TimeSheet chamCongMau[] = {
        {"NV001", "15/11/2024", 1}, {"NV001", "16/11/2024", 1}, {"NV001", "17/11/2024", 0},
        {"NV001", "18/11/2024", 1},
        {"NV002", "15/11/2024", 1}, {"NV002", "16/11/2024", 1}, {"NV002", "17/11/2024", 1},
        {"NV003", "15/11/2024", 1}, {"NV003", "18/11/2024", 0},
        {"NV004", "16/11/2024", 1}, {"NV004", "17/11/2024", 0},
        {"NV005", "15/11/2024", 1},
        {"NV006", "18/11/2024", 1},
        {"NV007", "16/11/2024", 1},
        {"NV008", "17/11/2024", 1},
        {"NV009", "15/11/2024", 1}, {"NV009", "16/11/2024", 0},
        {"NV010", "19/11/2024", 1}
    };
    
    for (int i = 0; i < 17; i++) {
        timeSheets[timeSheetCount] = chamCongMau[i];
        timeSheetCount++;
    }
    
    TextColor(MAU_THANHCONG);
    printf("\t >> Da them thanh cong 10 nhan vien mau va lich su cham cong!\n");
    printf("\t >> Ban co the su dung ngay cac chuc nang cua chuong trinh.\n");
    TextColor(MAU_TRANG);
    Sleep(2000);
}

void TextColor(int colorCode) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, colorCode);
}

void removeNewline(char* str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

void nhapChuoi(char* prompt, char* outStr, int size) {
    while(1) {
        printf("%s", prompt);
        if (fgets(outStr, size, stdin) == NULL) {
            continue;
        }
        removeNewline(outStr);
        if(strlen(outStr) > 0) break;
        TextColor(MAU_LOI); 
        printf("\t >> Loi: Khong duoc de trong!\n"); 
        TextColor(MAU_TRANG);
    }
}

void nhapMaNV(char* prompt, char* outStr, int size) {
    while(1) {
        nhapChuoi(prompt, outStr, size);
        
        int isValid = 1;
        for(int i = 0; i < strlen(outStr); i++) {
            if(!isalnum(outStr[i]) && outStr[i] != '-' && outStr[i] != '_') {
                isValid = 0;
                break;
            }
        }
        if (!isValid) {
            TextColor(MAU_LOI); 
            printf("\t >> Loi: Ma NV chi duoc chua chu cai, so, -, _\n"); 
            TextColor(MAU_TRANG);
            continue;
        }
        break;
    }
}

void nhapTenNhanVien(char* prompt, char* outStr, int size) {
    while(1) {
        nhapChuoi(prompt, outStr, size);
        int isValid = 1;
        int hasValidChar = 0;
        
        for(int i = 0; i < strlen(outStr); i++) {
            char c = outStr[i];
            if(isalpha(c) || c == ' ' || c == '.' || c == ',' || c == '-') {
                 hasValidChar = 1;
            }
            else if (isdigit(c)) {
                isValid = 0;
                break;
            }
        }
        if(!isValid) {
            TextColor(MAU_LOI); 
            printf("\t >> Loi: Ten nhan vien khong duoc chua so!\n"); 
            TextColor(MAU_TRANG);
            continue;
        }
        if(!hasValidChar) {
            TextColor(MAU_LOI); 
            printf("\t >> Loi: Ten nhan vien phai chua it nhat mot ky tu hop le!\n"); 
            TextColor(MAU_TRANG);
            continue;
        }
        for(int i = 0; outStr[i]; i++) {
            outStr[i] = tolower(outStr[i]);
        }
        if(strlen(outStr) > 0) {
            outStr[0] = toupper(outStr[0]);
        }
        for(int i = 1; outStr[i]; i++) {
            if(outStr[i-1] == ' ') {
                outStr[i] = toupper(outStr[i]);
            }
        }
        
        break;
    }
}

void nhapChucVu(char* prompt, char* outStr, int size) {
    while(1) {
        nhapChuoi(prompt, outStr, size);
        if(strlen(outStr) == 0) {
            TextColor(MAU_LOI); 
            printf("\t >> Loi: Chuc vu khong duoc de trong!\n"); 
            TextColor(MAU_TRANG);
            continue;
        }
        int hasLetter = 0;
        int isValid = 1;    
        for(int i = 0; i < strlen(outStr); i++) {
            char c = outStr[i];
            if(isalpha(c)) {
                hasLetter = 1;
            }
            if(!isalnum(c) && c != ' ' && c != '.' && c != ',' && c != '-' &&
               c != '(' && c != ')' && c != '/' && c != '&' && c != '+' && c != '#' && 
               c != '@' && c != ':' && c != ';' && c != '\'') {
                isValid = 0;
                break;
            }
        }      
        if(!isValid) {
            TextColor(MAU_LOI); 
            printf("\t >> Loi: Chuc vu chua ky tu khong hop le!\n"); 
            TextColor(MAU_TRANG);
            continue;
        }        
        if(!hasLetter) {
            TextColor(MAU_LOI); 
            printf("\t >> Loi: Chuc vu phai chua it nhat mot chu cai!\n"); 
            TextColor(MAU_TRANG);
            continue;
        }
        int isAllDigits = 1;
        for(int i = 0; i < strlen(outStr); i++) {
            char c = outStr[i];
            if(c != ' ' && c != '.' && c != ',' && c != '-' && c != '(' && 
               c != ')' && c != '/' && c != '&' && c != '+' && c != '#' && 
               c != '@' && c != ':' && c != ';' && c != '\'') {
                if(!isdigit(c)) {
                    isAllDigits = 0;
                    break;
                }
            }
        }       
        if(isAllDigits) {
            TextColor(MAU_LOI); 
            printf("\t >> Loi: Chuc vu khong duoc chi chua so!\n"); 
            TextColor(MAU_TRANG);
            continue;
        }      
        break;
    }
}

long nhapSoLong(char* prompt) {
    char buffer[50];
    long number;
    while(1) {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            continue;
        }
        removeNewline(buffer);
        if (strlen(buffer) == 0) {
            TextColor(MAU_LOI); 
            printf("\t >> Loi: Khong duoc de trong!\n"); 
            TextColor(MAU_TRANG);
            continue;
        }
        int isDigit = 1;
        for(int i=0; i<strlen(buffer); i++) {
            if(!isdigit(buffer[i])) { 
                isDigit = 0; 
                break; 
            }
        }
        if(isDigit) {
            number = atol(buffer);
            if(number > 0) return number;
            TextColor(MAU_LOI); 
            printf("\t >> Loi: Gia tri phai > 0!\n"); 
            TextColor(MAU_TRANG);
        } else {
            TextColor(MAU_LOI); 
            printf("\t >> Loi: Vui long nhap so duong!\n"); 
            TextColor(MAU_TRANG);
        }
    }
}

int findEmployeeIndex(char* id) {
    for (int i = 0; i < empCount; i++) {
        if (strcmp(employees[i].id, id) == 0) return i;
    }
    return -1;
}

void formatNumber(long n, char *outStr) {
    if (n == 0) { 
        strcpy(outStr, "0"); 
        return; 
    }
    char temp[50];
    int len = 0, count = 0;
    long num = n;
    while (num > 0) {
        if (count > 0 && count % 3 == 0) temp[len++] = '.';
        temp[len++] = (num % 10) + '0';
        num /= 10;
        count++;
    }
    for (int i = 0; i < len; i++) outStr[i] = temp[len - 1 - i];
    outStr[len] = '\0';
}

void screenLoading() {
    system("cls");
    printf("\n\n\n\n\n");
    TextColor(MAU_CANHBAO);
    printf("\t\t    DANG KHOI DONG HE THONG...\n");
    printf("\t\t    [");
    TextColor(MAU_THANHCONG);
    
    for(int i = 0; i <= 40; i++) {
        printf("#");
        Sleep(15);
    }
    
    printf("] 100%%\n");
    TextColor(MAU_TRANG);
    Sleep(300);
    system("cls");
}

int isValidDate(char* date) {
    if (strlen(date) != 10) return 0;
    if (date[2] != '/' || date[5] != '/') return 0;

    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (!isdigit(date[i])) return 0;
    }
    int day = atoi(date);
    int month = atoi(date + 3);
    int year = atoi(date + 6);
    if (day < 1 || day > 31) return 0;
    if (month < 1 || month > 12) return 0;
    if (year < 1900 || year > 2100) return 0;
    if (day == 31 && (month == 4 || month == 6 || month == 9 || month == 11)) return 0;
    if (month == 2) {
        int isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        if (day > 29) return 0;
        if (day == 29 && !isLeap) return 0;
    }
    return 1;
}

int isDateExist(char* empId, char* date) {
    for (int i = 0; i < timeSheetCount; i++) {
        if (strcmp(timeSheets[i].empId, empId) == 0 &&
            strcmp(timeSheets[i].date, date) == 0) {
            return 1;
        }
    }
    return 0;
}

void AddEmployee() {
    struct Employee nv;
    system("cls");
    TextColor(MAU_CANHBAO); 
    printf("\n\t === THEM NHAN VIEN MOI ===\n"); 
    TextColor(MAU_TRANG);

    while (1) {
        nhapMaNV("\t Nhap Ma NV: ", nv.id, sizeof(nv.id));
        if (findEmployeeIndex(nv.id) != -1) {
            TextColor(MAU_LOI); 
            printf("\t >> Loi: Ma NV '%s' da ton tai!\n", nv.id); 
            TextColor(MAU_TRANG);
        } else {
            break;
        }
    }
    nhapTenNhanVien("\t Nhap Ten NV: ", nv.name, sizeof(nv.name));
    nhapChucVu("\t Nhap Chuc vu: ", nv.position, sizeof(nv.position));
    nv.baseSalary = nhapSoLong("\t Nhap Luong co ban (VND): ");
    nv.workDays = 0;
    printf("\t So ngay cong ban dau: 0 (se duoc tang khi cham cong)\n");
    employees[empCount] = nv;
    empCount++;
    TextColor(MAU_THANHCONG); 
    printf("\t >> Them nhan vien thanh cong!\n"); 
    TextColor(MAU_TRANG);
    Sleep(1000);
}

void UpdateEmployee() {
    char id[10];
    char moneyStr[30];
    system("cls");
    TextColor(MAU_CANHBAO); 
    printf("\n\t === CAP NHAT HO SO NHAN VIEN ===\n"); 
    TextColor(MAU_TRANG);
    
    nhapChuoi("\t Nhap Ma NV can sua: ", id, sizeof(id));
    int index = findEmployeeIndex(id);
    if (index == -1) {
        TextColor(MAU_LOI); 
        printf("\t >> Loi: Khong tim thay nhan vien co ma '%s'!\n", id); 
        TextColor(MAU_TRANG);
        Sleep(1500); 
        return;
    }

    formatNumber(employees[index].baseSalary, moneyStr);
    printf("\t Tim thay: %s | Chuc vu cu: %s | Luong cu: %s | Ngay cong: %d\n",
           employees[index].name, employees[index].position, moneyStr, employees[index].workDays);
    nhapChucVu("\t Nhap Chuc vu MOI: ", employees[index].position, sizeof(employees[index].position));
    employees[index].baseSalary = nhapSoLong("\t Nhap Luong MOI (VND): ");

    TextColor(MAU_THANHCONG); 
    printf("\t >> Cap nhat ho so nhan vien thanh cong.\n"); 
    TextColor(MAU_TRANG);
    Sleep(1000);
}

void DeleteEmployee() {
    char id[10];
    system("cls");
    TextColor(MAU_CANHBAO); 
    printf("\n\t === SA THAI/NGHI VIEC (XOA NHAN VIEN) ===\n"); 
    TextColor(MAU_TRANG);

    nhapChuoi("\t Nhap Ma NV can xoa: ", id, sizeof(id));
    int index = findEmployeeIndex(id);
    if (index == -1) {
        TextColor(MAU_LOI); 
        printf("\t >> Loi: Khong tim thay nhan vien co ma '%s'!\n", id); 
        TextColor(MAU_TRANG);
        Sleep(1500);
        return;
    }
    printf("\n\t Thong tin nhan vien can xoa:\n");
    printf("\t Ma NV: %s\n", employees[index].id);
    printf("\t Ten NV: %s\n", employees[index].name);
    printf("\t Chuc vu: %s\n", employees[index].position);
    printf("\t So ngay cong: %d\n", employees[index].workDays);

    char confirm[10];
    nhapChuoi("\t Ban co CHAC CHAN muon xoa? (nhap 'YES' de xac nhan): ", confirm, sizeof(confirm));

    if (strcmp(confirm, "YES") == 0) {
        for (int i = index; i < empCount - 1; i++) {
            employees[i] = employees[i + 1];
        }
        empCount--;
        int newTimeSheetCount = 0;
        for (int i = 0; i < timeSheetCount; i++) {
            if (strcmp(timeSheets[i].empId, id) != 0) {
                timeSheets[newTimeSheetCount] = timeSheets[i];
                newTimeSheetCount++;
            }
        }
        timeSheetCount = newTimeSheetCount;
        TextColor(MAU_THANHCONG); 
        printf("\t >> Xoa nhan vien %s thanh cong!\n", id); 
        TextColor(MAU_TRANG);
    } else {
        TextColor(MAU_CANHBAO); 
        printf("\t >> Huy thao tac xoa.\n"); 
        TextColor(MAU_TRANG);
    }
    Sleep(1500);
}

void DisplayList() {
    char moneyStr[30];
    int pageSize = 3;
    int totalPages = (empCount + pageSize - 1) / pageSize;
    char input[10];
    
    if (empCount == 0) {
        TextColor(MAU_LOI); 
        printf("\n\t >> Danh sach nhan vien hien dang trong.\n"); 
        TextColor(MAU_TRANG);
        printf("\n\t Nhan Enter de quay lai menu...");
        getchar();
        return;
    }

    int currentPage = 1;

    do {
        system("cls");
        TextColor(MAU_CANHBAO);
        printf("\n\t === DANH SACH NHAN VIEN (Trang %d/%d) ===\n", currentPage, totalPages);
        TextColor(MAU_TRANG);
        TextColor(MAU_CHINH);
        printf("\t +------------+----------------------+-----------------+-----------------+------------+\n");
        printf("\t | %-10s | %-20s | %-15s | %-15s | %-10s |\n",
            "Ma NV", "Ho Ten", "Chuc Vu", "Luong CB", "Ngay Cong");
        printf("\t +------------+----------------------+-----------------+-----------------+------------+\n");
        TextColor(MAU_TRANG);
        int start = (currentPage - 1) * pageSize;
        int end = (start + pageSize < empCount) ? start + pageSize : empCount;
        for (int i = start; i < end; i++) {
            formatNumber(employees[i].baseSalary, moneyStr);
            printf("\t | %-10s | %-20s | %-15s | %-15s | %-10d |\n",
                employees[i].id, employees[i].name, employees[i].position, moneyStr, employees[i].workDays);
            printf("\t +------------+----------------------+-----------------+-----------------+------------+\n");
        }
        
        printf("\n\t Tong so: %d nhan vien\n", empCount);
        TextColor(MAU_CANHBAO);
        printf("\n\t === LUA CHON ===\n");
        printf("\t [N] Trang tiep theo");
        if (currentPage > 1) printf(" | [P] Trang truoc");
        printf(" | [D] Trang dau");
        printf(" | [C] Trang cuoi");
        printf("\n\t [T] Nhap so trang cu the | [Q] Thoat\n");
        
        printf("\t Nhap lua chon: ");
        TextColor(MAU_TRANG);
        
        if (fgets(input, sizeof(input), stdin) == NULL) {
            continue;
        }
        removeNewline(input);
        
        for(int i = 0; input[i]; i++) input[i] = tolower(input[i]);
        if (strcmp(input, "q") == 0) break;
        else if (strcmp(input, "n") == 0) {
            if (currentPage < totalPages) currentPage++;
            else {
                TextColor(MAU_LOI); 
                printf("\t >> Loi: Ban dang o trang cuoi!\n"); 
                TextColor(MAU_TRANG);
                Sleep(800);
            }
        }
        else if (strcmp(input, "p") == 0) {
            if (currentPage > 1) currentPage--;
            else {
                TextColor(MAU_LOI); 
                printf("\t >> Loi: Ban dang o trang dau!\n"); 
                TextColor(MAU_TRANG);
                Sleep(800);
            }
        }
        else if (strcmp(input, "d") == 0) {
            currentPage = 1;
        }
        else if (strcmp(input, "c") == 0) {
            currentPage = totalPages;
        }
        else if (strcmp(input, "t") == 0) {
            char pageInput[10];
            int newPage;
            while(1) {
                printf("\t Nhap so trang (1-%d): ", totalPages);
                if (fgets(pageInput, sizeof(pageInput), stdin) == NULL) {
                    continue;
                }
                removeNewline(pageInput);             
                if (strlen(pageInput) == 0) {
                    TextColor(MAU_LOI); 
                    printf("\t >> Loi: Vui long nhap so trang!\n"); 
                    TextColor(MAU_TRANG);
                    continue;
                }              
                int isValid = 1;
                for(int i = 0; i < strlen(pageInput); i++) {
                    if(!isdigit(pageInput[i])) { 
                        isValid = 0; 
                        break; 
                    }
                }             
                if(!isValid) {
                    TextColor(MAU_LOI); 
                    printf("\t >> Loi: Vui long nhap so nguyen!\n"); 
                    TextColor(MAU_TRANG);
                    continue;
                }              
                newPage = atoi(pageInput);
                if (newPage >= 1 && newPage <= totalPages) {
                    currentPage = newPage;
                    break;
                } else {
                    TextColor(MAU_LOI); 
                    printf("\t >> Loi: So trang khong hop le! Vui long nhap tu 1 den %d\n", totalPages); 
                    TextColor(MAU_TRANG);
                }
            }
        }
        else {
            TextColor(MAU_LOI); 
            printf("\t >> Loi: Lua chon khong hop le!\n"); 
            TextColor(MAU_TRANG);
            Sleep(800);
        }
    } while (1);
}

void SearchEmployee() {
    char searchName[50];
    char tempName[50];
    char tempSearch[50];
    int found = 0;
    char moneyStr[30];

    system("cls");
    TextColor(MAU_CANHBAO); 
    printf("\n\t === TIM KIEM NHAN VIEN THEO TEN ===\n"); 
    TextColor(MAU_TRANG);

    nhapChuoi("\t Nhap ten nhan vien can tim: ", searchName, sizeof(searchName));

    TextColor(MAU_CHINH);
    printf("\n\t %-10s %-20s %-15s %-15s %-10s\n", "Ma NV", "Ho Ten", "Chuc Vu", "Luong CO BAN", "Ngay Cong");
    printf("\t --------------------------------------------------------------------------------\n");
    TextColor(MAU_TRANG);
    
    strcpy(tempSearch, searchName);
    for(int i = 0; tempSearch[i]; i++) {
        tempSearch[i] = tolower(tempSearch[i]);
    }
    for (int i = 0; i < empCount; i++) {
        strcpy(tempName, employees[i].name);
        for(int j = 0; tempName[j]; j++) {
            tempName[j] = tolower(tempName[j]);
        }
        if (strstr(tempName, tempSearch) != NULL) {
            formatNumber(employees[i].baseSalary, moneyStr);
            printf("\t %-10s %-20s %-15s %-15s %-10d\n",
                employees[i].id, employees[i].name, employees[i].position, moneyStr, employees[i].workDays);
            found = 1;
        }
    }
    if (!found) {
        TextColor(MAU_LOI);
        printf("\t >> Khong tim thay nhan vien nao co ten chua '%s'\n", searchName);
        TextColor(MAU_TRANG);
    } else {
        TextColor(MAU_THANHCONG);
        printf("\n\t >> Tim thay nhan vien co ten chua: '%s'\n", searchName);
        TextColor(MAU_TRANG);
    }
    printf("\n\t Nhan Enter de quay lai menu...");
    getchar();
}

void SortEmployees() {
    int choice;
    char buffer[10];

    system("cls");
    TextColor(MAU_CANHBAO); 
    printf("\n\t === SAP XEP DANH SACH THEO LUONG CO BAN ===\n"); 
    TextColor(MAU_TRANG);

    if (empCount == 0) {
        TextColor(MAU_LOI); 
        printf("\n\t >> Danh sach nhan vien hien dang trong. Khong the sap xep.\n"); 
        TextColor(MAU_TRANG);
        Sleep(1500);
        return;
    }

    printf("\t 1. Tang dan\n");
    printf("\t 2. Giam dan\n");
    printf("\t 0. Quay lai\n");

    while(1) {
        TextColor(MAU_CANHBAO);
        printf("\t Nhap lua chon (1, 2, 0): ");
        TextColor(MAU_TRANG);

        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            continue;
        }
        removeNewline(buffer);
        
        if (strlen(buffer) == 0) {
            TextColor(MAU_LOI); 
            printf("\t >> Loi: Vui long nhap lua chon!\n"); 
            TextColor(MAU_TRANG);
            continue;
        }
        
        choice = atoi(buffer);
        
        if (choice == 0 && strcmp(buffer, "0") == 0) break;
        if (choice == 1 || choice == 2) break;
        
        TextColor(MAU_LOI); 
        printf("\t >> Loi: Lua chon khong hop le! Vui long nhap 0, 1 hoac 2\n"); 
        TextColor(MAU_TRANG);
    }

    if (choice == 0) return;

    for (int i = 0; i < empCount - 1; i++) {
        for (int j = 0; j < empCount - i - 1; j++) {
            int shouldSwap = 0;
            if (choice == 1) {
                shouldSwap = employees[j].baseSalary > employees[j + 1].baseSalary;
            } else if (choice == 2) {
                shouldSwap = employees[j].baseSalary < employees[j + 1].baseSalary;
            }

            if (shouldSwap) {
                struct Employee temp = employees[j];
                employees[j] = employees[j + 1];
                employees[j + 1] = temp;
            }
        }
    }

    TextColor(MAU_THANHCONG);
    if (choice == 1) printf("\t >> Da sap xep luong tang dan!\n");
    else if (choice == 2) printf("\t >> Da sap xep luong giam dan!\n");
    TextColor(MAU_TRANG);

    Sleep(1000);
    DisplayList();
}

void TimeKeeping() {
    char empId[20];
    char date[11];
    int statusChoice;
    char statusStr[20];
    
    system("cls");
    TextColor(MAU_CANHBAO);
    printf("\n\t =========================================\n");
    printf("\t          CHAM CONG NGAY\n");
    printf("\t =========================================\n");
    TextColor(MAU_TRANG);
    
    while (1) {
        nhapChuoi("\t Nhap Ma NV: ", empId, sizeof(empId));

        int index = findEmployeeIndex(empId);
        if (index == -1) {
            TextColor(MAU_LOI);
            printf("\t >> Loi: Khong tim thay nhan vien co ma '%s'!\n", empId);
            TextColor(MAU_TRANG);
            Sleep(1500);
            system("cls");
            TextColor(MAU_CANHBAO);
            printf("\n\t =========================================\n");
            printf("\t          CHAM CONG NGAY\n");
            printf("\t =========================================\n");
            TextColor(MAU_TRANG);
            continue;
        }
        break;
    }

    int index = findEmployeeIndex(empId);
    
    TextColor(MAU_CHINH);
    printf("\n\t +------------------------------------------+\n");
    printf("\t |        THONG TIN NHAN VIEN               |\n");
    printf("\t +------------------------------------------+\n");
    TextColor(MAU_TRANG);
    printf("\t | %-12s : %-25s |\n", "Ma NV", employees[index].id);
    printf("\t | %-12s : %-25s |\n", "Ten NV", employees[index].name);
    printf("\t | %-12s : %-25s |\n", "Chuc vu", employees[index].position);
    printf("\t +------------------------------------------+\n\n");
    
    char dateInput[20];
    while (1) {
        printf("\t Nhap ngay cham cong (dd/mm/yyyy): ");
        if (fgets(dateInput, sizeof(dateInput), stdin) == NULL) {
            continue;
        }
        removeNewline(dateInput);
        
        if(strlen(dateInput) == 0) {
            TextColor(MAU_LOI); 
            printf("\t >> Loi: Khong duoc de trong!\n"); 
            TextColor(MAU_TRANG);
            continue;
        }
        
        if (isValidDate(dateInput)) {
            strcpy(date, dateInput);
            break;
        } else {
            TextColor(MAU_LOI);
            printf("\t >> Loi: Dinh dang ngay khong hop le! Su dung dd/mm/yyyy\n");
            TextColor(MAU_TRANG);
        }
    }
    
    if (isDateExist(empId, date)) {
        TextColor(MAU_LOI);
        printf("\t >> Loi: Nhan vien %s da duoc cham cong vao ngay %s!\n", empId, date);
        TextColor(MAU_TRANG);
        Sleep(1500);
        printf("\n\t Nhan Enter de quay lai menu...");
        fflush(stdin);
        getchar();
        return;
    }
    
    if (timeSheetCount >= 1000) {
        TextColor(MAU_LOI);
        printf("\t >> Loi: Bo nho luu tru lich su cham cong da day! (Max 1000)\n");
        TextColor(MAU_TRANG);
        Sleep(1500);
        printf("\n\t Nhan Enter de quay lai menu...");
        fflush(stdin);
        getchar();
        return;
    }
    
    TextColor(MAU_CANHBAO);
    printf("\n\t =========================================\n");
    printf("\t       CHON TRANG THAI CHAM CONG\n");
    printf("\t =========================================\n");
    TextColor(MAU_TRANG);
    printf("\t [1] DI LAM\n");
    printf("\t [2] NGHI LAM\n");
    printf("\t -----------------------------------------\n");
    
    while(1) {
        printf("\t Nhap lua chon (1 hoac 2): ");
        char statusBuffer[10];
        
        if (fgets(statusBuffer, sizeof(statusBuffer), stdin) == NULL) {
            continue;
        }
        removeNewline(statusBuffer);
        
        if (strlen(statusBuffer) == 0) {
            TextColor(MAU_LOI); 
            printf("\t >> Loi: Vui long nhap lua chon!\n"); 
            TextColor(MAU_TRANG);
            continue;
        }
        
        if (strcmp(statusBuffer, "1") == 0) {
            statusChoice = TRANG_THAI_DI_LAM;
            strcpy(statusStr, "DI LAM");
            break;
        } else if (strcmp(statusBuffer, "2") == 0) {
            statusChoice = TRANG_THAI_NGHI_LAM;
            strcpy(statusStr, "NGHI LAM");
            break;
        } else {
            TextColor(MAU_LOI); 
            printf("\t >> Loi: Vui long nhap 1 hoac 2!\n"); 
            TextColor(MAU_TRANG);
        }
    }
    
    if (statusChoice == TRANG_THAI_DI_LAM) {
        employees[index].workDays++;
    }
    
    strcpy(timeSheets[timeSheetCount].empId, empId);
    strcpy(timeSheets[timeSheetCount].date, date);
    timeSheets[timeSheetCount].status = statusChoice;
    timeSheetCount++;
    
    TextColor(MAU_THANHCONG);
    printf("\n\t =========================================\n");
    printf("\t         THONG BAO THANH CONG\n");
    printf("\t =========================================\n");
    printf("\t >> Cham cong NGAY: %s\n", date);
    printf("\t >> Cho nhan vien: %s\n", employees[index].name);
    printf("\t >> Trang thai: %s\n", statusStr);
    
    if (statusChoice == TRANG_THAI_DI_LAM) {
        printf("\t >> So ngay cong hien tai: %d\n", employees[index].workDays);
    }
    
    printf("\t =========================================\n");
    TextColor(MAU_TRANG);
    
    printf("\n\t Nhan Enter de quay lai menu...");
    fflush(stdin);
    getchar();
}

void ViewWorkReport() {
    char id[20];
    char monthInput[10];
    char yearInput[10];
    char targetMonth[3], targetYear[5];
    int month, year;
    int count = 0;
    char moneyStr[30];

    system("cls");
    TextColor(MAU_CANHBAO); 
    printf("\n\t\t\t\t=============================================\n");
    printf("\t\t\t\t|  BANG CONG THEO THANG/NAM NHAN VIEN       |\n");
    printf("\t\t\t\t=============================================\n");
    TextColor(MAU_TRANG);
    nhapChuoi("\t\t\t\t Nhap Ma NV: ", id, sizeof(id));

    int index = findEmployeeIndex(id);
    if (index == -1) {
        TextColor(MAU_LOI); 
        printf("\n\t\t\t\t >> Loi: Khong tim thay nhan vien co ma '%s'!\n", id); 
        TextColor(MAU_TRANG);
        Sleep(1500); 
        return;
    }
    while (1) {
        printf("\t\t\t\t Nhap thang (1-12): ");
        if (fgets(monthInput, sizeof(monthInput), stdin) == NULL) {
            continue;
        }
        removeNewline(monthInput);
        
        if(strlen(monthInput) == 0) {
            TextColor(MAU_LOI); 
            printf("\t\t\t\t >> Loi: Khong duoc de trong!\n"); 
            TextColor(MAU_TRANG);
            continue;
        }
        int isValid = 1;
        for(int i = 0; i < strlen(monthInput); i++) {
            if(!isdigit(monthInput[i])) { 
                isValid = 0; 
                break; 
            }
        }
        
        if(!isValid) {
            TextColor(MAU_LOI);
            printf("\t\t\t\t >> Loi: Thang phai la so!\n");
            TextColor(MAU_TRANG);
            continue;
        }
        
        month = atoi(monthInput);
        if (month < 1 || month > 12) {
            TextColor(MAU_LOI);
            printf("\t\t\t\t >> Loi: Thang phai tu 1 den 12!\n");
            TextColor(MAU_TRANG);
            continue;
        }
        
        sprintf(targetMonth, "%02d", month);
        break;
    }
    while (1) {
        printf("\t\t\t\t Nhap nam (2000-2100): ");
        if (fgets(yearInput, sizeof(yearInput), stdin) == NULL) {
            continue;
        }
        removeNewline(yearInput);
        
        if(strlen(yearInput) == 0) {
            TextColor(MAU_LOI); 
            printf("\t\t\t\t >> Loi: Khong duoc de trong!\n"); 
            TextColor(MAU_TRANG);
            continue;
        }
        int isValid = 1;
        for(int i = 0; i < strlen(yearInput); i++) {
            if(!isdigit(yearInput[i])) { 
                isValid = 0; 
                break; 
            }
        }
        
        if(!isValid) {
            TextColor(MAU_LOI);
            printf("\t\t\t\t >> Loi: Nam phai la so!\n");
            TextColor(MAU_TRANG);
            continue;
        }
        
        year = atoi(yearInput);
        if (year < 2000 || year > 2100) {
            TextColor(MAU_LOI);
            printf("\t\t\t\t >> Loi: Nam phai tu 2000 den 2100!\n");
            TextColor(MAU_TRANG);
            continue;
        }
        
        sprintf(targetYear, "%04d", year);
        break;
    }
    TextColor(MAU_CHINH);
    printf("\n\t\t\t\t +-------------------------------------------------------+\n");
    printf("\t\t\t\t |          THONG TIN NHAN VIEN                          |\n");
    printf("\t\t\t\t +-------------------------------------------------------+\n");
    TextColor(MAU_TRANG);
    printf("\t\t\t\t | %-25s : %-25s |\n", "Ma NV", employees[index].id);
    printf("\t\t\t\t | %-25s : %-25s |\n", "Ho Ten", employees[index].name);
    printf("\t\t\t\t | %-25s : %-25s |\n", "Chuc vu", employees[index].position);
    formatNumber(employees[index].baseSalary, moneyStr);
    printf("\t\t\t\t | %-25s : %-25s |\n", "Luong Co Ban (1 ngay)", moneyStr);
    printf("\t\t\t\t +-------------------------------------------------------+\n");
    TextColor(MAU_CHINH);
    printf("\n\t\t\t\t         LICH SU CHAM CONG THANG %02d/%04d\n", month, year);
    printf("\t\t\t\t +-------+---------------+---------------+\n");
    printf("\t\t\t\t | %-5s | %-13s | %-13s |\n", "STT", "Ngay", "Trang thai");
    printf("\t\t\t\t +-------+---------------+---------------+\n");
    TextColor(MAU_TRANG);
    
    count = 0;
    int diLamCount = 0;
    int nghiLamCount = 0;
    
    for (int i = 0; i < timeSheetCount; i++) {
        if (strcmp(timeSheets[i].empId, id) == 0) {
            char checkMonth[3], checkYear[5];
            strncpy(checkMonth, timeSheets[i].date + 3, 2); 
            checkMonth[2] = '\0';
            strncpy(checkYear, timeSheets[i].date + 6, 4); 
            checkYear[4] = '\0';
            
            if (strcmp(checkMonth, targetMonth) == 0 && strcmp(checkYear, targetYear) == 0) {
                printf("\t\t\t\t | %-5d | %-13s | ", count + 1, timeSheets[i].date);
                
                if (timeSheets[i].status == TRANG_THAI_DI_LAM) {
                    TextColor(MAU_THANHCONG);
                    printf("%-13s", "DA DI LAM");
                    diLamCount++;
                } else {
                    TextColor(MAU_LOI);
                    printf("%-13s", "NGHI LAM");
                    nghiLamCount++;
                }
                
                TextColor(MAU_TRANG);
                printf(" |\n");
                printf("\t\t\t\t +-------+---------------+---------------+\n");
                
                count++;
            }
        }
    }
    if (count == 0) {
        printf("\t\t\t\t | %-45s |\n", "   Khong co du lieu cham cong   ");
        printf("\t\t\t\t +-----------------------------------------------+\n");
    } 
    TextColor(MAU_CHINH);
    printf("\n\t\t\t\t +-------------------------------------------------------+\n");
    printf("\t\t\t\t |          TONG KET CHAM CONG THANG %02d/%04d             |\n", month, year);
    printf("\t\t\t\t +-------------------------------------------------------+\n");
    TextColor(MAU_TRANG);
    
    printf("\t\t\t\t | %-30s : ", "So ngay DI LAM");
    TextColor(MAU_THANHCONG);
    printf("%-20d", diLamCount);
    TextColor(MAU_TRANG);
    printf(" |\n");
    
    printf("\t\t\t\t | %-30s : ", "So ngay NGHI LAM");
    TextColor(MAU_LOI);
    printf("%-20d", nghiLamCount);
    TextColor(MAU_TRANG);
    printf(" |\n");
    
    printf("\t\t\t\t +-------------------------------------------------------+\n");
    
    if (count == 0) {
        TextColor(MAU_CANHBAO);
        printf("\n\t\t\t\t >> Khong co lich su cham cong trong thang %02d/%04d\n", month, year);
        TextColor(MAU_TRANG);
    }
    printf("\n\n\t\t\t\t Nhan Enter de quay lai menu...");
    while(getchar() != '\n'); 
}
