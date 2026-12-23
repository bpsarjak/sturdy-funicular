#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <fstream>
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <cstdio>
#include <sstream>

using namespace std;

struct Employee
{
    int id;
    string name;
    int age;
    string gender;
    string department;
    string position;
    double salary;
};

vector<Employee> employees;

// Employee IDs start at 1001. nextEmployeeId only ever goes up,
// so the ID of a deleted employee is never used again.
const int FIRST_EMPLOYEE_ID = 1001;
int nextEmployeeId = FIRST_EMPLOYEE_ID;

const string EMPLOYEE_FILE = "employee_records.txt";
const string PAYROLL_FILE = "payroll_records.txt";

const double MAX_AMOUNT = 100000000.0;   // upper limit for any money entry

// Function declarations
void clearScreen();
void showHeading(string heading);
void pauseScreen();

int readInt(string message);
double readDouble(string message);
string readText(string message);
string readGender(string message);

string toLowerCase(string text);
int findEmployeeById(int id);

void displayEmployeeDetails(Employee emp);
void addEmployee();
void displayEmployees();
void searchEmployee();
void updateEmployee();
void deleteEmployee();
void calculateSalary();
void departmentDetails();

bool saveData();
void loadData();
bool cleanName(const string &raw, string &result);
string readName(string message);
bool replaceFile(const string &tempName, const string &fileName);
void loadPayroll();
bool openDataFile(ifstream &file, const string &fileName);
void stopOnBadRecord(const string &fileName, int lineNumber);
void viewPayrollHistory();

// Read one line and remove extra spaces
string readLine()
{
    string line;
    if (!getline(cin, line))
    {
        cout << "\nInput closed. Exiting.\n";
        exit(0);
    }

    size_t start = line.find_first_not_of(" \t\r");
    if (start == string::npos)
        return "";

    size_t end = line.find_last_not_of(" \t\r");
    return line.substr(start, end - start + 1);
}

// Read a sensible age
int readAge(string message)
{
    while (true)
    {
        int age = readInt(message);
        if (age > 0 && age <= 100)
            return age;

        cout << "Age must be between 1 and 100.\n";
    }
}

// Shorten long text so tables stay aligned
string fit(string text, size_t width)
{
    if (text.size() < width)
        return text;

    return text.substr(0, width - 2) + ".";
}

// Clear screen
void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Display heading
void showHeading(string heading)
{
    cout << "========================================\n";
    cout << "       EMPLOYEE RECORD SYSTEM\n";
    cout << "========================================\n";
    cout << "          " << heading << "\n";
    cout << "========================================\n\n";
}

// Pause screen
void pauseScreen()
{
    cout << "\nPress Enter to continue...";
    string unused;
    getline(cin, unused);
}

// Read integer
int readInt(string message)
{
    int value;
    string line;

    while (true)
    {
        cout << message;
        line = readLine();

        stringstream input(line);

        if (input >> value)
        {
            input >> ws;

            if (input.eof())
                return value;
        }

        cout << "Invalid input. Please enter a whole number.\n";
    }
}

// Read decimal number
double readDouble(string message)
{
    double value;
    string line;

    while (true)
    {
        cout << message;
        line = readLine();

        stringstream input(line);

        if (input >> value)
        {
            input >> ws;

            if (input.eof() && value >= 0 && value <= MAX_AMOUNT)
                return value;
        }

        cout << "Invalid input. Enter a number from 0 to 100000000 (no commas).\n";
    }
}

// Read text
string readText(string message)
{
    string value;

    while (true)
    {
        cout << message;
        value = readLine();

        if (!value.empty())
            return value;

        cout << "Input cannot be empty. Try again.\n";
    }
}

// Check a name and tidy its spacing.
// Allowed: letters, spaces, hyphens, apostrophes and periods (at least one letter).
bool cleanName(const string &raw, string &result)
{
    stringstream words(raw);      // >> skips leading, trailing and repeated spaces
    string word, joined;

    while (words >> word)
        joined += (joined.empty() ? "" : " ") + word;

    bool hasLetter = false;

    for (unsigned char c : joined)
    {
        if (isalpha(c))
            hasLetter = true;
        else if (c != ' ' && c != '-' && c != '\'' && c != '.')
            return false;
    }

    result = joined;
    return hasLetter;
}

// Keep asking until a valid name is entered
string readName(string message)
{
    while (true)
    {
        cout << message;
        string name;

        if (cleanName(readLine(), name))
            return name;

        cout << "Invalid name. Use letters, spaces, hyphens, apostrophes and periods only;\n"
             << "numbers and empty names are not allowed.\n";
    }
}

// Read gender with validation
string readGender(string message)
{
    while (true)
    {
        cout << message;
        string lower = toLowerCase(readLine());

        if (lower == "male")
            return "Male";

        if (lower == "female")
            return "Female";

        cout << "Invalid gender. Please enter Male or Female only.\n";
    }
}

// Convert text to lowercase
string toLowerCase(string text)
{
    transform(text.begin(), text.end(), text.begin(),
        [](unsigned char c)
        {
            return static_cast<char>(tolower(c));
        });

    return text;
}

// Find employee by ID
int findEmployeeById(int id)
{
    for (int i = 0; i < static_cast<int>(employees.size()); i++)
    {
        if (employees[i].id == id)
            return i;
    }

    return -1;
}

// Display complete employee details
void displayEmployeeDetails(Employee emp)
{
    cout << "Employee ID: " << emp.id << "\n";
    cout << "Name: " << emp.name << "\n";
    cout << "Age: " << emp.age << "\n";
    cout << "Gender: " << emp.gender << "\n";
    cout << "Department: " << emp.department << "\n";
    cout << "Position: " << emp.position << "\n";
    cout << "Monthly Salary: " << fixed
         << setprecision(2) << emp.salary << "\n";
}

// Add new employee
void addEmployee()
{
    clearScreen();
    showHeading("ADD NEW EMPLOYEE");

    Employee emp;

    emp.id = nextEmployeeId;      // assigned automatically

    emp.name = readName("Enter Name: ");
    emp.age = readAge("Enter Age: ");
    emp.gender = readGender("Enter Gender (Male/Female): ");
    emp.department = readText("Enter Department: ");
    emp.position = readText("Enter Position: ");
    emp.salary = readDouble("Enter Monthly Salary: ");

    // Review and correction screen
    while (true)
    {
        clearScreen();
        showHeading("REVIEW EMPLOYEE DETAILS");

        displayEmployeeDetails(emp);

        cout << "\n1. Confirm and Save\n";
        cout << "2. Edit Details\n";
        cout << "3. Cancel\n\n";

        int choice = readInt("Enter your choice: ");

        if (choice == 1)
        {
            employees.push_back(emp);
            nextEmployeeId++;

            if (!saveData())
            {
                employees.pop_back();
                nextEmployeeId--;
                cout << "Error: could not save. Employee not added.\n";
                return;
            }

            clearScreen();
            showHeading("EMPLOYEE ADDED");

            cout << "Employee added successfully!\n";
            cout << "Assigned Employee ID: " << emp.id << "\n";
            return;
        }
        else if (choice == 2)
        {
            clearScreen();
            showHeading("EDIT EMPLOYEE DETAILS");

            cout << "1. Name\n2. Age\n3. Gender\n";
            cout << "4. Department\n5. Position\n6. Monthly Salary\n\n";

            int field = readInt("Select field to edit: ");

            switch (field)
            {
                case 1: emp.name = readName("Enter New Name: "); break;
                case 2: emp.age = readAge("Enter New Age: "); break;
                case 3: emp.gender = readGender("Enter New Gender (Male/Female): "); break;
                case 4: emp.department = readText("Enter New Department: "); break;
                case 5: emp.position = readText("Enter New Position: "); break;
                case 6: emp.salary = readDouble("Enter New Monthly Salary: "); break;
                default:
                    cout << "Invalid choice.\n";
                    pauseScreen();
            }
        }
        else if (choice == 3)
        {
            cout << "\nEmployee addition cancelled.\n";
            return;
        }
        else
        {
            cout << "\nInvalid choice.\n";
            pauseScreen();
        }
    }
}

// Display all employees
void displayEmployees()
{
    clearScreen();
    showHeading("ALL EMPLOYEE RECORDS");

    if (employees.empty())
    {
        cout << "No employee records found.\n";
        return;
    }

    cout << left
         << setw(8) << "ID"
         << setw(20) << "Name"
         << setw(8) << "Age"
         << setw(12) << "Gender"
         << setw(18) << "Department"
         << setw(18) << "Position"
         << setw(12) << "Salary" << "\n";

    cout << string(96, '-') << "\n";

    for (const Employee &emp : employees)
    {
        cout << left
             << setw(8) << emp.id
             << setw(20) << fit(emp.name, 20)
             << setw(8) << emp.age
             << setw(12) << emp.gender
             << setw(18) << fit(emp.department, 18)
             << setw(18) << fit(emp.position, 18)
             << fixed << setprecision(2)
             << setw(12) << emp.salary << "\n";
    }
}

// Search employee
void searchEmployee()
{
    clearScreen();
    showHeading("SEARCH EMPLOYEE");

    cout << "1. Search by ID\n";
    cout << "2. Search by Name\n\n";

    int choice = readInt("Enter your choice: ");

    clearScreen();
    showHeading("SEARCH RESULTS");

    bool found = false;

    if (choice == 1)
    {
        int id = readInt("Enter Employee ID: ");
        int index = findEmployeeById(id);

        if (index != -1)
        {
            displayEmployeeDetails(employees[index]);
            found = true;
        }
    }
    else if (choice == 2)
    {
        string name = toLowerCase(readName("Enter full or partial name: "));

        for (const Employee &emp : employees)
        {
            if (toLowerCase(emp.name).find(name) != string::npos)
            {
                cout << "\nEmployee Found:\n\n";
                displayEmployeeDetails(emp);
                found = true;
            }
        }
    }
    else
    {
        cout << "Invalid choice.\n";
        return;
    }

    if (!found)
        cout << "\nNo matching employee found.\n";
}

// Update employee
void updateEmployee()
{
    clearScreen();
    showHeading("UPDATE EMPLOYEE");

    int id = readInt("Enter Employee ID to update: ");
    int index = findEmployeeById(id);

    if (index == -1)
    {
        cout << "\nEmployee not found.\n";
        return;
    }

    Employee updated = employees[index];

    clearScreen();
    showHeading("CURRENT EMPLOYEE DETAILS");

    displayEmployeeDetails(updated);

    cout << "\nSelect fields to update.\n";
    cout << "Enter multiple numbers separated by spaces.\n";
    cout << "Example: 1 3 6\n";
    cout << "Enter 0 to cancel.\n\n";

    cout << "1. Name\n2. Age\n3. Gender\n";
    cout << "4. Department\n5. Position\n6. Monthly Salary\n\n";

    vector<int> choices;
    string line;
    bool valid = false;

    while (!valid)
    {
        cout << "Your choices: ";
        line = readLine();

        stringstream input(line);
        int choice;

        choices.clear();
        valid = true;

        while (input >> choice)
        {
            if (choice < 0 || choice > 6 ||
                find(choices.begin(), choices.end(), choice) != choices.end())
            {
                valid = false;
                break;
            }

            choices.push_back(choice);
        }

        if (!input.eof() || choices.empty())
            valid = false;

        if (find(choices.begin(), choices.end(), 0) != choices.end()
            && choices.size() != 1)
        {
            valid = false;
        }

        if (!valid)
            cout << "Invalid selection. Enter valid numbers without repeating them.\n";
    }

    if (choices.size() == 1 && choices[0] == 0)
    {
        cout << "\nUpdate cancelled.\n";
        return;
    }

    // Enter all selected details consecutively
    clearScreen();
    showHeading("ENTER NEW EMPLOYEE DETAILS");

    for (int choice : choices)
    {
        switch (choice)
        {
            case 1: updated.name = readName("Enter New Name: "); break;
            case 2: updated.age = readAge("Enter New Age: "); break;
            case 3: updated.gender = readGender("Enter New Gender (Male/Female): "); break;
            case 4: updated.department = readText("Enter New Department: "); break;
            case 5: updated.position = readText("Enter New Position: "); break;
            case 6: updated.salary = readDouble("Enter New Monthly Salary: "); break;
        }
    }

    // Review changes before saving
    while (true)
    {
        clearScreen();
        showHeading("REVIEW UPDATED DETAILS");

        displayEmployeeDetails(updated);

        cout << "\n1. Confirm and Save Changes\n";
        cout << "2. Edit More Details\n";
        cout << "3. Cancel Changes\n\n";

        int choice = readInt("Enter your choice: ");

        if (choice == 1)
        {
            Employee old = employees[index];
            employees[index] = updated;

            if (!saveData())
            {
                employees[index] = old;
                cout << "Error: could not save. Record not changed.\n";
                return;
            }

            clearScreen();
            showHeading("UPDATE COMPLETED");

            cout << "Employee record updated successfully!\n";
            return;
        }
        else if (choice == 2)
        {
            clearScreen();
            showHeading("EDIT EMPLOYEE DETAILS");

            cout << "1. Name\n2. Age\n3. Gender\n";
            cout << "4. Department\n5. Position\n6. Monthly Salary\n\n";

            int field = readInt("Select field to edit: ");

            switch (field)
            {
                case 1: updated.name = readName("Enter New Name: "); break;
                case 2: updated.age = readAge("Enter New Age: "); break;
                case 3: updated.gender = readGender("Enter New Gender (Male/Female): "); break;
                case 4: updated.department = readText("Enter New Department: "); break;
                case 5: updated.position = readText("Enter New Position: "); break;
                case 6: updated.salary = readDouble("Enter New Monthly Salary: "); break;
                default:
                    cout << "Invalid choice.\n";
                    pauseScreen();
            }
        }
        else if (choice == 3)
        {
            cout << "\nChanges cancelled. Original record retained.\n";
            return;
        }
        else
        {
            cout << "\nInvalid choice.\n";
            pauseScreen();
        }
    }
}

// Delete employee
void deleteEmployee()
{
    clearScreen();
    showHeading("DELETE EMPLOYEE");

    int id = readInt("Enter Employee ID to delete: ");
    int index = findEmployeeById(id);

    if (index == -1)
    {
        cout << "\nEmployee not found.\n";
        return;
    }

    cout << "\nEmployee Name: " << employees[index].name << "\n";

    string confirmation = readText("Type yes to confirm deletion: ");

    if (toLowerCase(confirmation) == "yes")
    {
        Employee removed = employees[index];
        employees.erase(employees.begin() + index);

        if (!saveData())
        {
            employees.insert(employees.begin() + index, removed);
            cout << "Error: could not save. Employee not deleted.\n";
            return;
        }

        clearScreen();
        showHeading("EMPLOYEE DELETED");

        cout << "Employee deleted successfully.\n";
    }
    else
    {
        cout << "\nDeletion cancelled.\n";
    }
}

// =====================================================================
//  PAYROLL MODULE - Nepal, Fiscal Year 2083/84 (2026/27)
//  All legal rates and limits are kept in this one settings block.
//  When the law or the fiscal year changes, edit ONLY these values.
// =====================================================================
const string PAYROLL_FISCAL_YEAR = "2083/84";
const int PAYROLL_START_BS_YEAR = 2083;          // BS year in which the fiscal year starts (Shrawan)

// Social Security Fund (SSF) rates
const double EMPLOYEE_SSF_RATE = 0.11;           // deducted from the employee's salary
const double EMPLOYER_SSF_RATE = 0.20;           // paid by the employer (used only in the tax calculation)

// SSF First Amendment Ordinance, 2083 (issued 22 Mangsir 2083 = 8 Dec 2026)
const double SSF_MIN_CONTRIBUTABLE_SHARE = 0.60; // contributable income >= 60% of remuneration
const int SSF_RULE_START_MONTH = 5;              // 5 = Mangsir (first month of fiscal year = 1)

// Income tax: retirement-fund deduction and treatment of employer SSF
const double RETIREMENT_DEDUCTION_LIMIT = 500000.0;
const double RETIREMENT_DEDUCTION_SHARE = 1.0 / 3.0;
const double FEMALE_REBATE_RATE = 0.10;          // resident woman with employment income only
// Employer SSF / fund contributions count as the employee's income (assessable),
// and are then deductible together with the employee's own share, within the limit.

// Progressive income tax slabs (annual). 'limit' is the upper end of each band.
struct TaxSlab
{
    double limit;
    double rate;
};

const int TAX_SLAB_COUNT = 5;
const TaxSlab TAX_SLABS[TAX_SLAB_COUNT] = {
    {1000000.0, 0.01},   // first 10,00,000  : 1% (waived for SSF contributors)
    {1500000.0, 0.10},   // next   5,00,000  : 10%
    {2500000.0, 0.20},   // next  10,00,000  : 20%
    {4000000.0, 0.27},   // next  15,00,000  : 27%
    {1.0e15,    0.29}    // above 40,00,000  : 29% (27% + 2%)
};

// Nepali months in fiscal-year order (Shrawan is month 1)
const string MONTH_NAMES[12] = {
    "Shrawan", "Bhadra", "Ashwin", "Kartik", "Mangsir", "Poush",
    "Magh", "Falgun", "Chaitra", "Baisakh", "Jestha", "Asar"};

// What the user enters (plus year-to-date figures) for one salary calculation
struct PayrollInput
{
    int month = 1;                   // 1 to 12 (Shrawan = 1)
    bool ssfMember = false;          // registered in SSF?
    bool ssfDepositing = false;      // are SSF contributions actually being deposited?
    double fundEmployee = 0;         // employee share to another approved fund (PF/CIT/pension)
    double fundEmployer = 0;         // employer share to that fund
    bool pensionFund = false;        // is that fund an approved PENSION fund?
    bool femaleRebate = false;
    double fixedAllowance = 0, overtime = 0, advance = 0, otherDeduction = 0;

    // Totals for the earlier months of this fiscal year
    double priorGross = 0, priorOwn = 0, priorEmployer = 0, priorTax = 0;
};

struct PayrollResult
{
    double basic = 0, gross = 0;
    double contributableIncome = 0, employeeSSF = 0, employerSSF = 0;
    double annualAssessable = 0, retirementDeduction = 0, annualTaxable = 0;
    bool firstSlabExempt = false;
    double rebate = 0, annualTax = 0, monthlyTax = 0;
    double totalDeductions = 0, net = 0;
};

// One saved salary sheet. Employee details are copied, so later edits
// or deletion of the employee do not change history.
struct PayrollRecord
{
    int id = 0;
    string name, department, position, fiscalYear;
    PayrollInput in;
    PayrollResult r;
};

vector<PayrollRecord> payrolls;

// Round money to 2 decimal places
double roundMoney(double value)
{
    long long paisa = static_cast<long long>(value * 100 + (value >= 0 ? 0.5 : -0.5));
    return paisa / 100.0;
}

// Format an amount in the Nepali style: 12,34,567.00
string formatNPR(double amount)
{
    bool negative = amount < 0;
    if (negative)
        amount = -amount;

    long long paisa = static_cast<long long>(amount * 100 + 0.5);
    long long rupees = paisa / 100;
    int remainder = static_cast<int>(paisa % 100);

    string digits = to_string(rupees);
    string grouped;
    int count = static_cast<int>(digits.size());

    for (int i = 0; i < count; i++)
    {
        grouped += digits[i];
        int left = count - 1 - i;
        if (left == 3 || (left > 3 && (left - 3) % 2 == 0))
            grouped += ',';
    }

    string result = grouped + "." + (remainder < 10 ? "0" : "") + to_string(remainder);
    return negative ? "-" + result : result;
}

// Name and BS year of a salary month, e.g. "Poush 2083"
string salaryMonthText(int month)
{
    int year = (month <= 9) ? PAYROLL_START_BS_YEAR : PAYROLL_START_BS_YEAR + 1;
    return MONTH_NAMES[month - 1] + " " + to_string(year);
}

// Read yes or no
bool readYesNo(string message)
{
    while (true)
    {
        cout << message;
        string answer = toLowerCase(readLine());

        if (answer == "y" || answer == "yes")
            return true;
        if (answer == "n" || answer == "no")
            return false;

        cout << "Please enter y or n.\n";
    }
}

// Read the salary month (1 to 12)
int readSalaryMonth()
{
    cout << "\nSalary months (fiscal year " << PAYROLL_FISCAL_YEAR << "):\n";
    for (int i = 0; i < 12; i++)
        cout << "  " << setw(2) << (i + 1) << ". " << salaryMonthText(i + 1) << "\n";

    while (true)
    {
        int month = readInt("Select salary month (1-12): ");
        if (month >= 1 && month <= 12)
            return month;

        cout << "Month must be between 1 and 12.\n";
    }
}

// ---------- Payroll history lookup ----------

// Index of the saved record for this employee and month, or -1
int findPayroll(int id, const string &fiscalYear, int month)
{
    for (int i = 0; i < static_cast<int>(payrolls.size()); i++)
    {
        if (payrolls[i].id == id && payrolls[i].fiscalYear == fiscalYear &&
            payrolls[i].in.month == month)
            return i;
    }
    return -1;
}

// Fill the year-to-date totals from the latest earlier record.
// Months with no record are asked about, because guessing would give wrong tax.
void readYearToDate(int id, PayrollInput &in)
{
    int lastMonth = 0;

    for (int month = in.month - 1; month >= 1 && lastMonth == 0; month--)
    {
        int index = findPayroll(id, PAYROLL_FISCAL_YEAR, month);
        if (index == -1)
            continue;

        const PayrollRecord &p = payrolls[index];
        const PayrollResult &r = p.r;

        in.priorGross = p.in.priorGross + r.gross;
        in.priorOwn = p.in.priorOwn + r.employeeSSF + p.in.fundEmployee;
        in.priorEmployer = p.in.priorEmployer + r.employerSSF + p.in.fundEmployer;
        in.priorTax = p.in.priorTax + r.monthlyTax;
        lastMonth = month;
    }

    int missing = in.month - 1 - lastMonth;
    if (missing == 0)
        return;

    cout << "\nNo saved payroll for " << missing << " earlier month(s), after "
         << (lastMonth ? salaryMonthText(lastMonth) : string("the fiscal year began")) << ".\n"
         << "Enter TOTALS for those months (enter 0 if the employee was not paid).\n";

    double gross = readDouble("Total gross salary paid: ");
    if (gross == 0)
        return;

    in.priorGross += gross;
    in.priorOwn += readDouble("Total employee SSF/fund contributions: ");
    in.priorEmployer += readDouble("Total employer SSF/fund contributions: ");
    in.priorTax += readDouble("Total income tax already withheld: ");
}

// Ask only for the payroll details that are not stored in the employee record
PayrollInput readPayrollInput(const Employee &emp, int month)
{
    PayrollInput in;
    in.month = month;

    in.ssfMember = readYesNo("\nIs the employee registered in SSF? (y/n): ");
    if (in.ssfMember)
        in.ssfDepositing = readYesNo("Are SSF contributions being deposited for this month? (y/n): ");

    if (readYesNo("Any other approved retirement fund (PF/CIT/pension fund)? (y/n): "))
    {
        in.fundEmployee = readDouble("Employee contribution this month (NPR): ");
        in.fundEmployer = readDouble("Employer contribution this month (NPR): ");
        in.pensionFund = readYesNo("Is it an approved PENSION fund (waives the 1% tax)? (y/n): ");
    }

    if (emp.gender == "Female")
        in.femaleRebate = readYesNo("Resident woman with ONLY employment income (10% tax rebate)? (y/n): ");

    in.fixedAllowance = readDouble("Fixed monthly allowances (NPR): ");
    in.overtime = readDouble("Overtime pay for this month (NPR): ");
    in.advance = readDouble("Advance salary recovered this month (NPR): ");
    in.otherDeduction = readDouble("Other deductions this month (NPR): ");

    readYearToDate(emp.id, in);
    return in;
}

// ---------- 1. SSF contributions ----------

// Contributable income = greater of basic salary and 60% of (basic + fixed allowances).
// Overtime is not included. Before the ordinance month only basic salary is used.
double calculateContributableIncome(double basic, double fixedAllowance, int month)
{
    if (month < SSF_RULE_START_MONTH)
        return basic;

    double minimum = SSF_MIN_CONTRIBUTABLE_SHARE * (basic + fixedAllowance);
    return basic > minimum ? basic : minimum;
}

// ---------- 2. Annual taxable income ----------

// Annual income = actual earlier months + this month + expected remaining months.
// Remaining months use basic + fixed allowance only (overtime is not repeated).
void calculateAnnualTaxableIncome(PayrollResult &r, const PayrollInput &in)
{
    int remaining = 12 - in.month;

    double annualGross = in.priorGross + r.gross + remaining * (r.basic + in.fixedAllowance);
    double own = in.priorOwn + r.employeeSSF + in.fundEmployee + remaining * in.fundEmployee;
    double employer = in.priorEmployer + r.employerSSF + in.fundEmployer + remaining * in.fundEmployer;

    if (in.ssfMember && in.ssfDepositing)
    {
        for (int month = in.month + 1; month <= 12; month++)
        {
            double base = roundMoney(calculateContributableIncome(r.basic, in.fixedAllowance, month));
            own += roundMoney(base * EMPLOYEE_SSF_RATE);
            employer += roundMoney(base * EMPLOYER_SSF_RATE);
        }
    }

    r.annualAssessable = roundMoney(annualGross + employer);

    // Deduction = lowest of actual contributions, 1/3 of assessable income, fixed limit
    double limit = min(r.annualAssessable * RETIREMENT_DEDUCTION_SHARE, RETIREMENT_DEDUCTION_LIMIT);
    r.retirementDeduction = roundMoney(min(own + employer, limit));

    r.annualTaxable = roundMoney(max(0.0, r.annualAssessable - r.retirementDeduction));
}

// ---------- 3. Progressive income tax ----------

// Tax on the part of the income that falls inside one band.
// exempt = true waives only the 1% band; all higher bands are still taxed.
double taxInSlab(double taxableIncome, int slab, bool exempt)
{
    double lower = (slab == 0) ? 0 : TAX_SLABS[slab - 1].limit;
    double amount = min(taxableIncome, TAX_SLABS[slab].limit) - lower;

    if (amount <= 0 || (slab == 0 && exempt))
        return 0;

    return amount * TAX_SLABS[slab].rate;
}

double calculateProgressiveTax(double taxableIncome, bool exempt)
{
    double tax = 0;
    for (int i = 0; i < TAX_SLAB_COUNT; i++)
        tax += taxInSlab(taxableIncome, i, exempt);
    return tax;
}

// ---------- 4. Monthly tax withholding ----------

// Tax still owed for the year, spread over this and the remaining months
double calculateMonthlyTax(double annualTax, double alreadyWithheld, int month)
{
    return roundMoney(max(0.0, annualTax - alreadyWithheld) / (13 - month));
}

// ---------- 5. Complete calculation ----------

PayrollResult calculatePayroll(double basicSalary, const PayrollInput &in)
{
    PayrollResult r;

    r.basic = basicSalary;
    r.gross = roundMoney(r.basic + in.fixedAllowance + in.overtime);

    if (in.ssfMember && in.ssfDepositing)
    {
        r.contributableIncome = roundMoney(calculateContributableIncome(r.basic, in.fixedAllowance, in.month));
        r.employeeSSF = roundMoney(r.contributableIncome * EMPLOYEE_SSF_RATE);
        r.employerSSF = roundMoney(r.contributableIncome * EMPLOYER_SSF_RATE);
    }

    // The 1% waiver needs an actual contribution, not just SSF registration
    r.firstSlabExempt = r.employeeSSF + r.employerSSF > 0 ||
                        (in.pensionFund && in.fundEmployee + in.fundEmployer > 0);

    calculateAnnualTaxableIncome(r, in);

    double tax = calculateProgressiveTax(r.annualTaxable, r.firstSlabExempt);
    r.rebate = roundMoney(in.femaleRebate ? tax * FEMALE_REBATE_RATE : 0);
    r.annualTax = roundMoney(tax - r.rebate);
    r.monthlyTax = calculateMonthlyTax(r.annualTax, in.priorTax, in.month);

    r.totalDeductions = roundMoney(r.employeeSSF + in.fundEmployee + r.monthlyTax +
                                   in.advance + in.otherDeduction);
    r.net = roundMoney(r.gross - r.totalDeductions);
    return r;
}

// ---------- 6. Salary sheet ----------

const int SHEET_WIDTH = 62;

void printLine(char symbol)
{
    cout << string(SHEET_WIDTH, symbol) << "\n";
}

void printCentered(string text)
{
    int space = (SHEET_WIDTH - static_cast<int>(text.size())) / 2;
    if (space < 0)
        space = 0;
    cout << string(space, ' ') << text << "\n";
}

void printSectionTitle(string title)
{
    cout << "\n" << title << "\n";
    printLine('-');
}

void printTextRow(string label, string value)
{
    cout << left << setw(22) << label << ": " << value << "\n";
}

void printMoneyRow(string label, double amount)
{
    cout << left << setw(38) << label << "NPR " << right << setw(17)
         << formatNPR(amount) << left << "\n";
}

// Built only from the saved record, so history looks the same as the original
void printSalarySheet(const PayrollRecord &p)
{
    const PayrollInput &in = p.in;
    const PayrollResult &r = p.r;
    int year = stoi(p.fiscalYear) + (in.month <= 9 ? 0 : 1);

    printLine('=');
    printCentered("EMPLOYEE SALARY SHEET");
    printCentered("Fiscal Year " + p.fiscalYear);
    printLine('=');

    printSectionTitle("EMPLOYEE INFORMATION");
    printTextRow("Employee ID", to_string(p.id));
    printTextRow("Employee Name", p.name);
    printTextRow("Department", p.department);
    printTextRow("Designation", p.position);
    printTextRow("Salary Month", MONTH_NAMES[in.month - 1] + " " + to_string(year));
    printTextRow("SSF Member", in.ssfMember ? (in.ssfDepositing ? "Yes, contributing" : "Yes, NOT contributing") : "No");

    printSectionTitle("EARNINGS");
    printMoneyRow("Basic Salary", r.basic);
    printMoneyRow("Fixed Allowances", in.fixedAllowance);
    printMoneyRow("Overtime Pay", in.overtime);
    printLine('-');
    printMoneyRow("GROSS SALARY", r.gross);

    printSectionTitle("DEDUCTIONS");
    printMoneyRow("Employee SSF (11%)", r.employeeSSF);
    printMoneyRow("Retirement/Pension Fund", in.fundEmployee);
    printMoneyRow("Income Tax (this month, estimate)", r.monthlyTax);
    printMoneyRow("Advance Salary", in.advance);
    printMoneyRow("Other Deductions", in.otherDeduction);
    printLine('-');
    printMoneyRow("TOTAL DEDUCTIONS", r.totalDeductions);

    cout << "\n";
    printLine('=');
    printMoneyRow("NET SALARY PAYABLE", r.net);
    printLine('=');

    printSectionTitle("ANNUAL TAX ESTIMATE");
    printMoneyRow("SSF Base (Contributable Income)", r.contributableIncome);
    printMoneyRow("Employer SSF (not deducted)", r.employerSSF);
    printMoneyRow("Employer Fund (not deducted)", in.fundEmployer);
    printMoneyRow("Annual Assessable Income", r.annualAssessable);
    printMoneyRow("Retirement Fund Deduction", r.retirementDeduction);
    printMoneyRow("Annual Taxable Income", r.annualTaxable);

    const char *labels[TAX_SLAB_COUNT] = {
        "  1% band (first 10 lakh)", "  10% band (10 to 15 lakh)", "  20% band (15 to 25 lakh)",
        "  27% band (25 to 40 lakh)", "  29% band (above 40 lakh)"};

    for (int i = 0; i < TAX_SLAB_COUNT; i++)
        printMoneyRow(labels[i], taxInSlab(r.annualTaxable, i, r.firstSlabExempt));

    printTextRow("1% exemption", r.firstSlabExempt ? "Yes (SSF/pension contributor)"
                                                   : "No (no qualifying contribution)");
    printMoneyRow("Female Rebate (10%)", r.rebate);
    printMoneyRow("Estimated Annual Tax", r.annualTax);
    printMoneyRow("Tax Withheld in Earlier Months", in.priorTax);

    if (in.priorTax > r.annualTax)
        cout << "Note: more tax was withheld than now estimated; settle at year end.\n";

    cout << "This is withholding based on a projection, not the final annual liability.\n";
}

// ---------- 7. Payroll file ----------

// The numbers of a record in the order they are stored in the file
vector<double *> numberFields(PayrollRecord &p)
{
    PayrollInput &in = p.in;
    PayrollResult &r = p.r;

    return {&in.fundEmployee, &in.fundEmployer, &in.fixedAllowance, &in.overtime,
            &in.advance, &in.otherDeduction, &in.priorGross, &in.priorOwn,
            &in.priorEmployer, &in.priorTax, &r.basic, &r.gross,
            &r.contributableIncome, &r.employeeSSF, &r.employerSSF,
            &r.annualAssessable, &r.retirementDeduction, &r.annualTaxable,
            &r.rebate, &r.annualTax, &r.monthlyTax, &r.totalDeductions, &r.net};
}

bool savePayroll()
{
    ofstream file("payroll_records.tmp");

    for (PayrollRecord p : payrolls)
    {
        file << p.id << " " << quoted(p.name) << " " << quoted(p.department) << " "
             << quoted(p.position) << " " << quoted(p.fiscalYear) << " " << p.in.month << " "
             << p.in.ssfMember << " " << p.in.ssfDepositing << " " << p.in.pensionFund << " "
             << p.in.femaleRebate << " " << p.r.firstSlabExempt;

        for (double *value : numberFields(p))
            file << " " << setprecision(17) << *value;

        file << " END\n";
    }

    file.close();

    if (!file)
        return false;

    return replaceFile("payroll_records.tmp", PAYROLL_FILE);
}

void loadPayroll()
{
    ifstream file;

    if (!openDataFile(file, PAYROLL_FILE))
        return;

    string line;
    int lineNumber = 0;

    while (getline(file, line))
    {
        lineNumber++;

        if (line.find_first_not_of(" \t\r") == string::npos)
            continue;

        stringstream input(line);
        PayrollRecord p;
        string end, extra;

        input >> p.id >> quoted(p.name) >> quoted(p.department) >> quoted(p.position)
              >> quoted(p.fiscalYear) >> p.in.month >> p.in.ssfMember >> p.in.ssfDepositing
              >> p.in.pensionFund >> p.in.femaleRebate >> p.r.firstSlabExempt;

        for (double *value : numberFields(p))
            input >> *value;

        input >> end;

        bool yearOk = p.fiscalYear.size() >= 4 &&
                      p.fiscalYear.find_first_not_of("0123456789") >= 4;

        if (!input || end != "END" || (input >> extra) || p.id <= 0 || !yearOk ||
            p.in.month < 1 || p.in.month > 12 ||
            findPayroll(p.id, p.fiscalYear, p.in.month) != -1)
        {
            stopOnBadRecord(PAYROLL_FILE, lineNumber);
        }

        payrolls.push_back(p);

        // Extra protection against reusing an ID if the employee file is lost
        nextEmployeeId = max(nextEmployeeId, p.id + 1);
    }
}

// Calculate salary and save it
void calculateSalary()
{
    clearScreen();
    showHeading("SALARY CALCULATION");

    int id = readInt("Enter Employee ID: ");
    int index = findEmployeeById(id);

    if (index == -1)
    {
        cout << "\nEmployee not found.\n";
        return;
    }

    Employee emp = employees[index];

    cout << "\nEmployee Name: " << emp.name << "\n";
    cout << "Basic Salary (from record): NPR " << formatNPR(emp.salary) << "\n";

    int month = readSalaryMonth();
    int existing = findPayroll(id, PAYROLL_FISCAL_YEAR, month);

    if (existing != -1)
    {
        cout << "\nA payroll record already exists for " << salaryMonthText(month) << ".\n";

        if (!readYesNo("Replace it? (y/n): "))
        {
            cout << "Existing record kept.\n";
            return;
        }
    }

    PayrollRecord record;
    record.id = emp.id;
    record.name = emp.name;
    record.department = emp.department;
    record.position = emp.position;
    record.fiscalYear = PAYROLL_FISCAL_YEAR;
    record.in = readPayrollInput(emp, month);
    record.r = calculatePayroll(emp.salary, record.in);

    clearScreen();
    printSalarySheet(record);

    if (record.r.net < 0)
    {
        cout << "\nNOT SAVED: deductions are higher than the gross salary.\n";
        return;
    }

    vector<PayrollRecord> old = payrolls;

    if (existing != -1)
        payrolls[existing] = record;
    else
        payrolls.push_back(record);

    if (!savePayroll())
    {
        payrolls = old;
        cout << "\nError: could not save the payroll record.\n";
        return;
    }

    cout << "\nPayroll record saved.\n";

    for (int later = month + 1; later <= 12; later++)
    {
        if (findPayroll(id, PAYROLL_FISCAL_YEAR, later) != -1)
            cout << "Warning: recalculate " << salaryMonthText(later)
                 << " so that its year-to-date figures are updated.\n";
    }
}

// View all records or one employee's records, then open a full salary sheet
void viewPayrollHistory()
{
    clearScreen();
    showHeading("PAYROLL HISTORY");

    if (payrolls.empty())
    {
        cout << "No payroll records found.\n";
        return;
    }

    cout << "1. View all records\n2. Search by Employee ID\n\n";
    int choice = readInt("Enter your choice: ");

    if (choice != 1 && choice != 2)
    {
        cout << "Invalid choice.\n";
        return;
    }

    int id = (choice == 2) ? readInt("Enter Employee ID: ") : 0;
    vector<int> shown;

    for (int i = 0; i < static_cast<int>(payrolls.size()); i++)
    {
        if (choice == 1 || payrolls[i].id == id)
            shown.push_back(i);
    }

    if (shown.empty())
    {
        cout << "\nNo payroll records for that ID.\n";
        return;
    }

    // Order by employee, then fiscal year, then month
    sort(shown.begin(), shown.end(), [](int a, int b)
    {
        const PayrollRecord &x = payrolls[a], &y = payrolls[b];
        if (x.id != y.id) return x.id < y.id;
        if (x.fiscalYear != y.fiscalYear) return x.fiscalYear < y.fiscalYear;
        return x.in.month < y.in.month;
    });

    cout << "\n" << left << setw(5) << "No." << setw(7) << "ID" << setw(20) << "Name"
         << setw(9) << "FY" << setw(10) << "Month" << right << setw(16) << "Net Salary" << left << "\n";
    cout << string(67, '-') << "\n";

    for (int i = 0; i < static_cast<int>(shown.size()); i++)
    {
        const PayrollRecord &p = payrolls[shown[i]];
        cout << left << setw(5) << i + 1 << setw(7) << p.id << setw(20) << fit(p.name, 20)
             << setw(9) << p.fiscalYear << setw(10) << MONTH_NAMES[p.in.month - 1]
             << right << setw(16) << formatNPR(p.r.net) << left << "\n";
    }

    int number = readInt("\nEnter record No. for the full breakdown (0 to go back): ");

    if (number >= 1 && number <= static_cast<int>(shown.size()))
    {
        clearScreen();
        printSalarySheet(payrolls[shown[number - 1]]);
    }
    else if (number != 0)
        cout << "Invalid record number.\n";
}

// Department details with dynamic selection
void departmentDetails()
{
    while (true)
    {
        clearScreen();
        showHeading("DEPARTMENT SELECTION");

        if (employees.empty())
        {
            cout << "No employee records available.\n";
            return;
        }

        vector<string> departments;

        // Generate unique departments
        for (const Employee &emp : employees)
        {
            bool exists = false;

            for (const string &department : departments)
            {
                if (toLowerCase(department) == toLowerCase(emp.department))
                {
                    exists = true;
                    break;
                }
            }

            if (!exists)
                departments.push_back(emp.department);
        }

        // Display department choices
        cout << "Available Departments:\n\n";

        int total = static_cast<int>(departments.size());

        for (int i = 0; i < total; i++)
            cout << i + 1 << ". " << departments[i] << "\n";

        cout << total + 1 << ". Back to Main Menu\n\n";

        int choice = readInt("Select a department: ");

        if (choice == total + 1)
            return;

        if (choice < 1 || choice > total)
        {
            cout << "\nInvalid department choice.\n";
            pauseScreen();
            continue;
        }

        string selected = toLowerCase(departments[choice - 1]);

        int count = 0;

        for (const Employee &emp : employees)
        {
            if (toLowerCase(emp.department) == selected)
                count++;
        }

        clearScreen();
        showHeading("DEPARTMENT DETAILS");

        cout << "Department: " << departments[choice - 1] << "\n";
        cout << "Number of Employees: " << count << "\n\n";

        cout << left
             << setw(8) << "ID"
             << setw(20) << "Name"
             << setw(8) << "Age"
             << setw(12) << "Gender"
             << setw(18) << "Position"
             << setw(12) << "Salary" << "\n";

        cout << string(78, '-') << "\n";

        for (const Employee &emp : employees)
        {
            if (toLowerCase(emp.department) == selected)
            {
                cout << left
                     << setw(8) << emp.id
                     << setw(20) << fit(emp.name, 20)
                     << setw(8) << emp.age
                     << setw(12) << emp.gender
                     << setw(18) << fit(emp.position, 18)
                     << fixed << setprecision(2)
                     << setw(12) << emp.salary << "\n";
            }
        }

        cout << "\n1. Choose Another Department\n";
        cout << "2. Back to Main Menu\n\n";

        int nextChoice = readInt("Enter your choice: ");

        if (nextChoice == 2)
            return;

        if (nextChoice != 1)
        {
            cout << "\nInvalid choice. Returning to department selection.\n";
            pauseScreen();
        }
    }
}

// Swap a freshly written temporary file into place, keeping the old one as .bak
bool replaceFile(const string &tempName, const string &fileName)
{
    string backup = fileName + ".bak";

    remove(backup.c_str());
    rename(fileName.c_str(), backup.c_str());

    if (rename(tempName.c_str(), fileName.c_str()) == 0)
        return true;

    rename(backup.c_str(), fileName.c_str());
    return false;
}

// Open a data file, recovering the backup if a save was interrupted.
// Returns false only when there is no saved data yet.
bool openDataFile(ifstream &file, const string &fileName)
{
    file.open(fileName);
    if (file)
        return true;

    string backup = fileName + ".bak";
    rename(backup.c_str(), fileName.c_str());

    file.clear();
    file.open(fileName);
    if (file)
        return true;

    // If either file exists but cannot be read, stop rather than overwrite it
    if (ifstream(backup) || rename(fileName.c_str(), fileName.c_str()) == 0)
    {
        cout << "Cannot read " << fileName << ". Check the file and run again.\n";
        pauseScreen();
        exit(1);
    }

    return false;
}

// Stop the program when a data file is damaged, so that nothing is overwritten
void stopOnBadRecord(const string &fileName, int lineNumber)
{
    cout << "Bad or duplicate record on line " << lineNumber << " of " << fileName
         << ".\nThe file was NOT changed. Fix it (or restore " << fileName
         << ".bak) and run again.\n";
    pauseScreen();
    exit(1);
}

// Save employee records
bool saveData()
{
    ofstream file("employee_records.tmp");

    file << "NEXT_ID " << nextEmployeeId << "\n";

    for (const Employee &emp : employees)
    {
        file << emp.id << " "
             << quoted(emp.name) << " "
             << emp.age << " "
             << quoted(emp.gender) << " "
             << quoted(emp.department) << " "
             << quoted(emp.position) << " "
             << setprecision(17) << emp.salary << "\n";
    }

    file.close();

    if (!file)
        return false;

    return replaceFile("employee_records.tmp", EMPLOYEE_FILE);
}

// Load employee records (also reads files made by the older version)
void loadData()
{
    ifstream file;

    if (!openDataFile(file, EMPLOYEE_FILE))
        return;

    string line;
    int lineNumber = 0;

    while (getline(file, line))
    {
        lineNumber++;

        if (line.find_first_not_of(" \t\r") == string::npos)
            continue;

        stringstream input(line);
        string extra;

        if (line.compare(0, 8, "NEXT_ID ") == 0)
        {
            string label;
            int saved;

            if (!(input >> label >> saved) || (input >> extra))
                stopOnBadRecord(EMPLOYEE_FILE, lineNumber);

            nextEmployeeId = max(nextEmployeeId, saved);
            continue;
        }

        Employee emp;

        bool ok = static_cast<bool>(input >> emp.id
                  >> quoted(emp.name) >> emp.age
                  >> quoted(emp.gender) >> quoted(emp.department)
                  >> quoted(emp.position) >> emp.salary);

        if (!ok || (input >> extra) || emp.id <= 0 || emp.salary < 0 ||
            emp.salary > MAX_AMOUNT || findEmployeeById(emp.id) != -1)
        {
            stopOnBadRecord(EMPLOYEE_FILE, lineNumber);
        }

        employees.push_back(emp);
        nextEmployeeId = max(nextEmployeeId, emp.id + 1);
    }
}

// Main function
int main()
{
    loadData();
    loadPayroll();

    int choice;

    do
    {
        clearScreen();
        showHeading("MAIN MENU");

        cout << "1. Add New Employee\n";
        cout << "2. Display All Employees\n";
        cout << "3. Search Employee\n";
        cout << "4. Update Employee\n";
        cout << "5. Delete Employee\n";
        cout << "6. Calculate Salary\n";
        cout << "7. Department Details\n";
        cout << "8. View Payroll History\n";
        cout << "9. Exit\n\n";

        choice = readInt("Enter your choice: ");

        switch (choice)
        {
            case 1: addEmployee(); break;
            case 2: displayEmployees(); break;
            case 3: searchEmployee(); break;
            case 4: updateEmployee(); break;
            case 5: deleteEmployee(); break;
            case 6: calculateSalary(); break;
            case 7: departmentDetails(); break;

            case 8: viewPayrollHistory(); break;

            case 9:
                clearScreen();
                showHeading("EXIT");
                cout << "Thank you for using the Employee Record System!\n";
                break;

            default:
                cout << "\nInvalid choice. Please try again.\n";
        }

        if (choice != 9)
            pauseScreen();

    } while (choice != 9);

    return 0;
}
