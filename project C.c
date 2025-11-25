#include <stdio.h>
#include <string.h>

#define MAX_PATIENTS 100
#define MAX_RECORDS 1000

int main() {
    int choice;
    char temp[10];
    
    printf("=== HE THONG QUAN LY BENH NHAN PHONG KHAM ===\n");
    
    while (1) {
    	system("cls");
        printf("\n============================== MENU CHINH ==============================\n");
        printf("1. F01 - Tiep nhan benh nhan moi\n");
        printf("2. F02 - Cap nhat thong tin benh nhan\n");
        printf("3. Hien thi toan bo danh sach benh nhan\n");
        printf("0. Thoat chuong trinh\n");
        printf("Lua chon cua ban: ");
        
        fgets(temp, sizeof(temp), stdin);
        if (sscanf(temp, "%d", &choice) != 1) {
            printf("LOI: Vui long nhap so!\n");
            continue;
        }
        
        switch (choice) {
            case 1:
                addNewPatient();
                break;
            case 2:
                updatePatientInfo();
                break;
            case 3:
                displayAllPatients();
                break;
            case 0:
                printf("Cam on ban da su dung chuong trinh!\n");
                return 0;
            default:
                printf("LOI: Lua chon khong hop le!\n");
                break;
        }
    }
    
    return 0;
}

struct Patient {
    char cardId[10];       
    char name[50];         
    char phone[15];         
    double debt;            
    int visitDays;         
};

struct Record {
    char recId[20];         
    char cardId[10];        
    char date[20];          
    char status[20];        
};

struct Patient patients[MAX_PATIENTS];
struct Record records[MAX_RECORDS];
int patientCount = 0;
int recordCount = 0;
int isStringEmpty(char str[]);
int isPhoneValid(char phone[]);
int isCardIdExist(char cardId[]);
int findPatientPosition(char cardId[]);
void removeNewline(char* str);
void displayAllPatients();
void addNewPatient();
void updatePatientInfo();


int isStringEmpty(char str[]) {
    if (strlen(str) == 0) {
        return 1;
    }
    return 0;
}

int isPhoneValid(char phone[]) {
    int i;
    for (i = 0; phone[i] != '\0'; i++) {
        if (phone[i] < '0' || phone[i] > '9') {
            return 0;
        }
    }
    return 1;
}

int isCardIdExist(char cardId[]) {
    int i;
    for (i = 0; i < patientCount; i++) {
        if (strcmp(patients[i].cardId, cardId) == 0) {
            return 1;
        }
    }
    return 0;
}

int findPatientPosition(char cardId[]) {
    int i;
    for (i = 0; i < patientCount; i++) {
        if (strcmp(patients[i].cardId, cardId) == 0) {
            return i;
        }
    }
    return -1;
}

void removeNewline(char* str) {
    int len = strlen(str);
    if (len > 0 && str[len-1] == '\n') {
        str[len-1] = '\0';
    }
}

void displayAllPatients() {
    int i;
    
    printf("\n");
    printf("+----------+--------------------------------------------------+---------------+---------------+-----------+\n");
    printf("| %-8s | %-48s | %-13s | %-11s | %-9s |\n", 
           "MA SO", "HO TEN", "SO DIEN THOAI", "CONG NO", "SO NGAY");
    printf("+----------+--------------------------------------------------+---------------+---------------+-----------+\n");
    
    if (patientCount == 0) {
        printf("| %-91s |\n", "DANH SACH RONG");
        printf("+----------+--------------------------------------------------+---------------+---------------+-----------+\n");
        return;
    }
    
    for (i = 0; i < patientCount; i++) {
        printf("| %-8s | %-48s | %-13s | %11.2f | %9d |\n", 
               patients[i].cardId,
               patients[i].name,
               patients[i].phone,
               patients[i].debt,
               patients[i].visitDays);
    }
    printf("+----------+--------------------------------------------------+---------------+---------------+-----------+\n");
    printf("Tong so benh nhan: %d\n", patientCount);
}

void addNewPatient() {
    struct Patient newPatient;
    char temp[100];
    
    printf("\n=== TIEP NHAN BENH NHAN MOI ===\n");
    
    if (patientCount >= MAX_PATIENTS) {
        printf("LOI: Danh sach benh nhan da day!\n");
        return;
    }
    
    printf("\nDANH SACH HIEN TAI:\n");
    displayAllPatients();
    
    while (1) {
        printf("\nNhap ma ho so/CCCD (toi da 9 ky tu): ");
        fgets(newPatient.cardId, sizeof(newPatient.cardId), stdin);
        removeNewline(newPatient.cardId);
        
        if (isStringEmpty(newPatient.cardId)) {
            printf("LOI: Ma ho so khong duoc de trong!\n");
        } else if (isCardIdExist(newPatient.cardId)) {
            printf("LOI: Ma ho so '%s' da ton tai!\n", newPatient.cardId);
        } else {
            break;
        }
    }

    while (1) {
        printf("Nhap ten benh nhan: ");
        fgets(newPatient.name, sizeof(newPatient.name), stdin);
        removeNewline(newPatient.name);
        
        if (isStringEmpty(newPatient.name)) {
            printf("LOI: Ten benh nhan khong duoc de trong!\n");
        } else {
            break;
        }
    }
    
    while (1) {
        printf("Nhap so dien thoai: ");
        fgets(newPatient.phone, sizeof(newPatient.phone), stdin);
        removeNewline(newPatient.phone);
        
        if (isStringEmpty(newPatient.phone)) {
            printf("LOI: So dien thoai khong duoc de trong!\n");
        } else if (!isPhoneValid(newPatient.phone)) {
            printf("LOI: So dien thoai chi duoc chua ky tu so!\n");
        } else {
            break;
        }
    }
    
    while (1) {
        printf("Nhap cong no: ");
        fgets(temp, sizeof(temp), stdin);
        
        if (sscanf(temp, "%lf", &newPatient.debt) != 1) {
            printf("LOI: Cong no phai la so!\n");
        } else if (newPatient.debt <= 0) {
            printf("LOI: Cong no phai lon hon 0!\n");
        } else {
            break;
        }
    }
    
    newPatient.visitDays = 0;
    
    patients[patientCount] = newPatient;
    patientCount++;
    
    printf("\nTHEM BENH NHAN THANH CONG!\n");
    
    printf("\nDANH SACH SAU KHI THEM:\n");
    displayAllPatients();
}

void updatePatientInfo() {
    char cardId[10];
    char temp[100];
    int position;
    int choice;
    
    printf("\n=== CAP NHAT THONG TIN BENH NHAN ===\n");
    
    printf("\nDANH SACH HIEN TAI:\n");
    displayAllPatients();
    
    if (patientCount == 0) {
        printf("Khong co benh nhan nao de cap nhat!\n");
        return;
    }
    
    printf("\nNhap ma ho so can cap nhat: ");
    fgets(cardId, sizeof(cardId), stdin);
    removeNewline(cardId);
    
    position = findPatientPosition(cardId);
    if (position == -1) {
        printf("LOI: Khong tim thay benh nhan voi ma so: %s\n", cardId);
        return;
    }
    
    printf("\nTim thay benh nhan:\n");
    printf("+----------+--------------------------------------------------+---------------+---------------+-----------+\n");
    printf("| %-8s | %-48s | %-13s | %-11s | %-9s |\n", 
           "MA SO", "HO TEN", "SO DIEN THOAI", "CONG NO", "SO NGAY");
    printf("+----------+--------------------------------------------------+---------------+---------------+-----------+\n");
    printf("| %-8s | %-48s | %-13s | %11.2f | %9d |\n", 
           patients[position].cardId,
           patients[position].name,
           patients[position].phone,
           patients[position].debt,
           patients[position].visitDays);
    printf("+----------+--------------------------------------------------+---------------+---------------+-----------+\n");
    
    while (1) {
        printf("\n--- CHON THONG TIN CAN CAP NHAT ---\n");
        printf("1. Cap nhat ten benh nhan\n");
        printf("2. Cap nhat so dien thoai\n");
        printf("3. Cap nhat cong no\n");
        printf("0. Thoat cap nhat\n");
        printf("Lua chon cua ban: ");
        
        fgets(temp, sizeof(temp), stdin);
        if (sscanf(temp, "%d", &choice) != 1) {
            printf("LOI: Vui long nhap so!\n");
            continue;
        }
        
        if (choice == 0) {
            break;
        }
        
        switch (choice) {
            case 1: {
                char newName[50];
                printf("Nhap ten moi: ");
                fgets(newName, sizeof(newName), stdin);
                removeNewline(newName);
                
                if (isStringEmpty(newName)) {
                    printf("LOI: Ten khong duoc de trong!\n");
                } else {
                    strcpy(patients[position].name, newName);
                    printf("Da cap nhat ten thanh cong!\n");
                    printf("\nDANH SACH SAU KHI CAP NHAT:\n");
                    displayAllPatients();
                }
                break;
            }
            
            case 2: {
                char newPhone[15];
                printf("Nhap so dien thoai moi: ");
                fgets(newPhone, sizeof(newPhone), stdin);
                removeNewline(newPhone);
                
                if (isStringEmpty(newPhone)) {
                    printf("LOI: So dien thoai khong duoc de trong!\n");
                } else if (!isPhoneValid(newPhone)) {
                    printf("LOI: So dien thoai chi duoc chua ky tu so!\n");
                } else {
                    strcpy(patients[position].phone, newPhone);
                    printf("Da cap nhat so dien thoai thanh cong!\n");
                    printf("\nDANH SACH SAU KHI CAP NHAT:\n");
                    displayAllPatients();
                }
                break;
            }
            
            case 3: {
                double newDebt;
                printf("Nhap cong no moi: ");
                fgets(temp, sizeof(temp), stdin);
                
                if (sscanf(temp, "%lf", &newDebt) != 1) {
                    printf("LOI: Cong no phai la so!\n");
                } else if (newDebt <= 0) {
                    printf("LOI: Cong no phai lon hon 0!\n");
                } else {
                    patients[position].debt = newDebt;
                    printf("Da cap nhat cong no thanh cong!\n");
                    printf("\nDANH SACH SAU KHI CAP NHAT:\n");
                    displayAllPatients();
                }
                break;
            }
            
            default: {
                printf("LOI: Lua chon khong hop le!\n");
                break;
            }
        }
    }
    
    printf("Ket thuc cap nhat thong tin benh nhan.\n");
}


