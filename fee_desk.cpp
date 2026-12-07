#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

const int MAX_STUDENTS = 50;
const int MAX_RECORDS = 500;

// 1. Structure to store individual fee payment transactions
struct FeeRecord {
    string rollNo;
    int instalmentNo;
    double amountPaid;
    string date; // Format: DD-MM-YYYY
};

// 2. Structure to store each student's fee schedule
struct FeeSchedule {
    string rollNo;
    string studentName;
    double totalFee;
    double lateFine; // Fine applied if balance is pending
};

// 3. Main OOP Class managing the Fee Desk workflow
class FeeDesk {
private:
    FeeSchedule schedules[MAX_STUDENTS]; // Array of Objects (FeeSchedule)
    int studentCount;
    string filename;

    // Helper: Find student index in schedules array by Roll Number
    int findStudentIndex(const string& rollNo) const {
        for (int i = 0; i < studentCount; i++) {
            if (schedules[i].rollNo == rollNo) {
                return i;
            }
        }
        return -1;
    }

    // Helper: Read all payment records from fees.txt into an array of objects
    int loadRecords(FeeRecord records[]) const {
        ifstream inFile(filename);
        int count = 0;
        if (!inFile) {
            return 0; // File doesn't exist yet (no payments recorded)
        }
        while (count < MAX_RECORDS &&
               inFile >> records[count].rollNo
                      >> records[count].instalmentNo
                      >> records[count].amountPaid
                      >> records[count].date) {
            count++;
        }
        inFile.close();
        return count;
    }

    // Helper: Compute total amount paid by a specific student
    double computeAmountPaid(const string& rollNo, const FeeRecord records[], int recCount) const {
        double total = 0.0;
        for (int i = 0; i < recCount; i++) {
            if (records[i].rollNo == rollNo) {
                total += records[i].amountPaid;
            }
        }
        return total;
    }

public:
    // Constructor: Pre-loads sample fee schedules for immediate demo/testing
    FeeDesk(const string& file = "fees.txt") {
        filename = file;
        studentCount = 0;

        schedules[studentCount++] = {"CS101", "Aarav Sharma", 50000.00, 1500.00};
        schedules[studentCount++] = {"CS102", "Priya Verma",  50000.00, 1500.00};
        schedules[studentCount++] = {"CS103", "Rohan Gupta",  55000.00, 2000.00};
        schedules[studentCount++] = {"CS104", "Sneha Patel",  55000.00, 2000.00};
        schedules[studentCount++] = {"CS105", "Kabir Singh",  48000.00, 1000.00};
    }

    // Add a new student to the fee schedule array
    void addStudentSchedule() {
        if (studentCount >= MAX_STUDENTS) {
            cout << "\n[!] Schedule limit reached. Cannot add more students.\n";
            return;
        }

        FeeSchedule fs;
        cout << "\n--- Add Student Fee Schedule ---\n";
        cout << "Enter Roll Number (no spaces, e.g. CS106): ";
        cin >> fs.rollNo;
if (fs.rollNo == "0") {
            cout << "[!] Roll Number cannot be '0'. Operation cancelled.\n";
            return;
        }
            
        if (findStudentIndex(fs.rollNo) != -1) {
            cout << "[!] Student with Roll No " << fs.rollNo << " already exists.\n";
            return;
        }

        cin.ignore();
        cout << "Enter Student Name: ";
        getline(cin, fs.studentName);

        cout << "Enter Total Scheduled Fee (Rs.): ";
        cin >> fs.totalFee;

        cout << "Enter Late Fine Amount (Rs.): ";
        cin >> fs.lateFine;

        schedules[studentCount++] = fs;
        cout << "[+] Student schedule added successfully.\n";
    }

    // Display all registered student fee schedules
    void viewFeeSchedules() const {
        cout << "\n" << string(72, '=') << "\n";
        cout << setw(46) << "STUDENT FEE SCHEDULES" << "\n";
        cout << string(72, '=') << "\n";
        cout << left
             << setw(12) << "Roll No"
             << setw(24) << "Student Name"
             << right
             << setw(18) << "Total Fee (Rs.)"
             << setw(18) << "Late Fine (Rs.)" << "\n";
        cout << string(72, '-') << "\n";

        cout << fixed << setprecision(2);
        for (int i = 0; i < studentCount; i++) {
            cout << left
                 << setw(12) << schedules[i].rollNo
                 << setw(24) << schedules[i].studentName
                 << right
                 << setw(18) << schedules[i].totalFee
                 << setw(18) << schedules[i].lateFine << "\n";
        }
        cout << string(72, '=') << "\n";
    }

    // Function Overloading #1: Basic Formatted Payment Receipt
    void printReceipt(const FeeRecord& rec) const {
        cout << "\n" << string(46, '*') << "\n";
        cout << "*" << setw(33) << "COLLEGE FEE DESK RECEIPT" << setw(12) << "*\n";
        cout << string(46, '*') << "\n";
        cout << fixed << setprecision(2);
        cout << left << setw(20) << "  Roll Number"     << ": " << rec.rollNo << "\n";
        cout << left << setw(20) << "  Instalment No."  << ": #" << rec.instalmentNo << "\n";
        cout << left << setw(20) << "  Amount Paid"     << ": Rs. " << rec.amountPaid << "\n";
        cout << left << setw(20) << "  Payment Date"    << ": " << rec.date << "\n";
        cout << string(46, '-') << "\n";
        cout << "  Status: Payment Recorded Successfully\n";
        cout << string(46, '*') << "\n";
    }

    // Function Overloading #2: Detailed Receipt with Student Name & Pending Balance
    void printReceipt(const FeeRecord& rec, const string& studentName, double pendingAmount) const {
        cout << "\n" << string(50, '=') << "\n";
        cout << setw(38) << "OFFICIAL FEE PAYMENT RECEIPT" << "\n";
        cout << string(50, '=') << "\n";
        cout << fixed << setprecision(2);
        cout << left << setw(22) << "  Roll Number"      << ": " << rec.rollNo << "\n";
        cout << left << setw(22) << "  Student Name"     << ": " << studentName << "\n";
        cout << left << setw(22) << "  Instalment No."   << ": #" << rec.instalmentNo << "\n";
        cout << left << setw(22) << "  Payment Date"     << ": " << rec.date << "\n";
        cout << string(50, '-') << "\n";
        cout << left << setw(22) << "  Amount Paid Now"  << ": Rs. " << rec.amountPaid << "\n";
        cout << left << setw(22) << "  Remaining Balance"<< ": Rs. " << pendingAmount << "\n";
        cout << string(50, '=') << "\n";
        cout << "  Thank you! Keep this receipt for your records.\n";
        cout << string(50, '=') << "\n";
    }

    // Record a fee payment and append it to fees.txt
    void recordPayment() {
        FeeRecord rec;
        cout << "\n--- Record Fee Payment ---\n";
        cout << "Enter Roll Number: ";
        cin >> rec.rollNo;
        if(rec.rollNo == "0") {
            cout << "[!] Roll Number cannot be '0'. Operation cancelled.\n";
            return;
        }

        int idx = findStudentIndex(rec.rollNo);
        if (idx == -1) {
            cout << "[!] Warning: Roll No not in schedule. Recording as unscheduled payment.\n";
        }

        cout << "Enter Instalment Number (e.g., 1, 2, 3): ";
        cin >> rec.instalmentNo;

        cout << "Enter Amount Paid (Rs.): ";
        cin >> rec.amountPaid;

        if (rec.amountPaid <= 0) {
            cout << "[!] Invalid amount. Payment cancelled.\n";
            return;
        }

        cout << "Enter Date (DD-MM-YYYY): ";
        cin >> rec.date;

        // Append payment record to fees.txt
        ofstream outFile(filename, ios::app);
        if (!outFile) {
            cout << "[!] Error: Unable to open " << filename << " for writing.\n";
            return;
        }
        outFile << rec.rollNo << " "
                << rec.instalmentNo << " "
                << fixed << setprecision(2) << rec.amountPaid << " "
                << rec.date << "\n";
        outFile.close();

        // Call appropriate overloaded printReceipt() function
        if (idx != -1) {
            FeeRecord allRecords[MAX_RECORDS];
            int recCount = loadRecords(allRecords);
            double totalPaid = computeAmountPaid(rec.rollNo, allRecords, recCount);
            double pending = schedules[idx].totalFee - totalPaid;
            if (pending < 0) pending = 0.0;

            printReceipt(rec, schedules[idx].studentName, pending);
        } else {
            printReceipt(rec);
        }
    }

    // Read and display all payment transactions from fees.txt
    void viewAllPayments() const {
        FeeRecord records[MAX_RECORDS]; // Array of Objects (FeeRecord)
        int recCount = loadRecords(records);

        if (recCount == 0) {
            cout << "\n[i] No fee payments recorded in " << filename << " yet.\n";
            return;
        }

        cout << "\n" << string(64, '=') << "\n";
        cout << setw(44) << "ALL RECORDED FEE PAYMENTS" << "\n";
        cout << string(64, '=') << "\n";
        cout << left
             << setw(14) << "Roll No"
             << setw(15) << "Instalment"
             << right
             << setw(16) << "Amount (Rs.)"
             << setw(19) << "Payment Date" << "\n";
        cout << string(64, '-') << "\n";

        cout << fixed << setprecision(2);
        for (int i = 0; i < recCount; i++) {
            cout << left
                 << setw(14) << records[i].rollNo
                 << setw(15) << records[i].instalmentNo
                 << right
                 << setw(16) << records[i].amountPaid
                 << setw(19) << records[i].date << "\n";
        }
        cout << string(64, '=') << "\n";
    }

    // Match fees.txt against schedules array and generate Defaulter Report
    void generateDefaulterReport() const {
        FeeRecord records[MAX_RECORDS];
        int recCount = loadRecords(records);

        cout << "\n" << string(96, '=') << "\n";
        cout << setw(60) << "FEE DEFAULTER REPORT" << "\n";
        cout << string(96, '=') << "\n";
        cout << left
             << setw(10) << "Roll No"
             << setw(20) << "Student Name"
             << right
             << setw(14) << "Total Fee"
             << setw(14) << "Total Paid"
             << setw(14) << "Pending"
             << setw(11) << "Late Fine"
             << setw(13) << "Total Due" << "\n";
        cout << string(96, '-') << "\n";

        int defaulterCount = 0;
        double grandPending = 0.0;
        double grandFine = 0.0;

        cout << fixed << setprecision(2);
        for (int i = 0; i < studentCount; i++) {
            double paid = computeAmountPaid(schedules[i].rollNo, records, recCount);
            double pending = schedules[i].totalFee - paid;

            if (pending > 0.0) {
                double fine = schedules[i].lateFine;
                double totalDue = pending + fine;

                cout << left
                     << setw(10) << schedules[i].rollNo
                     << setw(20) << schedules[i].studentName
                     << right
                     << setw(14) << schedules[i].totalFee
                     << setw(14) << paid
                     << setw(14) << pending
                     << setw(11) << fine
                     << setw(13) << totalDue << "\n";

                defaulterCount++;
                grandPending += pending;
                grandFine += fine;
            }
        }

        if (defaulterCount == 0) {
            cout << setw(60) << "No defaulters! All student fees are cleared.\n";
        }

        cout << string(96, '-') << "\n";
        cout << "Total Defaulters : " << defaulterCount
             << "   |   Total Pending: Rs. " << grandPending
             << "   |   Total Fine: Rs. " << grandFine
             << "   |   Grand Due: Rs. " << (grandPending + grandFine) << "\n";
        cout << string(96, '=') << "\n";
    }
};

int main() {
    FeeDesk desk("fees.txt");
    int choice;

    do {
        cout << "\n========================================\n";
        cout << "   STUDENT FEE COLLECTION DESK SYSTEM   \n";
        cout << "========================================\n";
        cout << "1. View Student Fee Schedules\n";
        cout << "2. Add New Student Schedule\n";
        cout << "3. Record Fee Payment (Append & Receipt)\n";
        cout << "4. View All Payment Records (fees.txt)\n";
        cout << "5. Generate Defaulter Report\n";
        cout << "6. Exit\n";
        cout << "----------------------------------------\n";
        cout << "Enter your choice (1-6): ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "[!] Please enter a valid number.\n";
            continue;
        }

        switch (choice) {
            case 1:
                desk.viewFeeSchedules();
                break;
            case 2:
                desk.addStudentSchedule();
                break;
            case 3:
                desk.recordPayment();
                break;
            case 4:
                desk.viewAllPayments();
                break;
            case 5:
                desk.generateDefaulterReport();
                break;
            case 6:
                cout << "\nExiting Fee Desk System. Goodbye!\n";
                break;
            default:
                cout << "\n[!] Invalid choice. Please select between 1 and 6.\n";
        }
    } while (choice != 6);

    return 0;
}