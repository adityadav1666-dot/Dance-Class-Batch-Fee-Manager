#include <iostream>
#include <fstream>
#include <cstring>
#include <stdexcept>
#include <iomanip>

using namespace std;
class
   BatchFullException :
    public 
   runtime_error 
  {
public:
    BatchFullException(const char* msg) : runtime_error(msg) {}
};
class Student {
private:
    int studentId;
    char name[50];
    int batchId;
    bool feePaid;
public:
    Student() {
        studentId = 0;
        strcpy(name, "");
        batchId = 0;
        feePaid = false;
    }
    Student(int id, const char* sName, int bId) {
        studentId = id;
        strcpy(name, sName);
        batchId = bId;
        feePaid = false;
    }
    int getId() const { return studentId; }
    const char* getName() const { return name; }
    int getBatchId() const { return batchId; }
    bool isFeePaid() const { return feePaid; }
    void setFeePaid(bool status) { feePaid = status; }
    void display() const {
        cout << left << setw(10) << studentId
             << setw(22) << name
             << setw(12) << batchId
             << (feePaid ? "PAID" : "PENDING") << endl;
    }
};
class Batch {
private:
    int batchId;
    char styleName[30];
    double monthlyFee;
    int capacity;
    int currentEnrolled;
    static int totalEnrolments;
public:
    Batch() {
        batchId = 0;
        strcpy(styleName, "");
        monthlyFee = 0.0;
        capacity = 0;
        currentEnrolled = 0;
    }
    Batch(int id, const char* style, double fee, int cap) {
        batchId = id;
        strcpy(styleName, style);
        monthlyFee = fee;
        capacity = cap;
        currentEnrolled = 0;
    }
    int getBatchId() const { return batchId; }
    const char* getStyleName() const { return styleName; }
    double getMonthlyFee() const { return monthlyFee; }
    int getCapacity() const { return capacity; }
    int getCurrentEnrolled() const { return currentEnrolled; }
    void enrolStudent() {
        if (currentEnrolled >= capacity) {
            throw BatchFullException("Error: Cannot enrol! Selected dance batch is already FULL.");
        }
        currentEnrolled++;
        totalEnrolments++; 
    }
    static int getTotalEnrolments() {
        return totalEnrolments;
    }
    void displayBatchInfo() const {
        cout << left << setw(10) << batchId
             << setw(18) << styleName
             << "Rs. " << setw(10) << monthlyFee
             << currentEnrolled << "/" << capacity << endl;
    }
};
int Batch::totalEnrolments = 0;
class DanceSchool {
private:
    Batch batches[10];
    int batchCount;
    Student students[100];
    int studentCount;
    const char* fileName = "fees.txt";
public:
    DanceSchool() {
        batchCount = 0;
        studentCount = 0;
    }
    void addBatch(int id, const char* style, double fee, int cap) {
        if (batchCount < 10) {
            batches[batchCount++] = Batch(id, style, fee, cap);
        } else {
            cout << "Maximum batch limit reached!\n";
        }
    }
    void showBatches() const {
        cout << "\n- Available Dance Batches -\n";
        cout << left << setw(10) << "Batch ID"
             << setw(18) << "Dance Style"
             << setw(14) << "Monthly Fee"
             << "Seats" << endl;
        cout << "\n";
        for (int i = 0; i < batchCount; i++) {
            batches[i].displayBatchInfo();
        }
    }
    void enrolNewStudent(int sId, const char* sName, int bId) {
        int bIndex = -1;
        for (int i = 0; i < batchCount; i++) {
            if (batches[i].getBatchId() == bId) {
                bIndex = i;
                break;
            }
        }
        if (bIndex == -1) {
            cout << "Invalid Batch ID!\n";
            return;
        }
        try {
            batches[bIndex].enrolStudent();
            students[studentCount++] = Student(sId, sName, bId);
            cout << "Success: " << sName << " enrolled in "
                 << batches[bIndex].getStyleName() << " batch.\n";
            cout << "Total Enrolments in Dance School (Static Count): "
                 << Batch::getTotalEnrolments() << endl;
        } catch (const BatchFullException& e) {
            cout << "\n[EXCEPTION CAUGHT] " << e.what() << endl;
        }
    }
    void recordFeePayment(int sId) {
        int sIndex = -1;
        for (int i = 0; i < studentCount; i++) {
            if (students[i].getId() == sId) {
                sIndex = i;
                break;
            }
        }
        if (sIndex == -1) {
            cout << "Student ID not found!\n";
            return;
        }
        if (students[sIndex].isFeePaid()) {
            cout << "Fee is already paid for " << students[sIndex].getName() << ".\n";
            return;
        }
        double amount = 0.0;
        for (int i = 0; i < batchCount; i++) {
            if (batches[i].getBatchId() == students[sIndex].getBatchId()) {
                amount = batches[i].getMonthlyFee();
                break;
            }
        }
        students[sIndex].setFeePaid(true);
        ofstream outFile(fileName, ios::app);
        if (!outFile) {
            cout << "Error opening file for writing!\n";
            return;
        }
        outFile << students[sIndex].getId() << " "
                << students[sIndex].getBatchId() << " "
                << amount << " PAID\n";
        outFile.close();
        cout << "Fee of Rs. " << amount << " recorded and appended to " << fileName << ".\n";
    }
    void readFeeReportFromFile() const {
        ifstream inFile(fileName);
        cout << "\n--- Fee Payment Report (Read from " << fileName << ") ---\n";
        if (!inFile) {
            cout << "No payment records found yet (" << fileName << " does not exist).\n";
            return;
        }
        int sId, bId;
        double amt;
        char status[20];
        bool hasRecords = false;
        cout << left << setw(12) << "Student ID"
             << setw(12) << "Batch ID"
             << setw(14) << "Amount Paid"
             << "Status" << endl;
        cout << "\n";
        while (inFile >> sId >> bId >> amt >> status) {
            hasRecords = true;
            cout << left << setw(12) << sId
                 << setw(12) << bId
                 << "Rs. " << setw(10) << amt
                 << status << endl;
        }
        if (!hasRecords) {
            cout << "File is empty.\n";
        }
        inFile.close();
    }
    void printPendingFeeStudents() const {
        cout << "\n--- Students with Pending Fees ---\n";
        cout << left << setw(10) << "ID"
             << setw(22) << "Name"
             << setw(12) << "Batch ID"
             << "Status" << endl;
        cout << "\n";
        bool found = false;
        for (int i = 0; i < studentCount; i++) {
            if (!students[i].isFeePaid()) {
                students[i].display();
                found = true;
            }
        }
        if (!found) {
            cout << "All enrolled students have paid their fees!\n";
        }
    }
};
int main() {
    DanceSchool school;
    school.addBatch(101, "Hip-Hop", 1500.0, 5);
    school.addBatch(102, "Kathak", 1200.0, 2);
    school.addBatch(103, "Contemporary", 1800.0, 4);
    int choice;
    do {
        cout << "\n DANCE CLASS BATCH FEE MANAGER\n";
        cout << "1. View Dance Batches\n";
        cout << "2. Enrol Student in Batch\n";
        cout << "3. Record Fee Payment (Append to fees.txt)\n";
        cout << "4. View Paid Fee Report (Read from fees.txt)\n";
        cout << "5. Print Students with Pending Fees\n";
        cout << "6. Show Total Enrolments (Static Count)\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        if (choice == 1) {
            school.showBatches();
        } 
        else if (choice == 2) {
            int sId, bId;
            char name[50];
            cout << "Enter Student ID: ";
            cin >> sId;
            cout << "Enter Student Name (no spaces, e.g., Rahul_Sharma): ";
            cin >> name;
            school.showBatches();
            cout << "Enter Batch ID to enrol: ";
            cin >> bId;
            school.enrolNewStudent(sId, name, bId);
        } 
        else if (choice == 3) {
            int sId;
            cout << "Enter Student ID for fee payment: ";
            cin >> sId;
            school.recordFeePayment(sId);
        } 
        else if (choice == 4) {
            school.readFeeReportFromFile();
        } 
        else if (choice == 5) {
            school.printPendingFeeStudents();
        } 
        else if (choice == 6) {
            cout << "\nTotal Enrolments across all batches: "
                 << Batch::getTotalEnrolments() << endl;
        } 
        else if (choice == 7) {
            cout << "Exiting program...\n";
        } 
        else {
            cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 7);
    return 0;
}