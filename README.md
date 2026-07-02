# 1.Introduction
In this report, I will cover how to compile and run the program and also an explanation
of the functions.

# 2.Compilation and Execution
The compilation and execution are the same as the one provided.
To compile:
cd Desktop/Assn_Pkg/
g++ Date.cpp Employee.cpp StuAssnSampleMain.cpp -o main.run
To execute:
./main.run

# 3.Global Variables and Constants
int empDBSize = 0;
string ICvalue = "00";
string Namevalue = "SAMPLE NAME";
string Emailvalue = "SAMPLE EMAIL";
string PhoneNumvalue = "00";
vector<Employee> employees;

# 4.Function Prototypes
Below are the function prototypes that I used:
● void printWelcomeMsg();
● void readCSV(const string& filename, std::vector<Employee>& employees);
● void displayEmployeesWithDateValidation(const std::vector<Employee>& employees,
bool showIndex);
● void searchExactMatchByIC(const vector<Employee>& employees, const string &ic);
● void searchPartialMatchByIC(const vector<Employee>& employees, const string &ic);
● void searchExactMatchByName(const vector<Employee>& employees, const string
&name);
● void searchPartialMatchByName(const vector<Employee>& employees, const string
&name);
● void searchExactMatchByEmail(const vector<Employee>& employees, const string
&email);
● void searchPartialMatchByEmail(const vector<Employee>& employees, const string
&email);
● void searchExactMatchByPhoneNum(const vector<Employee>& employees, const string
&phoneNum);
● void searchPartialMatchByPhoneNum(const vector<Employee>& employees, const
string &phoneNum);
● void displayUpdateMenu(const string& ic, const string& email, const string& name, const
string& phoneNum, const Date& birthDate, const Date& hireDate);
● Employee* searchExactMatchByIC(vector<Employee>& employees, const string&
ICvalue);
● Date getDateFromUser(const string& prompt);
● int printMainMenuOptions();
● int printICValue();
● int printNameValue();
● int printEmailValue();
● int printPhoneNumValue();
● int queryCurrentNoOfEmpRecs();
● bool isCSVFile(const string& filename);
● bool isLeapYear(int year);
● bool isValidDate(int day, int month, int year);

# 5.Main Function
Start: Begins the function executable
Display WelcomeMsg: Initial Message to user.
This function displays a welcome message to the user when the program starts.
Display MainMenuOptions: Show menu choices.
Prompt user input (1-12): Requests a numeric choice.
Input Validation Check:
● Yes (Valid Input): Executes the chosen case.
● No (Invalid Input): Loops back to prompt the user again.

## 5.1. Case 1
Will show ‘0’ when the .csv file isn't in yet.

## 5.2. Case 2
Will only read the existing .csv file.

## 5.3. Case 3
Prompts the user if they want the array index.
If yes, it shows the record WITH the array index and filters out the employees whose
birth date is BEFORE the hired date.
If no, it shows the records WITHOUT the array index and filters out the employees
whose birth date is BEFORE the hired date.

## 5.4. Case 4
1. int printICValue();
- This function displays the sub menu for case 4. The default value for IC is ‘00’.
2. Option 1 lets user type in the IC value:
3. Option 2 searches the entered IC value EXACTLY
4. Option 3 searches the entered IC value PARTIALLY
5. Option 4 brings user back to the main menu

## 5.5. Case 5
1. printNameValue();
- This function displays the sub menu for case 5. The default value for the name is
‘SAMPLE NAME’.
2. Option 1 lets user type in the name value:
3. Option 2 searches the entered IC value EXACTLY
4. Option 3 searches the entered IC value PARTIALLY
5. Option 4 brings the user back to the main menu

## 5.6. Case 6
1. printEmailValue();
- This function displays the sub menu for case 6. The default value for the email is
‘SAMPLE EMAIL.
2. Option 1 lets user type in the name value:
3. Option 2 searches the entered IC value EXACTLY
4. Option 3 searches the entered IC value PARTIALLY
5. Option 4 brings the user back to the main menu

## 5.7. Case 7
1. printPhoneNumValue();
- This function displays the sub menu for case 6. The default value for the email is
‘00’.
2. Option 1 lets user type in the phone number value:
3. Option 2 searches the entered IC value EXACTLY
4. Option 3 searches the entered IC value PARTIALLY
5. Option 4 brings the user back to the main menu

## 5.8. Case 8
Insert new employee record

## 5.9. Case 9
1. Prompts user to key in the employee IC and shows the user the employee record:
2. Option 1 lets user update the IC value
3. Option 2 lets user update the email
4. Option 3 lets user update their name
5. Option 4 lets user update the phone number
6. Option 5 lets user update their birth date
7. Option 6 lets user update their hired date
8. Option 7 lets user go back to the main menu

## 5.10. Case 10
Prompts user to key in the employee IC and lets user to delete the employee record:
If user confirms deletion of record, employee record will be gone and will print the updated list

## 5.11. Case 11
Prompts the user to enter the output CSV file and saves it in the folder.

## 5.12. Case 12
End of program