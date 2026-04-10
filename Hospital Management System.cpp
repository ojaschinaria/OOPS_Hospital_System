#include <iostream>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

using namespace std;

#define MAX_RECORDS 100

class PersonData {
public:
    char name[50];
    char id[10];
    int age;
};

class Patient : public PersonData {
public:
    char disease[30];
    double bill;
};

class Staff : public PersonData {
public:
    char role[20];
    char department[20];
};

class Doctor : public Staff {
public:
    char specialization[30];
    int experience;
};

class Appointment {
public:
    char apptId[10];
    char patientId[10];
    char doctorId[10]; 
    char staffId[10];  
    char date[15];
    char time[10];     
    char status[15];  
};

void clearBuf() {
    while (cin.get() != '\n');
}

void checkNum(int &var) {
    while (!(cin >> var)) {
        cout << "Error: Numeric input expected. Try again: ";
        cin.clear();
        clearBuf();
    }
}

void checkDouble(double &var) {
    while (!(cin >> var)) {
        cout << "Error: Decimal value expected. Try again: ";
        cin.clear();
        clearBuf();
    }
}

class Hospital {
private:
    Patient patients[MAX_RECORDS];
    Staff staffList[MAX_RECORDS];
    Doctor doctors[MAX_RECORDS];
    Appointment appointments[MAX_RECORDS];

    int pCount;
    int sCount;
    int dCount;
    int aCount;

    const char* pFile = "patients.dat";
    const char* sFile = "staff.dat";
    const char* dFile = "doctors.dat";
    const char* aFile = "appointments.dat";

    bool patientExists(const char* id) {
        for (int i = 0; i < pCount; i++) {
            if (strcmp(patients[i].id, id) == 0) {
                return true;
            }
        }
        return false;
    }

    bool doctorExists(const char* id) {
        for (int i = 0; i < dCount; i++) {
            if (strcmp(doctors[i].id, id) == 0) {
                return true;
            }
        }
        return false;
    }

    bool staffExists(const char* id) {
        for (int i = 0; i < sCount; i++) {
            if (strcmp(staffList[i].id, id) == 0) {
                return true;
            }
        }
        return false;
    }

public:
    Hospital() {
        pCount = 0;
        sCount = 0;
        dCount = 0;
        aCount = 0;
        loadData();
    }

    void loadData() { 
        FILE* fp;
        
        fp = fopen(pFile, "rb");
        if (fp != NULL) { 
            fread(&pCount, sizeof(int), 1, fp); 
            fread(patients, sizeof(Patient), pCount, fp); 
            fclose(fp); 
        }
        
        fp = fopen(sFile, "rb");
        if (fp != NULL) { 
            fread(&sCount, sizeof(int), 1, fp); 
            fread(staffList, sizeof(Staff), sCount, fp); 
            fclose(fp); 
        }
        
        fp = fopen(dFile, "rb");
        if (fp != NULL) { 
            fread(&dCount, sizeof(int), 1, fp); 
            fread(doctors, sizeof(Doctor), dCount, fp); 
            fclose(fp); 
        }

        fp = fopen(aFile, "rb");
        if (fp != NULL) { 
            fread(&aCount, sizeof(int), 1, fp); 
            fread(appointments, sizeof(Appointment), aCount, fp); 
            fclose(fp); 
        }
    }

    void saveData() {
        FILE* fp;
        
        fp = fopen(pFile, "wb");
        if (fp != NULL) { 
            fwrite(&pCount, sizeof(int), 1, fp); 
            fwrite(patients, sizeof(Patient), pCount, fp); 
            fclose(fp); 
        }
        
        fp = fopen(sFile, "wb");
        if (fp != NULL) { 
            fwrite(&sCount, sizeof(int), 1, fp); 
            fwrite(staffList, sizeof(Staff), sCount, fp); 
            fclose(fp); 
        }
        
        fp = fopen(dFile, "wb");
        if (fp != NULL) { 
            fwrite(&dCount, sizeof(int), 1, fp); 
            fwrite(doctors, sizeof(Doctor), dCount, fp); 
            fclose(fp); 
        }

        fp = fopen(aFile, "wb");
        if (fp != NULL) { 
            fwrite(&aCount, sizeof(int), 1, fp); 
            fwrite(appointments, sizeof(Appointment), aCount, fp); 
            fclose(fp); 
        }
        
        cout << "System: All data saved successfully." << endl;
    }

    void addPatient() {
        if (pCount >= MAX_RECORDS) { 
            cout << "Error: Patient database full." << endl; 
            return; 
        }
        
        clearBuf(); 
        cout << "Enter Name: "; 
        cin.getline(patients[pCount].name, 50);
        
        cout << "Enter ID: "; 
        cin.getline(patients[pCount].id, 10);
        
        cout << "Enter Age: "; 
        checkNum(patients[pCount].age);
        
        clearBuf();
        cout << "Enter Disease: "; 
        cin.getline(patients[pCount].disease, 30);
        
        patients[pCount].bill = 0.0;
        pCount++;
    }

    void addStaff() {
        if (sCount >= MAX_RECORDS) { 
            cout << "Error: Staff database full." << endl; 
            return; 
        }
        
        clearBuf();
        cout << "Enter Name: "; 
        cin.getline(staffList[sCount].name, 50);
        
        cout << "Enter ID: "; 
        cin.getline(staffList[sCount].id, 10);
        
        cout << "Enter Age: "; 
        checkNum(staffList[sCount].age);
        
        clearBuf();
        cout << "Enter Role: "; 
        cin.getline(staffList[sCount].role, 20);
        
        cout << "Enter Dept: "; 
        cin.getline(staffList[sCount].department, 20);
        
        sCount++;
    }

    void addDoctor() {
        if (dCount >= MAX_RECORDS) { 
            cout << "Error: Doctor database full." << endl; 
            return; 
        }
        
        clearBuf();
        cout << "Enter Name: "; 
        cin.getline(doctors[dCount].name, 50);
        
        cout << "Enter ID: "; 
        cin.getline(doctors[dCount].id, 10);
        
        cout << "Enter Age: "; 
        checkNum(doctors[dCount].age);
        
        clearBuf();
        strcpy(doctors[dCount].role, "Doctor");
        
        cout << "Enter Dept: "; 
        cin.getline(doctors[dCount].department, 20);
        
        cout << "Enter Specialization: "; 
        cin.getline(doctors[dCount].specialization, 30);
        
        cout << "Enter Experience (Years): "; 
        checkNum(doctors[dCount].experience);
        
        dCount++;
    }

    void bookAppointment() {
        if (aCount >= MAX_RECORDS) { 
            cout << "Error: Appointment database full." << endl; 
            return; 
        }
        
        clearBuf();
        
        cout << "Enter Patient ID: "; 
        cin.getline(appointments[aCount].patientId, 10);
        if (patientExists(appointments[aCount].patientId) == false) {
            cout << "Error: Patient ID '" << appointments[aCount].patientId << "' does not exist. Appointment rejected." << endl;
            return;
        }

        cout << "Enter Doctor ID: "; 
        cin.getline(appointments[aCount].doctorId, 10);
        if (doctorExists(appointments[aCount].doctorId) == false) {
            cout << "Error: Doctor ID '" << appointments[aCount].doctorId << "' does not exist. Appointment rejected." << endl;
            return;
        }

        cout << "Enter Assisting Staff ID: "; 
        cin.getline(appointments[aCount].staffId, 10);
        if (staffExists(appointments[aCount].staffId) == false) {
            cout << "Error: Staff ID '" << appointments[aCount].staffId << "' does not exist. Appointment rejected." << endl;
            return;
        }

        cout << "Enter Date (DD/MM/YYYY): "; 
        cin.getline(appointments[aCount].date, 15);
        
        cout << "Enter Time (HH:MM AM/PM): "; 
        cin.getline(appointments[aCount].time, 10);
        
        strcpy(appointments[aCount].status, "Scheduled");
        sprintf(appointments[aCount].apptId, "AP%d", 100 + aCount);
        
        cout << "Success: Appointment booked with ID " << appointments[aCount].apptId << endl;
        aCount++;
    }

    void markApptCompleted() {
        char searchId[10];
        clearBuf();
        cout << "Enter Appointment ID to mark as completed: "; 
        cin.getline(searchId, 10);

        for (int i = 0; i < aCount; i++) {
            if (strcmp(appointments[i].apptId, searchId) == 0) {
                if (strcmp(appointments[i].status, "Completed") == 0) {
                    cout << "Notice: Appointment is already marked as completed." << endl;
                    return;
                }
                
                strcpy(appointments[i].status, "Completed");
                
                FILE* fp = fopen(aFile, "rb+");
                if (fp != NULL) {
                    long offset = sizeof(int) + (i * sizeof(Appointment));
                    fseek(fp, offset, SEEK_SET);
                    fwrite(&appointments[i], sizeof(Appointment), 1, fp);
                    fclose(fp);
                }
                
                cout << "Success: Appointment " << searchId << " status updated to Completed." << endl;
                return;
            }
        }
        cout << "Error: Appointment ID '" << searchId << "' not found." << endl;
    }

    void deletePatient() {
        char searchId[10];
        clearBuf();
        cout << "Enter Patient ID to delete: "; 
        cin.getline(searchId, 10);

        int foundIndex = -1;
        for (int i = 0; i < pCount; i++) {
            if (strcmp(patients[i].id, searchId) == 0) { 
                foundIndex = i; 
                break; 
            }
        }

        if (foundIndex != -1) {
            for (int i = foundIndex; i < pCount - 1; i++) {
                patients[i] = patients[i + 1];
            }
            pCount--;
            cout << "Success: Patient record deleted." << endl;
        } else {
            cout << "Error: Patient ID " << searchId << " not found." << endl;
        }
    }

    void deleteStaff() {
        char searchId[10];
        clearBuf();
        cout << "Enter Staff ID to delete: "; 
        cin.getline(searchId, 10);

        int foundIndex = -1;
        for (int i = 0; i < sCount; i++) {
            if (strcmp(staffList[i].id, searchId) == 0) { 
                foundIndex = i; 
                break; 
            }
        }

        if (foundIndex != -1) {
            for (int i = foundIndex; i < sCount - 1; i++) {
                staffList[i] = staffList[i + 1];
            }
            sCount--;
            cout << "Success: Staff record deleted." << endl;
        } else {
            cout << "Error: Staff ID " << searchId << " not found." << endl;
        }
    }

    void deleteDoctor() {
        char searchId[10];
        clearBuf();
        cout << "Enter Doctor ID to delete: "; 
        cin.getline(searchId, 10);

        int foundIndex = -1;
        for (int i = 0; i < dCount; i++) {
            if (strcmp(doctors[i].id, searchId) == 0) { 
                foundIndex = i; 
                break; 
            }
        }

        if (foundIndex != -1) {
            for (int i = foundIndex; i < dCount - 1; i++) {
                doctors[i] = doctors[i + 1];
            }
            dCount--;
            cout << "Success: Doctor record deleted." << endl;
        } else {
            cout << "Error: Doctor ID " << searchId << " not found." << endl;
        }
    }

    void generateBill() {
        char searchId[10];
        clearBuf();
        cout << "Enter Patient ID for billing: "; 
        cin.getline(searchId, 10);

        for (int i = 0; i < pCount; i++) {
            if (strcmp(patients[i].id, searchId) == 0) {
                double amount;
                cout << "Current Balance: " << patients[i].bill << endl;
                cout << "Enter additional charges: "; 
                checkDouble(amount);
                patients[i].bill += amount;

                FILE* fp = fopen(pFile, "rb+");
                if (fp != NULL) {
                    long offset = sizeof(int) + (i * sizeof(Patient));
                    fseek(fp, offset, SEEK_SET);
                    fwrite(&patients[i], sizeof(Patient), 1, fp);
                    fclose(fp);
                }
                cout << "Bill updated for " << patients[i].name << endl;
                return;
            }
        }
        cout << "Error: Patient ID " << searchId << " not found." << endl;
    }

    void viewPeopleRecords() {
        cout << "\n--- PERSONNEL RECORDS ---" << endl;
        if (pCount == 0 && sCount == 0 && dCount == 0) {
            cout << "No personnel records available." << endl;
            return;
        }
        
        for (int i = 0; i < pCount; i++) {
            cout << "[Patient] ID: " << patients[i].id << " | Name: " << patients[i].name << " | Bill: " << patients[i].bill << endl;
        }
        for (int i = 0; i < sCount; i++) {
            cout << "[Staff]   ID: " << staffList[i].id << " | Name: " << staffList[i].name << " | Role: " << staffList[i].role << endl;
        }
        for (int i = 0; i < dCount; i++) {
            cout << "[Doctor]  ID: " << doctors[i].id << " | Name: " << doctors[i].name << " | Spec: " << doctors[i].specialization << endl;
        }
    }

    void viewAppointments() {
        cout << "\n--- APPOINTMENTS ---" << endl;
        if (aCount == 0) {
            cout << "No appointments scheduled." << endl;
            return;
        }

        for (int i = 0; i < aCount; i++) {
            cout << "[Appt] ID: " << appointments[i].apptId 
                 << " | Patient: " << appointments[i].patientId 
                 << " | Doctor: " << appointments[i].doctorId 
                 << " | Staff: " << appointments[i].staffId 
                 << " | Date: " << appointments[i].date 
                 << " | Time: " << appointments[i].time 
                 << " | Status: [" << appointments[i].status << "]" << endl;
        }
    }
};

int main() {
    Hospital h;
    int choice;

    while (true) {
        cout << "\n--- HOSPITAL MENU ---\n";
        cout << "1. Add Patient\n";
        cout << "2. Add Staff\n";
        cout << "3. Add Doctor\n";
        cout << "4. Book Appointment\n";
        cout << "5. Mark Appointment Completed\n";
        cout << "6. Generate Bill\n";
        cout << "7. View People Records\n";
        cout << "8. View Appointments\n";
        cout << "9. Delete Patient Record\n";
        cout << "10. Delete Staff Record\n";
        cout << "11. Delete Doctor Record\n";
        cout << "12. Save and Exit\n";
        cout << "Enter selection (1-12): ";

        if (!(cin >> choice)) {
            cout << "Error: That is not a number. Please enter a choice between 1 and 12." << endl;
            cin.clear();
            clearBuf();
            continue;
        }

        if (choice < 1 || choice > 12) {
            cout << "Error: " << choice << " is not a valid input! Choose between 1 and 12." << endl;
            continue;
        }

        if (choice == 12) {
            h.saveData();
            break;
        }

        switch (choice) {
            case 1: 
                h.addPatient(); 
                break;
            case 2: 
                h.addStaff(); 
                break;
            case 3: 
                h.addDoctor(); 
                break;
            case 4: 
                h.bookAppointment(); 
                break;
            case 5: 
                h.markApptCompleted(); 
                break;
            case 6: 
                h.generateBill(); 
                break;
            case 7: 
                h.viewPeopleRecords(); 
                break;
            case 8: 
                h.viewAppointments(); 
                break;
            case 9: 
                h.deletePatient(); 
                break;
            case 10: 
                h.deleteStaff(); 
                break;
            case 11: 
                h.deleteDoctor(); 
                break;
        }
    }

    return 0;
}