#include <stdio.h>
#include <string.h>

#define MAX 100

struct Patient {
    int id;
    int age;
    char name[50];
    char gender[20];
    char contact[20];
    char address[100];
    char blood[10];
};

struct Doctor {
    int id;
    char name[50];
    char specialization[50];
    char contact[20];
    float fee;
};

struct Appointment {
    int id;
    int patientID;
    int doctorID;
    char date[20];
    char time[20];
    char purpose[100];
};

struct Medical {
    int patientID;
    char diagnosis[100];
    char medicines[100];
    char notes[100];
};

struct Bill {
    int id;
    int patientID;
    float doctorFee;
    float serviceCharge;
    float total;
    float paid;
};

struct Patient patients[MAX];
struct Doctor doctors[MAX];
struct Appointment appointments[MAX];
struct Medical medical[MAX];
struct Bill bills[MAX];

int patientCount = 0;
int doctorCount = 0;
int appointmentCount = 0;
int medicalCount = 0;
int billCount = 0;


void loadData() {
    FILE *f;

    f = fopen("patients.txt", "r");
    if (f != NULL) {
        while (fscanf(f, "%d\n%49[^\n]\n%d\n%19[^\n]\n%19[^\n]\n%99[^\n]\n%9[^\n]\n",
                      &patients[patientCount].id,
                      patients[patientCount].name,
                      &patients[patientCount].age,
                      patients[patientCount].gender,
                      patients[patientCount].contact,
                      patients[patientCount].address,
                      patients[patientCount].blood) == 7) {
            patientCount++;
        }
        fclose(f);
    }

    f = fopen("doctors.txt", "r");
    if (f != NULL) {
        while (fscanf(f, "%d\n%49[^\n]\n%49[^\n]\n%19[^\n]\n%f\n",
                      &doctors[doctorCount].id,
                      doctors[doctorCount].name,
                      doctors[doctorCount].specialization,
                      doctors[doctorCount].contact,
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
                      &medical[medicalCount].patientID,
                      medical[medicalCount].diagnosis,
                      medical[medicalCount].medicines,
                      medical[medicalCount].notes) == 4) {
            medicalCount++;
        }
        fclose(f);
    }

    f = fopen("bills.txt", "r");
    if (f != NULL) {
        while (fscanf(f, "%d\n%d\n%f\n%f\n%f\n%f\n",
                      &bills[billCount].id,
                      &bills[billCount].patientID,
                      &bills[billCount].doctorFee,
                      &bills[billCount].serviceCharge,
                      &bills[billCount].total,
                      &bills[billCount].paid) == 6) {
            billCount++;
        }
        fclose(f);
    }
}


void savePatients() {
    FILE *f = fopen("patients.txt", "w");

    for (int i = 0; i < patientCount; i++) {
        fprintf(f, "%d\n%s\n%d\n%s\n%s\n%s\n%s\n",
                patients[i].id,
                patients[i].name,
                patients[i].age,
                patients[i].gender,
                patients[i].contact,
                patients[i].address,
                patients[i].blood);
    }

    fclose(f);
}

void saveDoctors() {
    FILE *f = fopen("doctors.txt", "w");

    for (int i = 0; i < doctorCount; i++) {
        fprintf(f, "%d\n%s\n%s\n%s\n%.2f\n",
                doctors[i].id,
                doctors[i].name,
                doctors[i].specialization,
                doctors[i].contact,
                doctors[i].fee);
    }

    fclose(f);
}

void saveAppointments() {
    FILE *f = fopen("appointments.txt", "w");

    for (int i = 0; i < appointmentCount; i++) {
        fprintf(f, "%d\n%d\n%d\n%s\n%s\n%s\n",
                appointments[i].id,
                appointments[i].patientID,
                appointments[i].doctorID,
                appointments[i].date,
                appointments[i].time,
                appointments[i].purpose);
    }

    fclose(f);
}

void saveMedical() {
    FILE *f = fopen("medical.txt", "w");

    for (int i = 0; i < medicalCount; i++) {
        fprintf(f, "%d\n%s\n%s\n%s\n",
                medical[i].patientID,
                medical[i].diagnosis,
                medical[i].medicines,
                medical[i].notes);
    }

    fclose(f);
}

void saveBills() {
    FILE *f = fopen("bills.txt", "w");

    for (int i = 0; i < billCount; i++) {
        fprintf(f, "%d\n%d\n%.2f\n%.2f\n%.2f\n%.2f\n",
                bills[i].id,
                bills[i].patientID,
                bills[i].doctorFee,
                bills[i].serviceCharge,
                bills[i].total,
                bills[i].paid);
    }

    fclose(f);
}


int patientIDExists(int id) {
    for (int i = 0; i < patientCount; i++) {
        if (patients[i].id == id) {
            return 1;
        }
    }

    return 0;
}

int addPatient() {
    int id;

    printf("\nPatient ID: ");
    scanf("%d", &id);

    if (patientIDExists(id) == 1) {
        printf("Patient ID already exists. Patient not added.\n");
        return 0;
    }
    patients[patientCount].id = id;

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
    return 1;
}

void showPatients() {
    for (int i = 0; i < patientCount; i++) {
        printf("\nID: %d\nName: %s\nAge: %d\nGender: %s\n"
               "Contact: %s\nAddress: %s\nBlood: %s\n",
               patients[i].id,
               patients[i].name,
               patients[i].age,
               patients[i].gender,
               patients[i].contact,
               patients[i].address,
               patients[i].blood);
    }
}

void searchPatient() {
    int id;
    int found = 0;

    printf("Enter Patient ID: ");
    scanf("%d", &id);

    for (int i = 0; i < patientCount; i++) {
        if (patients[i].id == id) {
            printf("\nID: %d\nName: %s\nAge: %d\nGender: %s\n"
                   "Contact: %s\nAddress: %s\nBlood: %s\n",
                   patients[i].id,
                   patients[i].name,
                   patients[i].age,
                   patients[i].gender,
                   patients[i].contact,
                   patients[i].address,
                   patients[i].blood);
            found = 1;
        }
    }

    if (found == 0) {
        printf("Patient not found.\n");
    }
}

void updatePatient() {
    int id;
    int found = 0;

    printf("Enter Patient ID: ");
    scanf("%d", &id);

    for (int i = 0; i < patientCount; i++) {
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

    if (found == 0) {
        printf("Patient not found.\n");
    }
}

void deletePatient() {
    int id;
    int found = 0;

    printf("Enter Patient ID: ");
    scanf("%d", &id);

    for (int i = 0; i < patientCount; i++) {
        if (patients[i].id == id) {
            for (int j = i; j < patientCount - 1; j++) {
                patients[j] = patients[j + 1];
            }

            patientCount--;
            savePatients();
            printf("Patient deleted.\n");
            found = 1;
            break;
        }
    }

    if (found == 0) {
        printf("Patient not found.\n");
    }
}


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
    for (int i = 0; i < doctorCount; i++) {
        printf("\nID: %d\nName: %s\nSpecialization: %s\n"
               "Contact: %s\nFee: %.2f\n",
               doctors[i].id,
               doctors[i].name,
               doctors[i].specialization,
               doctors[i].contact,
               doctors[i].fee);
    }
}

void searchDoctor() {
    int id;
    int found = 0;

    printf("Enter Doctor ID: ");
    scanf("%d", &id);

    for (int i = 0; i < doctorCount; i++) {
        if (doctors[i].id == id) {
            printf("\nName: %s\nSpecialization: %s\nContact: %s\nFee: %.2f\n",
                   doctors[i].name,
                   doctors[i].specialization,
                   doctors[i].contact,
                   doctors[i].fee);
            found = 1;
        }
    }

    if (found == 0) {
        printf("Doctor not found.\n");
    }
}

void updateDoctor() {
    int id;
    int found = 0;

    printf("Enter Doctor ID: ");
    scanf("%d", &id);

    for (int i = 0; i < doctorCount; i++) {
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

    if (found == 0) {
        printf("Doctor not found.\n");
    }
}

void deleteDoctor() {
    int id;
    int found = 0;

    printf("Enter Doctor ID: ");
    scanf("%d", &id);

    for (int i = 0; i < doctorCount; i++) {
        if (doctors[i].id == id) {
            for (int j = i; j < doctorCount - 1; j++) {
                doctors[j] = doctors[j + 1];
            }

            doctorCount--;
            saveDoctors();
            printf("Doctor deleted.\n");
            found = 1;
            break;
        }
    }

    if (found == 0) {
        printf("Doctor not found.\n");
    }
}


int checkDoctorAvailability(int doctorID, char date[], char time[], int ignoreID) {
    for (int i = 0; i < appointmentCount; i++) {
        if (appointments[i].id != ignoreID &&
            appointments[i].doctorID == doctorID &&
            strcmp(appointments[i].date, date) == 0 &&
            strcmp(appointments[i].time, time) == 0) {
            return 0;
        }
    }

    return 1;
}

void addAppointment(int loggedPatientID) {
    int doctorID;
    int available;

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
                                        appointments[appointmentCount].time,
                                        -1);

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
    for (int i = 0; i < appointmentCount; i++) {
        printf("\nAppointment ID: %d\nPatient ID: %d\nDoctor ID: %d\n"
               "Date: %s\nTime: %s\nPurpose: %s\n",
               appointments[i].id,
               appointments[i].patientID,
               appointments[i].doctorID,
               appointments[i].date,
               appointments[i].time,
               appointments[i].purpose);
    }
}

void searchAppointment() {
    int id;
    int found = 0;

    printf("Enter Appointment ID: ");
    scanf("%d", &id);

    for (int i = 0; i < appointmentCount; i++) {
        if (appointments[i].id == id) {
            printf("\nPatient ID: %d\nDoctor ID: %d\n"
                   "Date: %s\nTime: %s\nPurpose: %s\n",
                   appointments[i].patientID,
                   appointments[i].doctorID,
                   appointments[i].date,
                   appointments[i].time,
                   appointments[i].purpose);
            found = 1;
        }
    }

    if (found == 0) {
        printf("Appointment not found.\n");
    }
}

void updateAppointment(int loggedPatientID) {
    int id;
    int found = 0;
    char newDate[20];
    char newTime[20];

    printf("Enter Appointment ID: ");
    scanf("%d", &id);

    for (int i = 0; i < appointmentCount; i++) {
        if (appointments[i].id == id &&
            (loggedPatientID == -1 || appointments[i].patientID == loggedPatientID)) {
            printf("New Date: ");
            scanf(" %19[^\n]", newDate);

            printf("New Time: ");
            scanf(" %19[^\n]", newTime);

            if (checkDoctorAvailability(appointments[i].doctorID,
                                        newDate, newTime, id) == 1) {
                strcpy(appointments[i].date, newDate);
                strcpy(appointments[i].time, newTime);
                saveAppointments();
                printf("Appointment rescheduled.\n");
            } else {
                printf("Doctor is not available at this time.\n");
            }
            found = 1;
        }
    }

    if (found == 0) {
        printf("Appointment not found.\n");
    }
}


void addMedical() {
    int id;
    int found = 0;

    printf("Enter Patient ID: ");
    scanf("%d", &id);

    for (int i = 0; i < medicalCount; i++) {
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
    int id;
    int found = 0;

    printf("Enter Patient ID: ");
    scanf("%d", &id);

    for (int i = 0; i < medicalCount; i++) {
        if (medical[i].patientID == id) {
            printf("\nDiagnosis: %s\nMedicines: %s\nTreatment Notes: %s\n",
                   medical[i].diagnosis,
                   medical[i].medicines,
                   medical[i].notes);
            found = 1;
        }
    }

    if (found == 0) {
        printf("Medical record not found.\n");
    }
}


void createBill() {
    int patientID;
    int doctorID;

    printf("Bill ID: ");
    scanf("%d", &bills[billCount].id);

    printf("Patient ID: ");
    scanf("%d", &patientID);
    bills[billCount].patientID = patientID;

    printf("Doctor ID: ");
    scanf("%d", &doctorID);

    bills[billCount].doctorFee = 0;

    for (int i = 0; i < doctorCount; i++) {
        if (doctors[i].id == doctorID) {
            bills[billCount].doctorFee = doctors[i].fee;
        }
    }

    printf("Service Charge: ");
    scanf("%f", &bills[billCount].serviceCharge);

    bills[billCount].total = bills[billCount].doctorFee +
                             bills[billCount].serviceCharge;

    printf("Total Bill: %.2f\n", bills[billCount].total);

    printf("Payment Amount: ");
    scanf("%f", &bills[billCount].paid);

    printf("Remaining Due: %.2f\n",
           bills[billCount].total - bills[billCount].paid);

    billCount++;
    saveBills();
}

void showBills() {
    for (int i = 0; i < billCount; i++) {
        printf("\nBill ID: %d\nPatient ID: %d\nDoctor Fee: %.2f\n"
               "Service Charge: %.2f\nTotal: %.2f\nPaid: %.2f\nDue: %.2f\n",
               bills[i].id,
               bills[i].patientID,
               bills[i].doctorFee,
               bills[i].serviceCharge,
               bills[i].total,
               bills[i].paid,
               bills[i].total - bills[i].paid);
    }
}

void searchBill() {
    int id;
    int found = 0;

    printf("Enter Bill ID: ");
    scanf("%d", &id);

    for (int i = 0; i < billCount; i++) {
        if (bills[i].id == id) {
            printf("Patient ID: %d\nTotal: %.2f\nPaid: %.2f\nDue: %.2f\n",
                   bills[i].patientID,
                   bills[i].total,
                   bills[i].paid,
                   bills[i].total - bills[i].paid);
            found = 1;
        }
    }

    if (found == 0) {
        printf("Bill not found.\n");
    }
}


void showReport() {
    int dailyAppointments = 0;
    float totalPaid = 0;
    float totalDue = 0;
    char date[20];

    printf("\n========== HOSPITAL REPORT ==========\n");

    printf("\n--- Patient List ---\n");
    showPatients();

    printf("\n--- Doctor List and Schedules ---\n");
    for (int i = 0; i < doctorCount; i++) {
        printf("\nDoctor: %s\nSpecialization: %s\n",
               doctors[i].name,
               doctors[i].specialization);

        for (int j = 0; j < appointmentCount; j++) {
            if (appointments[j].doctorID == doctors[i].id) {
                printf("Appointment: %d | Patient: %d | %s | %s\n",
                       appointments[j].id,
                       appointments[j].patientID,
                       appointments[j].date,
                       appointments[j].time);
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

    for (int i = 0; i < appointmentCount; i++) {
        if (strcmp(appointments[i].date, date) == 0) {
            dailyAppointments++;
        }
    }

    for (int i = 0; i < billCount; i++) {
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


void registerAdmin() {
    FILE *f;
    char username[30];
    char password[30];
    char confirmPassword[30];
    char savedUsername[30];
    char savedPassword[30];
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
    char username[30];
    char password[30];
    char savedUsername[30];
    char savedPassword[30];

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
    char username[30];
    char password[30];
    char confirmPassword[30];
    char savedUsername[30];
    char savedPassword[30];
    int savedPatientID;

    printf("\n===== PATIENT REGISTRATION =====\n");
    printf("Create username: ");
    scanf("%29s", username);

    f = fopen("patient_accounts.txt", "r");
    if (f != NULL) {
        while (fscanf(f, "%29s %29s %d",
                      savedUsername, savedPassword, &savedPatientID) == 3) {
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
    if (addPatient() == 0) {
        printf("Registration cancelled.\n");
        return;
    }

    f = fopen("patient_accounts.txt", "a");
    fprintf(f, "%s %s %d\n", username, password, patients[patientCount - 1].id);
    fclose(f);

    printf("Patient account created successfully. Your Patient ID is %d.\n",
           patients[patientCount - 1].id);
}

int loginPatient(int *loggedPatientID) {
    FILE *f;
    char username[30];
    char password[30];
    char savedUsername[30];
    char savedPassword[30];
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

    while (fscanf(f, "%29s %29s %d",
                  savedUsername, savedPassword, &savedPatientID) == 3) {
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
        printf("20. Generate Report\n21. Logout\n");
        printf("Your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:  addPatient();          break;
            case 2:  showPatients();        break;
            case 3:  searchPatient();       break;
            case 4:  updatePatient();       break;
            case 5:  deletePatient();       break;
            case 6:  addDoctor();           break;
            case 7:  showDoctors();         break;
            case 8:  searchDoctor();        break;
            case 9:  updateDoctor();        break;
            case 10: deleteDoctor();        break;
            case 11: addAppointment(-1);    break;
            case 12: showAppointments();    break;
            case 13: searchAppointment();   break;
            case 14: updateAppointment(-1); break;
            case 15: addMedical();          break;
            case 16: searchMedical();       break;
            case 17: createBill();          break;
            case 18: showBills();           break;
            case 19: searchBill();          break;
            case 20: showReport();          break;
            case 21: return;
            default: printf("Invalid choice.\n");
        }
    }
}

void patientMenu(int patientID) {
    int choice;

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
                for (int i = 0; i < patientCount; i++) {
                    if (patients[i].id == patientID) {
                        printf("\nID: %d\nName: %s\nAge: %d\nGender: %s\n"
                               "Contact: %s\nAddress: %s\nBlood: %s\n",
                               patients[i].id,
                               patients[i].name,
                               patients[i].age,
                               patients[i].gender,
                               patients[i].contact,
                               patients[i].address,
                               patients[i].blood);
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
                for (int i = 0; i < appointmentCount; i++) {
                    if (appointments[i].patientID == patientID) {
                        printf("Appointment: %d | Doctor: %d | %s | %s\n",
                               appointments[i].id,
                               appointments[i].doctorID,
                               appointments[i].date,
                               appointments[i].time);
                    }
                }
                break;

            case 5:
                updateAppointment(patientID);
                break;

            case 6:
                for (int i = 0; i < medicalCount; i++) {
                    if (medical[i].patientID == patientID) {
                        printf("\nDiagnosis: %s\nMedicines: %s\nTreatment Notes: %s\n",
                               medical[i].diagnosis,
                               medical[i].medicines,
                               medical[i].notes);
                    }
                }
                break;

            case 7:
                for (int i = 0; i < billCount; i++) {
                    if (bills[i].patientID == patientID) {
                        printf("Bill: %d | Total: %.2f | Paid: %.2f | Due: %.2f\n",
                               bills[i].id,
                               bills[i].total,
                               bills[i].paid,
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


int main() {
    int choice;
    int patientID;

    loadData();

    while (1) {
        printf("\n===== MediAim – HOSPITAL MANAGEMENT SYSTEM =====\n");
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
