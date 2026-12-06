#include <stdio.h>
#include <string.h>

#define MAX 100

struct Patient {
    int id, age;
    char name[50], gender[20], contact[20], address[100], blood[10];
};

struct Doctor {
    int id;
    char name[50], specialization[50], contact[20];
    float fee;
};

struct Appointment {
    int id, patientID, doctorID;
    char date[20], time[20], purpose[100];
};

struct Medical {
    int patientID;
    char diagnosis[100], medicines[100], notes[100];
};

struct Bill {
    int id, patientID;
    float doctorFee, serviceCharge, total, paid;
};

struct Patient patients[MAX];
struct Doctor doctors[MAX];
struct Appointment appointments[MAX];
struct Medical medical[MAX];
struct Bill bills[MAX];

int patientCount = 0, doctorCount = 0, appointmentCount = 0;
int medicalCount = 0, billCount = 0;

/* Load all saved data */

void loadData() {
    FILE *f;

    f = fopen("patients.txt", "r");
    if (f != NULL) {
        while (fscanf(f, "%d\n%49[^\n]\n%d\n%19[^\n]\n%19[^\n]\n%99[^\n]\n%9[^\n]\n",
        &patients[patientCount].id, patients[patientCount].name,
        &patients[patientCount].age, patients[patientCount].gender,
        patients[patientCount].contact, patients[patientCount].address,
        patients[patientCount].blood) == 7) {
            patientCount++;
        }
        fclose(f);
    }

    f = fopen("doctors.txt", "r");
    if (f != NULL) {
        while (fscanf(f, "%d\n%49[^\n]\n%49[^\n]\n%19[^\n]\n%f\n",
        &doctors[doctorCount].id, doctors[doctorCount].name,
        doctors[doctorCount].specialization, doctors[doctorCount].contact,
        &doctors[doctorCount].fee) == 5) {
            doctorCount++;
        }
        fclose(f);
    }

    f = fopen("appointments.txt", "r");
    if (f != NULL) {
        while (fscanf(f, "%d\n%d\n%d\n%19[^\n]\n%19[^\n]\n%99[^\n]\n",
        &appointments[appointmentCount].id,
        &appointments[appointmentCount].patientID,
        &appointments[appointmentCount].doctorID,
        appointments[appointmentCount].date,
        appointments[appointmentCount].time,
        appointments[appointmentCount].purpose) == 6) {
            appointmentCount++;
        }
        fclose(f);
    }

    f = fopen("medical.txt", "r");
    if (f != NULL) {
        while (fscanf(f, "%d\n%99[^\n]\n%99[^\n]\n%99[^\n]\n",
        &medical[medicalCount].patientID, medical[medicalCount].diagnosis,
        medical[medicalCount].medicines, medical[medicalCount].notes) == 4) {
            medicalCount++;
        }
        fclose(f);
    }

    f = fopen("bills.txt", "r");
    if (f != NULL) {
        while (fscanf(f, "%d\n%d\n%f\n%f\n%f\n%f\n",
        &bills[billCount].id, &bills[billCount].patientID,
        &bills[billCount].doctorFee, &bills[billCount].serviceCharge,
        &bills[billCount].total, &bills[billCount].paid) == 6) {
            billCount++;
        }
        fclose(f);
    }
}

/* Save functions */

void savePatients() {
    FILE *f = fopen("patients.txt", "w");
    int i;

    for (i = 0; i < patientCount; i++) {
        fprintf(f, "%d\n%s\n%d\n%s\n%s\n%s\n%s\n",
        patients[i].id, patients[i].name, patients[i].age,
        patients[i].gender, patients[i].contact, patients[i].address,
        patients[i].blood);
    }
    fclose(f);
}

void saveDoctors() {
    FILE *f = fopen("doctors.txt", "w");
    int i;

    for (i = 0; i < doctorCount; i++) {
        fprintf(f, "%d\n%s\n%s\n%s\n%.2f\n", doctors[i].id,
        doctors[i].name, doctors[i].specialization,
        doctors[i].contact, doctors[i].fee);
    }
    fclose(f);
}

void saveAppointments() {
    FILE *f = fopen("appointments.txt", "w");
    int i;

    for (i = 0; i < appointmentCount; i++) {
        fprintf(f, "%d\n%d\n%d\n%s\n%s\n%s\n",
        appointments[i].id, appointments[i].patientID,
        appointments[i].doctorID, appointments[i].date,
        appointments[i].time, appointments[i].purpose);
    }
    fclose(f);
}

void saveMedical() {
    FILE *f = fopen("medical.txt", "w");
    int i;

    for (i = 0; i < medicalCount; i++) {
        fprintf(f, "%d\n%s\n%s\n%s\n", medical[i].patientID,
        medical[i].diagnosis, medical[i].medicines, medical[i].notes);
    }
    fclose(f);
}

void saveBills() {
    FILE *f = fopen("bills.txt", "w");
    int i;

    for (i = 0; i < billCount; i++) {
        fprintf(f, "%d\n%d\n%.2f\n%.2f\n%.2f\n%.2f\n",
        bills[i].id, bills[i].patientID, bills[i].doctorFee,
        bills[i].serviceCharge, bills[i].total, bills[i].paid);
    }
    fclose(f);
}

/* Patient functions */

void addPatient() {
    printf("\nPatient ID: ");
    scanf("%d", &patients[patientCount].id);

    printf("Name: ");
    scanf(" %[^\n]", patients[patientCount].name);

    printf("Age: ");
    scanf("%d", &patients[patientCount].age);

    printf("Gender: ");
    scanf(" %[^\n]", patients[patientCount].gender);

    printf("Contact: ");
    scanf(" %[^\n]", patients[patientCount].contact);

    printf("Address: ");
    scanf(" %[^\n]", patients[patientCount].address);

    printf("Blood Group: ");
    scanf(" %[^\n]", patients[patientCount].blood);

    patientCount++;
    savePatients();
    printf("Patient registered successfully.\n");
}

void showPatients() {
    int i;

    for (i = 0; i < patientCount; i++) {
        printf("\nID: %d\nName: %s\nAge: %d\nGender: %s\nContact: %s\nAddress: %s\nBlood: %s\n",
        patients[i].id, patients[i].name, patients[i].age,
        patients[i].gender, patients[i].contact, patients[i].address,
        patients[i].blood);
    }
}

void searchPatient() {
    int id, i, found = 0;

    printf("Enter Patient ID: ");
    scanf("%d", &id);

    for (i = 0; i < patientCount; i++) {
        if (patients[i].id == id) {
            printf("\nID: %d\nName: %s\nAge: %d\nGender: %s\nContact: %s\nAddress: %s\nBlood: %s\n",
            patients[i].id, patients[i].name, patients[i].age,
            patients[i].gender, patients[i].contact, patients[i].address,
            patients[i].blood);
            found = 1;
        }
    }

    if (found == 0) printf("Patient not found.\n");
}

void updatePatient() {
    int id, i, found = 0;

    printf("Enter Patient ID: ");
    scanf("%d", &id);

    for (i = 0; i < patientCount; i++) {
        if (patients[i].id == id) {
            printf("New Name: ");
            scanf(" %[^\n]", patients[i].name);
            printf("New Age: ");
            scanf("%d", &patients[i].age);
            printf("New Gender: ");
            scanf(" %[^\n]", patients[i].gender);
            printf("New Contact: ");
            scanf(" %[^\n]", patients[i].contact);
            printf("New Address: ");
            scanf(" %[^\n]", patients[i].address);
            printf("New Blood Group: ");
            scanf(" %[^\n]", patients[i].blood);

            savePatients();
            printf("Patient updated.\n");
            found = 1;
        }
    }

    if (found == 0) printf("Patient not found.\n");
}

void deletePatient() {
    int id, i, j, found = 0;

    printf("Enter Patient ID: ");
    scanf("%d", &id);

    for (i = 0; i < patientCount; i++) {
        if (patients[i].id == id) {
            for (j = i; j < patientCount - 1; j++) {
                patients[j] = patients[j + 1];
            }
            patientCount--;
            savePatients();
            printf("Patient deleted.\n");
            found = 1;
            break;
        }
    }

    if (found == 0) printf("Patient not found.\n");
}

/* Doctor functions */

void addDoctor() {
    printf("\nDoctor ID: ");
    scanf("%d", &doctors[doctorCount].id);

    printf("Name: ");
    scanf(" %[^\n]", doctors[doctorCount].name);

    printf("Specialization: ");
    scanf(" %[^\n]", doctors[doctorCount].specialization);

    printf("Contact: ");
    scanf(" %[^\n]", doctors[doctorCount].contact);

    printf("Consultation Fee: ");
    scanf("%f", &doctors[doctorCount].fee);

    doctorCount++;
    saveDoctors();
    printf("Doctor added.\n");
}

void showDoctors() {
    int i;

    for (i = 0; i < doctorCount; i++) {
        printf("\nID: %d\nName: %s\nSpecialization: %s\nContact: %s\nFee: %.2f\n",
        doctors[i].id, doctors[i].name, doctors[i].specialization,
        doctors[i].contact, doctors[i].fee);
    }
}

void searchDoctor() {
    int id, i, found = 0;

    printf("Enter Doctor ID: ");
    scanf("%d", &id);

    for (i = 0; i < doctorCount; i++) {
        if (doctors[i].id == id) {
            printf("\nName: %s\nSpecialization: %s\nContact: %s\nFee: %.2f\n",
            doctors[i].name, doctors[i].specialization,
            doctors[i].contact, doctors[i].fee);
            found = 1;
        }
    }

    if (found == 0) printf("Doctor not found.\n");
}

void updateDoctor() {
    int id, i, found = 0;

    printf("Enter Doctor ID: ");
    scanf("%d", &id);

    for (i = 0; i < doctorCount; i++) {
        if (doctors[i].id == id) {
            printf("New Name: ");
            scanf(" %[^\n]", doctors[i].name);
            printf("New Specialization: ");
            scanf(" %[^\n]", doctors[i].specialization);
            printf("New Contact: ");
            scanf(" %[^\n]", doctors[i].contact);
            printf("New Fee: ");
            scanf("%f", &doctors[i].fee);

            saveDoctors();
            printf("Doctor updated.\n");
            found = 1;
        }
    }

    if (found == 0) printf("Doctor not found.\n");
}

void deleteDoctor() {
    int id, i, j, found = 0;

    printf("Enter Doctor ID: ");
    scanf("%d", &id);

    for (i = 0; i < doctorCount; i++) {
        if (doctors[i].id == id) {
            for (j = i; j < doctorCount - 1; j++) {
                doctors[j] = doctors[j + 1];
            }
            doctorCount--;
            saveDoctors();
            printf("Doctor deleted.\n");
            found = 1;
            break;
        }
    }

    if (found == 0) printf("Doctor not found.\n");
}

/* Appointment functions */

int checkDoctorAvailability(int doctorID, char date[], char time[]) {
    int i;

    for (i = 0; i < appointmentCount; i++) {
        if (appointments[i].doctorID == doctorID &&
            strcmp(appointments[i].date, date) == 0 &&
            strcmp(appointments[i].time, time) == 0) {
            return 0;
        }
    }

    return 1;
}

void addAppointment(int loggedPatientID) {
    int doctorID, available;

    printf("\nAppointment ID: ");
    scanf("%d", &appointments[appointmentCount].id);

    if (loggedPatientID == -1) {
        printf("Patient ID: ");
        scanf("%d", &appointments[appointmentCount].patientID);
    } else {
        appointments[appointmentCount].patientID = loggedPatientID;
        printf("Patient ID: %d\n", loggedPatientID);
    }

    printf("Doctor ID: ");
    scanf("%d", &doctorID);

    printf("Date: ");
    scanf(" %[^\n]", appointments[appointmentCount].date);

    printf("Time: ");
    scanf(" %[^\n]", appointments[appointmentCount].time);

    available = checkDoctorAvailability(doctorID,
                appointments[appointmentCount].date,
                appointments[appointmentCount].time);

    if (available == 1) {
        appointments[appointmentCount].doctorID = doctorID;

        printf("Purpose: ");
        scanf(" %[^\n]", appointments[appointmentCount].purpose);

        appointmentCount++;
        saveAppointments();
        printf("Appointment scheduled.\n");
    } else {
        printf("Doctor is not available at this time.\n");
    }
}

void showAppointments() {
    int i;

    for (i = 0; i < appointmentCount; i++) {
        printf("\nAppointment ID: %d\nPatient ID: %d\nDoctor ID: %d\nDate: %s\nTime: %s\nPurpose: %s\n",
        appointments[i].id, appointments[i].patientID,
        appointments[i].doctorID, appointments[i].date,
        appointments[i].time, appointments[i].purpose);
    }
}

void searchAppointment() {
    int id, i, found = 0;

    printf("Enter Appointment ID: ");
    scanf("%d", &id);

    for (i = 0; i < appointmentCount; i++) {
        if (appointments[i].id == id) {
            printf("\nPatient ID: %d\nDoctor ID: %d\nDate: %s\nTime: %s\nPurpose: %s\n",
            appointments[i].patientID, appointments[i].doctorID,
            appointments[i].date, appointments[i].time,
            appointments[i].purpose);
            found = 1;
        }
    }

    if (found == 0) printf("Appointment not found.\n");
}

void updateAppointment(int loggedPatientID) {
    int id, i, found = 0;

    printf("Enter Appointment ID: ");
    scanf("%d", &id);

    for (i = 0; i < appointmentCount; i++) {
        if (appointments[i].id == id &&
            (loggedPatientID == -1 || appointments[i].patientID == loggedPatientID)) {
            printf("New Date: ");
            scanf(" %[^\n]", appointments[i].date);
            printf("New Time: ");
            scanf(" %[^\n]", appointments[i].time);

            saveAppointments();
            printf("Appointment rescheduled.\n");
            found = 1;
        }
    }

    if (found == 0) printf("Appointment not found.\n");
}

/* Medical record functions */

void addMedical() {
    int id, i, found = 0;

    printf("Enter Patient ID: ");
    scanf("%d", &id);

    for (i = 0; i < medicalCount; i++) {
        if (medical[i].patientID == id) {
            printf("Diagnosis: ");
            scanf(" %[^\n]", medical[i].diagnosis);
            printf("Medicines: ");
            scanf(" %[^\n]", medical[i].medicines);
            printf("Treatment Notes: ");
            scanf(" %[^\n]", medical[i].notes);

            saveMedical();
            printf("Medical record updated.\n");
            found = 1;
        }
    }

    if (found == 0) {
        medical[medicalCount].patientID = id;

        printf("Diagnosis: ");
        scanf(" %[^\n]", medical[medicalCount].diagnosis);
        printf("Medicines: ");
        scanf(" %[^\n]", medical[medicalCount].medicines);
        printf("Treatment Notes: ");
        scanf(" %[^\n]", medical[medicalCount].notes);

        medicalCount++;
        saveMedical();
        printf("Medical record added.\n");
    }
}

void searchMedical() {
    int id, i, found = 0;

    printf("Enter Patient ID: ");
    scanf("%d", &id);

    for (i = 0; i < medicalCount; i++) {
        if (medical[i].patientID == id) {
            printf("\nDiagnosis: %s\nMedicines: %s\nTreatment Notes: %s\n",
            medical[i].diagnosis, medical[i].medicines, medical[i].notes);
            found = 1;
        }
    }

    if (found == 0) printf("Medical record not found.\n");
}

/* Billing functions */

void createBill() {
    int patientID, doctorID, i;

    printf("Bill ID: ");
    scanf("%d", &bills[billCount].id);

    printf("Patient ID: ");
    scanf("%d", &patientID);
    bills[billCount].patientID = patientID;

    printf("Doctor ID: ");
    scanf("%d", &doctorID);

    bills[billCount].doctorFee = 0;

    for (i = 0; i < doctorCount; i++) {
        if (doctors[i].id == doctorID) {
            bills[billCount].doctorFee = doctors[i].fee;
        }
    }

    printf("Service Charge: ");
    scanf("%f", &bills[billCount].serviceCharge);

    bills[billCount].total = bills[billCount].doctorFee +
                             bills[billCount].serviceCharge;
    bills[billCount].paid = 0;

    printf("Total Bill: %.2f\n", bills[billCount].total);

    billCount++;
    saveBills();
}

void showBills() {
    int i;

    for (i = 0; i < billCount; i++) {
        printf("\nBill ID: %d\nPatient ID: %d\nDoctor Fee: %.2f\nService Charge: %.2f\nTotal: %.2f\nPaid: %.2f\nDue: %.2f\n",
        bills[i].id, bills[i].patientID, bills[i].doctorFee,
        bills[i].serviceCharge, bills[i].total, bills[i].paid,
        bills[i].total - bills[i].paid);
    }
}

void searchBill() {
    int id, i, found = 0;

    printf("Enter Bill ID: ");
    scanf("%d", &id);

    for (i = 0; i < billCount; i++) {
        if (bills[i].id == id) {
            printf("Patient ID: %d\nTotal: %.2f\nPaid: %.2f\nDue: %.2f\n",
            bills[i].patientID, bills[i].total, bills[i].paid,
            bills[i].total - bills[i].paid);
            found = 1;
        }
    }

    if (found == 0) printf("Bill not found.\n");
}

void recordPayment() {
    int id, i, found = 0;
    float amount;

    printf("Enter Bill ID: ");
    scanf("%d", &id);

    for (i = 0; i < billCount; i++) {
        if (bills[i].id == id) {
            printf("Payment Amount: ");
            scanf("%f", &amount);

            bills[i].paid = bills[i].paid + amount;
            saveBills();

            printf("Payment recorded.\n");
            printf("Remaining Due: %.2f\n", bills[i].total - bills[i].paid);
            found = 1;
        }
    }

    if (found == 0) printf("Bill not found.\n");
}

/* Report function */

void showReport() {
    int i, j;
    int dailyAppointments = 0;
    float totalPaid = 0, totalDue = 0;
    char date[20];

    printf("\n========== HOSPITAL REPORT ==========\n");

    printf("\n--- Patient List ---\n");
    showPatients();

    printf("\n--- Doctor List and Schedules ---\n");
    for (i = 0; i < doctorCount; i++) {
        printf("\nDoctor: %s\nSpecialization: %s\n",
        doctors[i].name, doctors[i].specialization);

        for (j = 0; j < appointmentCount; j++) {
            if (appointments[j].doctorID == doctors[i].id) {
                printf("Appointment: %d | Patient: %d | %s | %s\n",
                appointments[j].id, appointments[j].patientID,
                appointments[j].date, appointments[j].time);
            }
        }
    }

    printf("\n--- Appointment Summary ---\n");
    showAppointments();

    printf("\n--- Billing Records ---\n");
    showBills();

    printf("\n--- Daily Statistics ---\n");
    printf("Enter date to see daily statistics: ");
    scanf(" %[^\n]", date);

    for (i = 0; i < appointmentCount; i++) {
        if (strcmp(appointments[i].date, date) == 0) {
            dailyAppointments++;
        }
    }

    for (i = 0; i < billCount; i++) {
        totalPaid = totalPaid + bills[i].paid;
        totalDue = totalDue + (bills[i].total - bills[i].paid);
    }

    printf("Total Patients: %d\n", patientCount);
    printf("Total Doctors: %d\n", doctorCount);
    printf("Appointments on %s: %d\n", date, dailyAppointments);
    printf("Total Bills: %d\n", billCount);
    printf("Total Payment Received: %.2f\n", totalPaid);
    printf("Total Due: %.2f\n", totalDue);
}

/* Simple account registration and login functions */

void registerAdmin() {
    FILE *f;
    char username[30], password[30], confirmPassword[30];
    char savedUsername[30], savedPassword[30];
    int found = 0;

    printf("\n===== ADMIN REGISTRATION =====\n");
    printf("Create username: ");
    scanf("%29s", username);

    f = fopen("admin_accounts.txt", "r");
    if (f != NULL) {
        while (fscanf(f, "%29s %29s", savedUsername, savedPassword) == 2) {
            if (strcmp(username, savedUsername) == 0) {
                found = 1;
            }
        }
        fclose(f);
    }

    if (found == 1) {
        printf("Username already exists.\n");
        return;
    }

    printf("Create password (at least 6 characters): ");
    scanf("%29s", password);

    if (strlen(password) < 6) {
        printf("Password must contain at least 6 characters.\n");
        return;
    }

    printf("Confirm password: ");
    scanf("%29s", confirmPassword);

    if (strcmp(password, confirmPassword) != 0) {
        printf("Passwords do not match.\n");
        return;
    }

    f = fopen("admin_accounts.txt", "a");
    fprintf(f, "%s %s\n", username, password);
    fclose(f);

    printf("Admin account created successfully.\n");
}

int loginAdmin() {
    FILE *f;
    char username[30], password[30];
    char savedUsername[30], savedPassword[30];

    printf("\n===== ADMIN LOGIN =====\n");
    printf("Username: ");
    scanf("%29s", username);
    printf("Password: ");
    scanf("%29s", password);

    f = fopen("admin_accounts.txt", "r");
    if (f == NULL) {
        printf("No admin account found. Please register first.\n");
        return 0;
    }

    while (fscanf(f, "%29s %29s", savedUsername, savedPassword) == 2) {
        if (strcmp(username, savedUsername) == 0 &&
            strcmp(password, savedPassword) == 0) {
            fclose(f);
            printf("Admin login successful.\n");
            return 1;
        }
    }

    fclose(f);
    printf("Incorrect username or password.\n");
    return 0;
}

void registerPatient() {
    FILE *f;
    char username[30], password[30], confirmPassword[30];
    char savedUsername[30], savedPassword[30];
    int savedPatientID;

    printf("\n===== PATIENT REGISTRATION =====\n");
    printf("Create username: ");
    scanf("%29s", username);

    f = fopen("patient_accounts.txt", "r");
    if (f != NULL) {
        while (fscanf(f, "%29s %29s %d", savedUsername, savedPassword, &savedPatientID) == 3) {
            if (strcmp(username, savedUsername) == 0) {
                fclose(f);
                printf("Username already exists.\n");
                return;
            }
        }
        fclose(f);
    }

    printf("Create password (at least 6 characters): ");
    scanf("%29s", password);

    if (strlen(password) < 6) {
        printf("Password must contain at least 6 characters.\n");
        return;
    }

    printf("Confirm password: ");
    scanf("%29s", confirmPassword);

    if (strcmp(password, confirmPassword) != 0) {
        printf("Passwords do not match.\n");
        return;
    }

    printf("\nNow enter your patient information.\n");
    addPatient();

    f = fopen("patient_accounts.txt", "a");
    fprintf(f, "%s %s %d\n", username, password, patients[patientCount - 1].id);
    fclose(f);

    printf("Patient account created successfully. Your Patient ID is %d.\n",
           patients[patientCount - 1].id);
}

int loginPatient(int *loggedPatientID) {
    FILE *f;
    char username[30], password[30];
    char savedUsername[30], savedPassword[30];
    int savedPatientID;

    printf("\n===== PATIENT LOGIN =====\n");
    printf("Username: ");
    scanf("%29s", username);
    printf("Password: ");
    scanf("%29s", password);

    f = fopen("patient_accounts.txt", "r");
    if (f == NULL) {
        printf("No patient account found. Please register first.\n");
        return 0;
    }

    while (fscanf(f, "%29s %29s %d", savedUsername, savedPassword,
                  &savedPatientID) == 3) {
        if (strcmp(username, savedUsername) == 0 &&
            strcmp(password, savedPassword) == 0) {
            *loggedPatientID = savedPatientID;
            fclose(f);
            printf("Patient login successful.\n");
            return 1;
        }
    }

    fclose(f);
    printf("Incorrect username or password.\n");
    return 0;
}

/* Admin menu */

void adminMenu() {
    int choice;

    while (1) {
        printf("\n===== ADMIN MENU =====\n");
        printf("1. Add Patient\n2. Show Patients\n3. Search Patient\n");
        printf("4. Update Patient\n5. Delete Patient\n");
        printf("6. Add Doctor\n7. Show Doctors\n8. Search Doctor\n");
        printf("9. Update Doctor\n10. Delete Doctor\n");
        printf("11. Schedule Appointment\n12. Show Appointments\n");
        printf("13. Search Appointment\n14. Reschedule Appointment\n");
        printf("15. Add/Update Medical Record\n16. Search Medical Record\n");
        printf("17. Create Bill\n18. Show Bills\n19. Search Bill\n");
        printf("20. Record Payment\n21. Generate Report\n22. Logout\n");
        printf("Your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addPatient(); break;
            case 2: showPatients(); break;
            case 3: searchPatient(); break;
            case 4: updatePatient(); break;
            case 5: deletePatient(); break;
            case 6: addDoctor(); break;
            case 7: showDoctors(); break;
            case 8: searchDoctor(); break;
            case 9: updateDoctor(); break;
            case 10: deleteDoctor(); break;
            case 11: addAppointment(-1); break;
            case 12: showAppointments(); break;
            case 13: searchAppointment(); break;
            case 14: updateAppointment(-1); break;
            case 15: addMedical(); break;
            case 16: searchMedical(); break;
            case 17: createBill(); break;
            case 18: showBills(); break;
            case 19: searchBill(); break;
            case 20: recordPayment(); break;
            case 21: showReport(); break;
            case 22: return;
            default: printf("Invalid choice.\n");
        }
    }
}

/* Patient menu */

void patientMenu(int patientID) {
    int choice, i;

    while (1) {
        printf("\n===== PATIENT MENU =====\n");
        printf("1. Show My Record\n2. Show Doctors\n");
        printf("3. Schedule Appointment\n4. Show My Appointments\n");
        printf("5. Reschedule My Appointment\n6. Show My Medical Record\n");
        printf("7. Show My Bills\n8. Logout\n");
        printf("Your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                for (i = 0; i < patientCount; i++) {
                    if (patients[i].id == patientID) {
                        printf("\nID: %d\nName: %s\nAge: %d\nGender: %s\nContact: %s\nAddress: %s\nBlood: %s\n",
                        patients[i].id, patients[i].name, patients[i].age,
                        patients[i].gender, patients[i].contact,
                        patients[i].address, patients[i].blood);
                    }
                }
                break;

            case 2:
                showDoctors();
                break;

            case 3:
                addAppointment(patientID);
                break;

            case 4:
                for (i = 0; i < appointmentCount; i++) {
                    if (appointments[i].patientID == patientID) {
                        printf("Appointment: %d | Doctor: %d | %s | %s\n",
                        appointments[i].id, appointments[i].doctorID,
                        appointments[i].date, appointments[i].time);
                    }
                }
                break;

            case 5:
                updateAppointment(patientID);
                break;

            case 6:
                for (i = 0; i < medicalCount; i++) {
                    if (medical[i].patientID == patientID) {
                        printf("\nDiagnosis: %s\nMedicines: %s\nTreatment Notes: %s\n",
                        medical[i].diagnosis, medical[i].medicines,
                        medical[i].notes);
                    }
                }
                break;

            case 7:
                for (i = 0; i < billCount; i++) {
                    if (bills[i].patientID == patientID) {
                        printf("Bill: %d | Total: %.2f | Paid: %.2f | Due: %.2f\n",
                        bills[i].id, bills[i].total, bills[i].paid,
                        bills[i].total - bills[i].paid);
                    }
                }
                break;

            case 8:
                return;

            default:
                printf("Invalid choice.\n");
        }
    }
}

/* Main function */

int main() {
    int choice, patientID;

    loadData();

    while (1) {
        printf("\n===== HOSPITAL MANAGEMENT SYSTEM =====\n");
        printf("1. Admin Login\n2. Admin Registration\n");
        printf("3. Patient Login\n4. Patient Registration\n5. Exit\n");
        printf("Your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (loginAdmin() == 1) {
                    adminMenu();
                }
                break;

            case 2:
                registerAdmin();
                break;

            case 3:
                if (loginPatient(&patientID) == 1) {
                    patientMenu(patientID);
                }
                break;

            case 4:
                registerPatient();
                break;

            case 5:
                printf("Thank you for using the system.\n");
                return 0;

            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}
