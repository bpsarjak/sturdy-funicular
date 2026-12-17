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
    cout << "Monthly Salary: " << fixed << setprecision(2)
         << emp.salary << "\n";
    cout << "Annual Salary: " << emp.salary * 12 << "\n";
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
