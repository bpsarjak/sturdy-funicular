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
    cin.get();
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

            if (input.eof() && value >= 0)
                return value;
        }

        cout << "Invalid input. Enter a number that is zero or greater.\n";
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

    emp.id = readInt("Enter Employee ID: ");

    if (emp.id <= 0)
    {
        cout << "\nID must be greater than zero.\n";
        return;
    }

    if (findEmployeeById(emp.id) != -1)
    {
        cout << "\nAn employee with this ID already exists.\n";
        return;
    }

    emp.name = readText("Enter Name: ");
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

            if (!saveData())
            {
                employees.pop_back();
                cout << "Error: could not save. Employee not added.\n";
                return;
            }

            clearScreen();
            showHeading("EMPLOYEE ADDED");

            cout << "Employee added successfully!\n";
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
                case 1: emp.name = readText("Enter New Name: "); break;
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
        string name = toLowerCase(readText("Enter Employee Name: "));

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
            case 1: updated.name = readText("Enter New Name: "); break;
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
                case 1: updated.name = readText("Enter New Name: "); break;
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
const bool EMPLOYER_SSF_IS_ASSESSABLE = true;    // employer SSF counts as remuneration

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

// Data used by the payroll functions
struct PayrollInput
{
    int month;               // 1 to 12 (Shrawan = 1)
    bool ssfMember;          // enrolled in SSF?
    double fixedAllowance;
    double overtime;
    double advance;
    double otherDeduction;
};

struct PayrollResult
{
    double basic, fixedAllowance, overtime, gross;

    double contributableIncome;
    double employeeSSF;      // deducted from the salary
    double employerSSF;      // not deducted; needed only to work out the tax

    double annualAssessable, retirementDeduction, annualTaxable;
    double annualTax, monthlyTax;

    double advance, otherDeduction, totalDeductions, net;
};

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

// Ask only for the payroll details that are not stored in the employee record
PayrollInput readPayrollInput()
{
    PayrollInput in;

    in.month = readSalaryMonth();
    in.ssfMember = readYesNo("\nIs the employee enrolled in SSF? (y/n): ");
    in.fixedAllowance = readDouble("Fixed monthly allowances (NPR): ");
    in.overtime = readDouble("Overtime pay for this month (NPR): ");
    in.advance = readDouble("Advance salary recovered this month (NPR): ");
    in.otherDeduction = readDouble("Other deductions this month (NPR): ");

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

void calculateSSF(PayrollResult &r, const PayrollInput &in)
{
    r.contributableIncome = 0;
    r.employeeSSF = 0;
    r.employerSSF = 0;

    if (!in.ssfMember)
        return;

    r.contributableIncome = roundMoney(calculateContributableIncome(r.basic, r.fixedAllowance, in.month));
    r.employeeSSF = roundMoney(r.contributableIncome * EMPLOYEE_SSF_RATE);
    r.employerSSF = roundMoney(r.contributableIncome * EMPLOYER_SSF_RATE);
}

// ---------- 2. Annual taxable income ----------

// Projected annual income = this month's gross x 12 (plus employer SSF).
// The retirement deduction is the lowest of: actual contributions,
// one third of assessable income, and the fixed limit.
void calculateAnnualTaxableIncome(PayrollResult &r)
{
    double annualGross = r.gross * 12;
    double annualEmployerSSF = r.employerSSF * 12;
    double annualContributions = r.employeeSSF * 12 + annualEmployerSSF;

    r.annualAssessable = annualGross + (EMPLOYER_SSF_IS_ASSESSABLE ? annualEmployerSSF : 0);

    double limit = r.annualAssessable * RETIREMENT_DEDUCTION_SHARE;
    if (limit > RETIREMENT_DEDUCTION_LIMIT)
        limit = RETIREMENT_DEDUCTION_LIMIT;

    r.retirementDeduction = annualContributions < limit ? annualContributions : limit;
    r.annualTaxable = r.annualAssessable - r.retirementDeduction;
}

// ---------- 3. Progressive income tax ----------

// Each rate is applied only to the part of income inside its own band.
// SSF contributors do not pay the 1% tax on the first band.
double calculateProgressiveTax(double taxableIncome, bool ssfMember)
{
    double tax = 0;
    double lower = 0;

    for (int i = 0; i < TAX_SLAB_COUNT && taxableIncome > lower; i++)
    {
        double upper = TAX_SLABS[i].limit;
        double amountInBand = (taxableIncome < upper ? taxableIncome : upper) - lower;

        double rate = TAX_SLABS[i].rate;
        if (i == 0 && ssfMember)
            rate = 0;

        tax += amountInBand * rate;
        lower = upper;
    }

    return tax;
}

// ---------- 4. Monthly tax withholding ----------

// The projected annual tax is divided equally over the 12 months.
double calculateMonthlyTax(double annualTax)
{
    return roundMoney(annualTax / 12);
}

// ---------- 5. Gross and net salary ----------

void calculateGrossAndNet(PayrollResult &r, const PayrollInput &in)
{
    r.advance = in.advance;
    r.otherDeduction = in.otherDeduction;
    r.totalDeductions = r.employeeSSF + r.monthlyTax + r.advance + r.otherDeduction;
    r.net = roundMoney(r.gross - r.totalDeductions);
}

// Run the complete payroll calculation for one employee
PayrollResult calculatePayroll(double basicSalary, const PayrollInput &in)
{
    PayrollResult r = PayrollResult();

    r.basic = basicSalary;
    r.fixedAllowance = in.fixedAllowance;
    r.overtime = in.overtime;
    r.gross = roundMoney(r.basic + r.fixedAllowance + r.overtime);

    calculateSSF(r, in);
    calculateAnnualTaxableIncome(r);

    r.annualTax = roundMoney(calculateProgressiveTax(r.annualTaxable, in.ssfMember));
    r.monthlyTax = calculateMonthlyTax(r.annualTax);

    calculateGrossAndNet(r, in);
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
         << formatNPR(amount) << "\n";
}

void printSalarySheet(const Employee &emp, const PayrollInput &in, const PayrollResult &r)
{
    clearScreen();

    printLine('=');
    printCentered("EMPLOYEE SALARY SHEET");
    printCentered("Fiscal Year " + PAYROLL_FISCAL_YEAR);
    printLine('=');

    printSectionTitle("EMPLOYEE INFORMATION");
    printTextRow("Employee ID", to_string(emp.id));
    printTextRow("Employee Name", emp.name);
    printTextRow("Department", emp.department);
    printTextRow("Designation", emp.position);
    printTextRow("Salary Month", salaryMonthText(in.month));
    printTextRow("SSF Member", in.ssfMember ? "Yes" : "No");

    printSectionTitle("EARNINGS");
    printMoneyRow("Basic Salary", r.basic);
    printMoneyRow("Fixed Allowances", r.fixedAllowance);
    printMoneyRow("Overtime Pay", r.overtime);
    printLine('-');
    printMoneyRow("GROSS SALARY", r.gross);

    printSectionTitle("DEDUCTIONS");
    printMoneyRow("Employee SSF (11%)", r.employeeSSF);
    printMoneyRow("Income Tax", r.monthlyTax);
    printMoneyRow("Advance Salary", r.advance);
    printMoneyRow("Other Deductions", r.otherDeduction);
    printLine('-');
    printMoneyRow("TOTAL DEDUCTIONS", r.totalDeductions);

    cout << "\n";
    printLine('=');
    printMoneyRow("NET SALARY PAYABLE", r.net);
    printLine('=');

    printSectionTitle("CALCULATION DETAILS");
    printMoneyRow("SSF Base (Contributable Income)", r.contributableIncome);
    printMoneyRow("Annual Assessable Income", r.annualAssessable);
    printMoneyRow("Retirement Fund Deduction", r.retirementDeduction);
    printMoneyRow("Annual Taxable Income", r.annualTaxable);
    printMoneyRow("Projected Annual Tax", r.annualTax);

    if (r.net < 0)
        cout << "\nWarning: deductions are higher than the gross salary.\n";
}

// Calculate salary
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

    PayrollInput in = readPayrollInput();
    PayrollResult result = calculatePayroll(emp.salary, in);

    printSalarySheet(emp, in, result);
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

// Save employee records
bool saveData()
{
    ofstream file("employee_records.tmp");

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

    // Keep the old file as a backup while replacing it
    remove("employee_records.bak");
    rename("employee_records.txt", "employee_records.bak");

    if (rename("employee_records.tmp", "employee_records.txt") == 0)
        return true;

    rename("employee_records.bak", "employee_records.txt");
    return false;
}

// Load employee records
void loadData()
{
    ifstream file("employee_records.txt");

    if (!file)
    {
        // Recover the backup if a save was interrupted
        rename("employee_records.bak", "employee_records.txt");
        file.clear();
        file.open("employee_records.txt");

        if (!file)
            return;
    }

    string line;
    int lineNumber = 0;

    while (getline(file, line))
    {
        lineNumber++;

        if (line.find_first_not_of(" \t\r") == string::npos)
            continue;

        stringstream input(line);
        Employee emp;
        string extra;

        bool ok = static_cast<bool>(input >> emp.id
                  >> quoted(emp.name) >> emp.age
                  >> quoted(emp.gender) >> quoted(emp.department)
                  >> quoted(emp.position) >> emp.salary);

        if (!ok || (input >> extra) || findEmployeeById(emp.id) != -1)
        {
            cout << "Bad or duplicate record on line " << lineNumber
                 << " of employee_records.txt. Fix it and run again.\n";
            pauseScreen();
            exit(1);
        }

        employees.push_back(emp);
    }
}

// Main function
int main()
{
    loadData();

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
        cout << "8. Save Data\n";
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

            case 8:
                clearScreen();
                showHeading("SAVE DATA");
                cout << (saveData() ? "Records saved.\n" : "Error: could not save.\n");
                break;

            case 9:
                clearScreen();
                showHeading("EXIT");
                cout << (saveData() ? "Employee records saved.\n" : "Error: could not save.\n");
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
