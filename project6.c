#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

struct Patient {
    char patientId[10];
    char name[50];
    char phone[15];
    double debt;
    int visitDays;
};

struct Record {
    char recordId[10];
    char patientId[10];
    char visitDate[20];
    char status[20];
};

struct Record dsRecord[100];
int soRecord = 0;
struct Patient patientList[100];
int patientCount = 0;
struct Patient dischargedList[100];
int dischargedCount = 0;

// --- CAC HAM TIEN ICH ---

int isNumber(const char s[]) {
    size_t len = strlen(s);
    if (len == 0) return 0;
    for (size_t i = 0; i < len; i++) {
        if (!isdigit(s[i])) return 0;
    }
    return 1;
}

int isValidNumberString(const char s[]) {
    int len = strlen(s);
    if (len == 0) return 0;
    int dotCount = 0;
    for (int i = 0; i < len; i++) {
        if (s[i] == '.') {
            dotCount++;
            if (dotCount > 1 || i == 0 || i == len - 1) return 0;
        } else if (!isdigit(s[i])) return 0;
    }
    return 1;
}

void trimSpaces(char *str) {
    int i = 0, j = 0;
    int len = strlen(str);
    int spaceFlag = 0;
    while (str[i] == ' ') i++;
    for (; i < len; i++) {
        if (str[i] != ' ') {
            str[j++] = str[i];
            spaceFlag = 0;
        } else if (spaceFlag == 0) {
            str[j++] = ' ';
            spaceFlag = 1;
        }
    }
    if (j > 0 && str[j-1] == ' ') j--;
    str[j] = '\0';
}

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) str[i] = tolower((unsigned char)str[i]);
}

void inputString(char *str, char message[], int size) {
    do {
        printf("%s: ", message);
        if (fgets(str, size, stdin) == NULL) str[0] = '\0';
        else str[strcspn(str, "\n")] = '\0';
        trimSpaces(str);
        if (strlen(str) == 0) printf("Khong duoc de trong! Nhap lai.\n");
        else break;
    } while (1);
}

int patientIdExists(const char id[]) {
    for (int i = 0; i < patientCount; i++) 
        if (strcmp(patientList[i].patientId, id) == 0) return 1;
    return 0;
}

int phoneExists(const char phone[]) {
    for (int i = 0; i < patientCount; i++) 
        if (strcmp(patientList[i].phone, phone) == 0) return 1;
    return 0;
}

int dischargedExists(const char id[]) {
    for (int i = 0; i < dischargedCount; i++) 
        if (strcmp(dischargedList[i].patientId, id) == 0) return 1;
    return 0;
}

// --- CAC CHUC NANG CHINH ---

void addPatient() {
    if (patientCount >= 100) { printf("Danh sach da day!\n"); return; }
    struct Patient p;
    do {
        inputString(p.patientId, "Nhap ma benh nhan (so)", sizeof(p.patientId));
        if (!isNumber(p.patientId)) { printf("Ma phai la so!\n"); continue; }
        if (patientIdExists(p.patientId)) { printf("Ma da ton tai!\n"); continue; }
        break;
    } while (1);

    inputString(p.name, "Nhap ten benh nhan", sizeof(p.name));
    toLowerCase(p.name);

    do {
        inputString(p.phone, "Nhap SDT (10 so)", sizeof(p.phone));
        if (strlen(p.phone) != 10 || !isNumber(p.phone)) { printf("SDT khong hop le!\n"); continue; }
        if (phoneExists(p.phone)) { printf("SDT da ton tai!\n"); continue; }
        break;
    } while (1);

    char buffer[50];
    do {
        inputString(buffer, "Nhap cong no", sizeof(buffer));
        if (isValidNumberString(buffer)) {
            p.debt = atof(buffer);
            break;
        }
        printf("Gia tri khong hop le!\n");
    } while (1);

    p.visitDays = 0;
    patientList[patientCount++] = p;
    printf("Them thanh cong!\n");
}

void updatePatient() {
    char id[10];
    int index = -1;
    inputString(id, "Nhap ma BN can cap nhat (0 de huy)", sizeof(id));
    if (strcmp(id, "0") == 0) return;

    for (int i = 0; i < patientCount; i++) {
        if (strcmp(patientList[i].patientId, id) == 0) { index = i; break; }
    }

    if (index == -1) { printf("Khong tim thay!\n"); return; }
    if (dischargedExists(id)) { printf("BN da xuat vien, khong the sua!\n"); return; }

    int choice;
    do {
        printf("\n1. Sua Ten | 2. Sua SDT | 3. Sua Cong no | 0. Thoat\nChon: ");
        scanf("%d", &choice); getchar();
        if (choice == 1) {
            inputString(patientList[index].name, "Nhap ten moi", 50);
            toLowerCase(patientList[index].name);
        } else if (choice == 2) {
            inputString(patientList[index].phone, "Nhap SDT moi", 15);
        } else if (choice == 3) {
            printf("Nhap cong no moi: "); scanf("%lf", &patientList[index].debt); getchar();
        }
    } while (choice != 0);
}

void dischargePatient() {
    char id[10];
    inputString(id, "Nhap ma BN xuat vien", sizeof(id));
    int index = -1;
    for (int i = 0; i < patientCount; i++) {
        if (strcmp(patientList[i].patientId, id) == 0) { index = i; break; }
    }
    if (index == -1) { printf("Khong tim thay!\n"); return; }
    if (patientList[index].debt > 0) {
        printf("Con no %.2f, khong the xuat vien!\n", patientList[index].debt);
        return;
    }
    dischargedList[dischargedCount++] = patientList[index];
    for (int i = index; i < patientCount - 1; i++) patientList[i] = patientList[i+1];
    patientCount--;
    printf("Xuat vien thanh cong!\n");
}

void displayList() {
    if (patientCount == 0) { printf("Danh sach trong!\n"); return; }
    printf("\n%-10s %-25s %-15s %-10s %-10s\n", "MaBN", "Ten", "SDT", "CongNo", "SoKham");
    for (int i = 0; i < patientCount; i++) {
        printf("%-10s %-25s %-15s %-10.2f %-10d\n", 
            patientList[i].patientId, patientList[i].name, patientList[i].phone, 
            patientList[i].debt, patientList[i].visitDays);
    }
}

void PatientSearch() {
    char key[50];
    inputString(key, "Nhap ten hoac ID can tim", sizeof(key));
    toLowerCase(key);
    int found = 0;
    for (int i = 0; i < patientCount; i++) {
        char tempName[50]; strcpy(tempName, patientList[i].name); toLowerCase(tempName);
        if (strstr(tempName, key) || strstr(patientList[i].patientId, key)) {
            printf("Tim thay: %s - %s\n", patientList[i].patientId, patientList[i].name);
            found = 1;
        }
    }
    if (!found) printf("Khong tim thay ket qua.\n");
}

void sort() {
    int choice;
    printf("1. No Tang | 2. No Giam: ");
    scanf("%d", &choice); getchar();
    for (int i = 0; i < patientCount - 1; i++) {
        for (int j = i + 1; j < patientCount; j++) {
            if ((choice == 1 && patientList[i].debt > patientList[j].debt) ||
                (choice == 2 && patientList[i].debt < patientList[j].debt)) {
                struct Patient temp = patientList[i];
                patientList[i] = patientList[j];
                patientList[j] = temp;
            }
        }
    }
    printf("Da sap xep!\n");
    displayList();
}

// --- QUAN LY KHAM BENH ---

int isLeapYear(int y) { return (y % 400 == 0) || (y % 4 == 0 && y % 100 != 0); }
int validDate(int d, int m, int y) {
    if (y < 1 || m < 1 || m > 12 || d < 1) return 0;
    int maxD = 31;
    if (m == 4 || m == 6 || m == 9 || m == 11) maxD = 30;
    else if (m == 2) maxD = isLeapYear(y) ? 29 : 28;
    return d <= maxD;
}

void RecordExamination() {
    char id[10], date[20], status[50];
    inputString(id, "Nhap ma BN kham", sizeof(id));
    int index = -1;
    for (int i = 0; i < patientCount; i++) {
        if (strcmp(patientList[i].patientId, id) == 0) { index = i; break; }
    }
    if (index == -1) { printf("Khong tim thay!\n"); return; }

    int d, m, y;
    do {
        inputString(date, "Ngay kham (dd/mm/yyyy)", sizeof(date));
        if (sscanf(date, "%d/%d/%d", &d, &m, &y) == 3 && validDate(d, m, y)) break;
        printf("Ngay khong hop le!\n");
    } while (1);

    inputString(status, "Trang thai", sizeof(status));
    
    struct Record r;
    sprintf(r.recordId, "REC%03d", soRecord + 1);
    strcpy(r.patientId, id); strcpy(r.visitDate, date); strcpy(r.status, status);
    dsRecord[soRecord++] = r;
    patientList[index].visitDays++;
    printf("Ghi nhan thanh cong!\n");
}

void SeeHistory() {
    char id[10];
    inputString(id, "Nhap ma BN xem lich su", sizeof(id));
    printf("--- LICH SU KHAM ---\n");
    for (int i = 0; i < soRecord; i++) {
        if (strcmp(dsRecord[i].patientId, id) == 0) {
            printf("%s | %s | %s\n", dsRecord[i].recordId, dsRecord[i].visitDate, dsRecord[i].status);
        }
    }
}

int main() {
    int mainChoice;
    do {
        printf("\n1. Quan ly ho so | 2. Quan ly kham | 0. Thoat\nChon: ");
        if (scanf("%d", &mainChoice) != 1) { getchar(); continue; }
        getchar();
        if (mainChoice == 1) {
            int c;
            do {
                printf("\n1.Them 2.Sua 3.XuatVien 4.Xem 5.Tim 6.Sort 0.Back\nChon: ");
                scanf("%d", &c); getchar();
                if (c == 1) addPatient(); else if (c == 2) updatePatient();
                else if (c == 3) dischargePatient(); else if (c == 4) displayList();
                else if (c == 5) PatientSearch(); else if (c == 6) sort();
                if (c == 0) break;
            } while (1);
        } else if (mainChoice == 2) {
            int c;
            do {
                printf("\n7.GhiNhan 8.LichSu 0.Back\nChon: ");
                scanf("%d", &c); getchar();
                if (c == 7) RecordExamination(); else if (c == 8) SeeHistory();
                if (c == 0) break;
            } while (1);
        }
    } while (mainChoice != 0);
    return 0;
}
