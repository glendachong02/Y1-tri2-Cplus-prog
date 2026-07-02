#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <limits>
#include <regex>
#include "Employee.h"
#include "Date.h"

// Global variables

#define MAX_NO_OF_RECORDS 50

Employee EmployeeRecordsDB [MAX_NO_OF_RECORDS];

/* Keeps track of the actual number of records
   empDBSize's value MUST BE UPDATED WHENEVER an employee record is : 
   - inserted into EmployeeRecordsDB  OR 
   - deleted from EmployeeRecordsDB
*/

using namespace std;
int empDBSize = 0; 
string ICvalue = "00";  // This will store the alphanumeric IC value
string Namevalue = "SAMPLE NAME";
string Emailvalue = "SAMPLE EMAIL";
string PhoneNumvalue = "00";

vector<Employee> employees;

// Function prototypes
void printWelcomeMsg();
void readCSV(const string& filename, std::vector<Employee>& employees);
void displayEmployeesWithDateValidation(const std::vector<Employee>& employees, bool showIndex);
void searchExactMatch(const vector<Employee>& employees, const string &ic);
void searchPartialMatchByIC(const vector<Employee>& employees, const string &ic);
void searchExactMatchByName(const vector<Employee>& employees, const string &name);
void searchPartialMatchByName(const vector<Employee>& employees, const string &name);
void searchExactMatchByEmail(const vector<Employee>& employees, const string &email);
void searchPartialMatchByEmail(const vector<Employee>& employees, const string &email);
void searchExactMatchByPhoneNum(const vector<Employee>& employees, const string &phoneNum);
void searchPartialMatchByPhoneNum(const vector<Employee>& employees, const string &phoneNum);
void displayUpdateMenu(const string& ic, const string& email, const string& name, const string& phoneNum, const Date& birthDate, const Date& hireDate);

int printMainMenuOptions();
int printICValue();
int printNameValue();
int printEmailValue();
int printPhoneNumValue();
int queryCurrentNoOfEmpRecs();

bool isCSVFile(const string& filename);
bool isLeapYear(int year);
bool isValidDate(int day, int month, int year);

Date getDateFromUser(const string& prompt);
Employee* searchExactMatchByIC(vector<Employee>& employees, const string& ICvalue);

int main() {
    
    printWelcomeMsg();

    int index, userEnteredNumber, userEnteredNumber1, userEnteredNumber2, userEnteredNumber3, userEnteredNumber4, choice1;
    int recordCount = 0;
    string csvFile, input, name, email, ic, phoneNum, filename;
    bool found = false;
	ofstream outFile; 
	Date hireDate, birthDate;  
	    
    do {
        userEnteredNumber = printMainMenuOptions();
        cout << endl;

        switch (userEnteredNumber) {
            case 1: {
           		cout << "\n-----------------------------------------------------";
           		cout << "\nGet current no. of records in Employee Database";
           		cout << "\n-----------------------------------------------------";
                cout << "\nCurrent no. of Employee Records in Database : " << queryCurrentNoOfEmpRecs();
                break;
			}
            case 2: {
				cout << "\n-----------------------------------------------------";
				cout << "\nReading data from file to populate Employee DB ...";
				cout << "\n-----------------------------------------------------";

				while (true) { // Keep looping until a valid file is entered
					cout << "\n\nPlease enter the input (CSV) file's name: ";
					cin >> csvFile;

					// Validate if the file is a .csv and exists
					if (!isCSVFile(csvFile)) {
						cout << "Error: Only .csv files are allowed!\n";
						continue; // Reprompt the user
					}

					ifstream file(csvFile);
					if (!file.is_open()) {
						cout << "Error opening file! Please try again.\n";
						continue; // Reprompt the user
					}
					file.close(); // Close file after checking

					break; // Exit loop when a valid file is provided
				}

				readCSV(csvFile, employees); // Populate employees vector

				// Copy data to the global EmployeeRecordsDB array
				empDBSize = employees.size();
				for (int i = 0; i < empDBSize && i < employees.size(); i++) {
					EmployeeRecordsDB[i] = employees[i];
				}

				cout << "\nDone! Total no. of records read in and stored in DB: " << empDBSize;
				break;
			}

			case 3: {
				char showIndex;
				
				while (true) {
					cout << "\nShow array index? (y/n): ";
					cin >> showIndex;
					// Check if input is valid
					if (cin.fail() || (showIndex != 'y' && showIndex != 'Y' && showIndex != 'n' && showIndex != 'N')) {
						cout << "\nInvalid input! Please enter 'y' or 'n'." << endl;
						cin.clear();  // Clear error flag
						cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Remove invalid input
						continue; // Re-prompt the user
					}
					
					// Read employees
					readCSV("sample-50-recs.csv", employees);
					
					// Create a modified displayEmployees function that handles birth/hire date validation
					displayEmployeesWithDateValidation(employees, showIndex == 'y' || showIndex == 'Y');
					
					break; // Exit loop after valid input
				}
				
				break;
			}

            case 4: {
				do {
					userEnteredNumber1 = printICValue();
					cout << endl;

					switch (userEnteredNumber1) {
						case 1: {
							// Prompt user to enter IC value
							cout << "\nPlease type in IC value to search for (< 10 chars): ";
							cin.ignore();
							getline(cin, ICvalue);
							
							// Validate IC input (must be 1-9 characters and alphanumeric)
				            if (ICvalue.length() < 10 && all_of(ICvalue.begin(), ICvalue.end(), ::isalnum)) {
				                break; // Valid input, exit loop
				            }

				            while (ICvalue.length() > 10 || ICvalue.empty()) {
								cout << "\nInput should be alphanumeric and less than or equal to 10 characters. Please enter data again: ";
								getline(cin, ICvalue);  // Prompt again until valid input is provided
							}
							cout << "\nUpdated IC value: " << ICvalue;
							break;
						}
						case 2:{
							searchExactMatch(employees, ICvalue);
							break;
						}
						case 3:{
							searchPartialMatchByIC(employees, ICvalue); 
							break;
						}
						case 4: {
						    cout << "\nBack to main menu...";
						    break;
						}
						default:
						    cout << "\nInvalid Choice => " << userEnteredNumber1 << ", please try again!";
					}
				} while (userEnteredNumber1 != 4);
				break;   
			}	    
        	case 5: {
				do {
					userEnteredNumber2 = printNameValue();
					cout << endl;

					switch (userEnteredNumber2) {
						case 1: {
							// Prompt user to enter name value
							cout << "\nPlease type in name value to search for (< 35 chars): ";
							cin.ignore();
							getline(cin, Namevalue);
							
							// Validate input
							while (Namevalue.length() > 35 || Namevalue.empty()) {
								cout << "\nInput should be alphanumeric and less than or equal to 35 characters. Please enter data again: ";
								getline(cin, Namevalue);  // Prompt again until valid input is provided
							}
							cout << "\nUpdated name value: " << Namevalue;
							break;
						}
						case 2:{
							searchExactMatchByName(employees, Namevalue);
							break;
						}
						case 3:{
							searchPartialMatchByName(employees, Namevalue); 
							break;
						}
						case 4: {
						    cout << "\nBack to main menu...";
						    break;
						}
						default:
						    cout << "\nInvalid Choice => " << userEnteredNumber2 << ", please try again!";
					}
				} while (userEnteredNumber2 != 4);
				break;
			}	
			case 6: {
				do {
					userEnteredNumber3 = printEmailValue();
					cout << endl;

					switch (userEnteredNumber3) {
						case 1: {
							// Prompt user to enter email value
							cout << "\nPlease type in email value to search for (< 35 chars): ";
							cin.ignore();
							getline(cin, Emailvalue);
							
							const regex emailPattern(R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");

							while (Emailvalue.length() > 35 || Emailvalue.empty() || !regex_match(Emailvalue, emailPattern)) {
								cout << "\nInvalid email format or length exceeded! Please enter a valid email (max 35 chars): ";
								getline(cin, Emailvalue);
							}

							cout << "\nUpdated email value: " << Emailvalue;
							break;
						}
						case 2:{
							searchExactMatchByEmail(employees, Emailvalue);
							break;
						}
						case 3:{
							searchPartialMatchByEmail(employees, Emailvalue); 
							break;
						}
						case 4: {
						    cout << "\nBack to main menu...";
						    break;
						}
						default:
						    cout << "\nInvalid Choice => " << userEnteredNumber3 << ", please try again!";
					}
				} while (userEnteredNumber3 != 4);
				break;
			}	
			case 7: {
				do {
					userEnteredNumber4 = printPhoneNumValue();
					cout << endl;

					switch (userEnteredNumber4) {
						case 1: {
							// Prompt user to enter phone number value
							cout << "\nPlease type in phone number value to search for (< 15 chars): ";
							cin.ignore();
							getline(cin, PhoneNumvalue);
							
							const regex phonePattern(R"(^[\d\s\-+()]{7,15}$)");
							
							// Validate input
							while (PhoneNumvalue.length() > 15 || PhoneNumvalue.empty() || !regex_match(PhoneNumvalue, phonePattern)) {
								cout << "\nInput should be alphanumeric and less than or equal to 15 characters. Please enter data again: ";
								getline(cin, PhoneNumvalue);
							}
							cout << "\nUpdated phone number value: " << PhoneNumvalue;
							break;
						}
						case 2:{
							searchExactMatchByPhoneNum(employees, PhoneNumvalue);
							break;
						}
						case 3:{
							searchPartialMatchByPhoneNum(employees, PhoneNumvalue); 
							break;
						}
						case 4: {
						    cout << "\nBack to main menu...";
						    break;
						}
						default:
						    cout << "\nInvalid Choice => " << userEnteredNumber4 << ", please try again!";
					}
				} while (userEnteredNumber4 != 4);
				break;
			}
			case 8: {
				char choice;
				cin.ignore(); 			
				// Name
				while (true) {
					cout << "Please type in employee's name (< 35 chars): ";
					getline(cin, name);
					cout << endl;
					// Check if name already exists
					bool exists = false;
					for (const Employee& emp : employees) {
						if (emp.getName() == name) {
							exists = true;
							break;
						}
					}
					if (exists) {
						cout << "\nError! Name '" << name << "' already exists in employee records DB, do you INSIST this is correct? (y/n): \n";
						cin >> choice;
						cin.ignore();  // Ignore the leftover newline character from cin >> choice
						if (choice != 'y' && choice != 'Y') {							
							cout << endl;
							continue;
						}
						else{
							cout << "\nAlright, you insisted! Storing (duplicate) Name ' " << name << " 'under this Employee Record in DB...";
						}
					}
					break;
				}
				// IC
				while (true) {
					cout << "\nPlease type in employee's IC (< 10 chars): ";
					getline(cin, ic);
					cout << endl;

					// Check if IC already exists
					bool exists = false;
					for (const Employee& emp : employees) {
						if (emp.getIC() == ic) {
						    exists = true;
						    break;
						}
					}

					if (exists) {
						cout << "Error! IC No. '" << ic << "' already exists in employee records DB, please try again!\n";
					} else {
						break;
					}
				}

				// Email
				while (true) {
					cout << "Please type in employee's email (< 35 chars): ";
					getline(cin, email);
					cout << endl;

					// Check if email already exists
					bool exists = false;
					for (const Employee& emp : employees) {
						if (emp.getEmail() == email) {
						    exists = true;
						    break;
						}
					}

					if (exists) {
						cout << "Error! Email '" << email << "' already exists in employee records DB, please try again!\n";
					} else {
						break;
					}
				}

				// Phone Number
				while (true) {
					cout << "Please type in employee's phone number (< 15 chars): ";
					getline(cin, phoneNum);
					cout << endl;

					// Check if phone number already exists
					bool exists = false;
					for (const Employee& emp : employees) {
						if (emp.getPhoneNum() == phoneNum) {
						    exists = true;
						    break;
						}
					}

					if (exists) {
						cout << "Error! Phone Num '" << phoneNum << "' already exists in employee records DB, do you INSIST this is correct? (y/n): \n";
						cin >> choice;
						cin.ignore();
						if (choice != 'y' && choice != 'Y') {
						    cout << endl;
						    continue;
						}
						else {
							cout << "\nAlright, you insisted! Storing (duplicate) Phone Num '" << phoneNum << "'under this Employee Record in DB...";
						}				
					}
					break;
				}	
				// Get hire and birth dates
				cout << "\nTo enter employee's date of birth, please adhere to the format shown in prompt below..." << endl;
				birthDate = getDateFromUser("Enter a date (dd-mm-yyyy): ");

				cout << "\nTo enter employee's date of hire, please adhere to the format shown in prompt below..." << endl;
				hireDate = getDateFromUser("Enter a date (dd-mm-yyyy): ");

				// Add the new employee
				employees.push_back(Employee(name, email, ic, phoneNum, hireDate, birthDate));
				cout << "Done! Going back to main menu...";
				break;
			}	
			case 9:	{
			
				int count = 0;
					
				cout << "\nPlease type in exsisting employee's IC (< 10 chars): ";
				cin >> ICvalue; 
				// Validate input
				while (ICvalue.length() > 10 || ICvalue.empty() || !all_of(ICvalue.begin(), ICvalue.end(), ::isalnum)) {
					cout << "\nInput too long. Please enter data again (< 10 chars): ";
					cin >> ICvalue;  // Prompt again until valid input is provided
				}
				cout << "\nRecords with name EXACTLY matching '" << ICvalue << "' :\n";
				
				Employee* foundEmployee = searchExactMatchByIC(employees, ICvalue);
				if (foundEmployee) {
					cout << "============================================================================================================\n";
					cout << left << setw(12) << "IC"
						 << setw(20) << "Name"
						 << setw(15) << "Phone"
						 << setw(12) << "Birth Date"
						 << setw(12) << "Hired Date"
						 << setw(30) << "Email";
					cout << "\n============================================================================================================\n";
										
					cout << left << setw(12) << foundEmployee->getIC()
						 << setw(20) << foundEmployee->getName()
						 << setw(15) << foundEmployee->getPhoneNum()
						 << setw(12) << foundEmployee->getBirthDate().toString() 
						 << setw(12) << foundEmployee->getHiredDate().toString() 
						 << setw(30) << foundEmployee->getEmail() << "\n";
					found = true;
					count++;
					
					Namevalue = foundEmployee->getName();
					Emailvalue = foundEmployee->getEmail();
					ICvalue = foundEmployee->getIC();
					PhoneNumvalue = foundEmployee->getPhoneNum();
					hireDate = foundEmployee->getHiredDate();
					birthDate = foundEmployee->getBirthDate();

					displayUpdateMenu(foundEmployee->getIC(), foundEmployee->getEmail(), foundEmployee->getName(),foundEmployee->getPhoneNum(), foundEmployee->getBirthDate(), foundEmployee->getHiredDate());

														
					int choice, choice1;
					do {
						cout << "\nPlease enter your choice (1 - 7) : ";
						cin.clear();
	   					cin.ignore(numeric_limits<streamsize>::max(), '\n');
						cin >> choice1;    
						
						 // Input validation: If the user enters non-numeric input, clear the error
						if (cin.fail()) {
							cin.clear();  // Reset cin state
							cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Discard invalid input
							cout << "Invalid input! Please enter a number between 1 and 7.\n";
							continue;  // Restart loop
						}

						cin.ignore();  // Consume the newline character
						
						switch (choice1) {
							case 1: { // Update IC
								while (true) {
									cout << "\nPlease type in employee's IC (< 10 chars): ";
									getline(cin, ic);

									// Validate new IC
									if (ic.length() >= 10 || ic.empty() || 
										!all_of(ic.begin(), ic.end(), [](unsigned char c) { return isalnum(c); })) {
										cout << "Invalid input! Enter a valid IC (< 10 chars, alphanumeric only).\n";
										continue;
									}

									// Check if IC already exists
									bool exists = false;
									for (const Employee& emp : employees) {
										if (emp.getIC() == ic) {
											exists = true;
											break;
										}
									}

									if (exists) {
										cout << "Error! IC No. '" << ic << "' already exists in employee records DB, please try again!\n";
									} else {
										// **Find and update the correct employee in the list**
										for (Employee& emp : employees) {
											if (emp.getIC() == ICvalue) { // `ICvalue` is the old IC from case 9
												emp.setIC(ic);  // Update the IC
												ICvalue = ic;   // Update ICvalue to reflect the change
												break;
											}
										}
										
										cout << "IC updated successfully!\n";
										// **Re-display the update menu with the new values**
										displayUpdateMenu(foundEmployee->getIC(), foundEmployee->getEmail(), foundEmployee->getName(),foundEmployee->getPhoneNum(), foundEmployee->getBirthDate(), foundEmployee->getHiredDate());

										
										break; 
									}
								}
								break; 
							}	
							case 2: { // Update Email
								while (true) {
									cout << "\nPlease type in employee's email (< 35 chars): ";
									getline(cin, email);

									// Check if IC already exists
									bool exists = false;
									for (const Employee& emp : employees) {
										if (emp.getEmail() == email) {
											exists = true;
											break;
										}
									}

									if (exists) {
										cout << "Error! Email '" << email << "' already exists in employee records DB, please try again!\n";
									} else {
										// **Find and update the correct employee in the list**
										for (Employee& emp : employees) {
											if (emp.getIC() == ICvalue) { // `ICvalue` is the old IC from case 9
												emp.setEmail(email);  // Update the IC
												Emailvalue = email;   // Update ICvalue to reflect the change
												break;
											}
										}
										
										cout << "Email updated successfully!\n";
										// **Re-display the update menu with the new values**
										displayUpdateMenu(foundEmployee->getIC(), foundEmployee->getEmail(), foundEmployee->getName(),foundEmployee->getPhoneNum(), foundEmployee->getBirthDate(), foundEmployee->getHiredDate());
										
										break; 
									}
								}
								break;
							}	
							case 3: { // Update Name
								while (true) {
									cout << "\nPlease type in employee's name (< 35 chars): ";
									getline(cin, name);

									bool exists = false;
									for (const Employee& emp : employees) {
										if (emp.getName() == name) {
											exists = true;
											break;
										}
									}

									if (exists) {
										cout << "Error! Name '" << name << "' already exists in employee records DB, do you INSIST this is correct? (y/n): \n";
										cin >> choice;
										cin.ignore();
										if (choice != 'n' || choice != 'N') {
											cout << endl;
											continue;
										}									
									} else {
										// **Find and update the correct employee in the list**
										for (Employee& emp : employees) {
											if (emp.getIC() == ICvalue) { // `ICvalue` is the old IC from case 9
												emp.setName(name);  // Update the IC
												Namevalue = name;   // Update ICvalue to reflect the change
												break;
											}
										}
										
										cout << "Name updated successfully!\n";
										// **Re-display the update menu with the new values**
										displayUpdateMenu(foundEmployee->getIC(), foundEmployee->getEmail(), foundEmployee->getName(),foundEmployee->getPhoneNum(), foundEmployee->getBirthDate(), foundEmployee->getHiredDate());
										
										break; 
									}
								}
								break;
							}	
							case 4: { // Update Phone Number
								while (true) {
									cout << "\nPlease type in employee's phone number (< 15 chars): ";
									getline(cin, phoneNum);

									bool exists = false;
									for (const Employee& emp : employees) {
										if (emp.getPhoneNum() == phoneNum) {
											exists = true;
											break;
										}
									}

									if (exists) {
										cout << "Error! phone number '" << phoneNum << "' already exists in employee records DB, do you INSIST this is correct? (y/n): \n";
										cin >> choice;
										cin.ignore();
										if (choice != 'n' && choice != 'N') {
											cout << endl;
											continue;
										}									
									} else {
										// **Find and update the correct employee in the list**
										for (Employee& emp : employees) {
											if (emp.getIC() == ICvalue) { // `ICvalue` is the old IC from case 9
												emp.setPhoneNum(phoneNum);  // Update the IC
												PhoneNumvalue = phoneNum;   // Update ICvalue to reflect the change
												break;
											}
										}
										
										cout << "Phone number updated successfully!\n";
										// **Re-display the update menu with the new values**
										displayUpdateMenu(foundEmployee->getIC(), foundEmployee->getEmail(), foundEmployee->getName(),foundEmployee->getPhoneNum(), foundEmployee->getBirthDate(), foundEmployee->getHiredDate());
										
										break; 
									}
								}
								break;   
							}
							case 5: { // Update Birth Date
								while (true) {
									cout << "\nTo enter employee's date of birth, please adhere to the format shown in the prompt below... ";
									birthDate = getDateFromUser("\nEnter a date (dd-mm-yyyy): ");
									// **Find and update the correct employee by IC**
									for (Employee& emp : employees) {
										if (emp.getIC() == ICvalue) {  // Match using IC
											emp.setBirthDate(birthDate);  // Update DOB
											break;
										}
									}

									cout << "Date of Birth updated successfully!\n";

									// **Re-display the update menu with the updated DOB**
									displayUpdateMenu(foundEmployee->getIC(), foundEmployee->getEmail(), foundEmployee->getName(),foundEmployee->getPhoneNum(), foundEmployee->getBirthDate(), foundEmployee->getHiredDate());
									break;
								}
								break;
							}	
							case 6: { // Update Hired Date 
								while (true) {
									cout << "\nTo enter employee's date of hire, please adhere to the format shown in the prompt below... ";
									hireDate = getDateFromUser("\nEnter a date (dd-mm-yyyy): ");
									// **Find and update the correct employee by IC**
									for (Employee& emp : employees) {
										if (emp.getIC() == ICvalue) {  // Match using IC
											emp.setHiredDate(hireDate);  // Update DOB
											break;
										}
									}

									cout << "Date of Hire updated successfully!\n";

									// **Re-display the update menu with the updated DOB**
									displayUpdateMenu(foundEmployee->getIC(), foundEmployee->getEmail(), foundEmployee->getName(),foundEmployee->getPhoneNum(), foundEmployee->getBirthDate(), foundEmployee->getHiredDate());
									break;
								}
								break;
							}	
							case 7: {
								cout << "Done! Going back to main menu.\n";
								break;                
							}
							default:
								cout << "Invalid choice. Please try again.\n";
								break;
						}
					} while (choice1 != 7);
				} else {
					cout << "\nError! IC No. '" << ICvalue << "' DOES NOT exist in employee records DB!\n";
				}									
				break;
			}
			case 10: {
				int count = 0;
				
				cout << "\nPlease type in the existing employee's IC (< 10 chars): ";
				cin >> ICvalue;
				// Validate input
				while (ICvalue.length() > 10 || ICvalue.empty() || !all_of(ICvalue.begin(), ICvalue.end(), ::isalnum)) {
					cout << "\nInput too long. Please enter data again (< 10 chars): ";
					cin >> ICvalue;
				}
				Employee* foundEmployee = searchExactMatchByIC(employees, ICvalue);
				if (foundEmployee) {
					cout << "============================================================================================================\n";
					cout << left << setw(12) << "IC"
						 << setw(20) << "Name"
						 << setw(15) << "Phone"
						 << setw(12) << "Birth Date"
						 << setw(12) << "Hired Date"
						 << setw(30) << "Email";
					cout << "\n============================================================================================================\n";
						                    
					cout << left << setw(12) << foundEmployee->getIC()
						 << setw(20) << foundEmployee->getName()
						 << setw(15) << foundEmployee->getPhoneNum()
						 << setw(12) << foundEmployee->getBirthDate().toString() 
						 << setw(12) << foundEmployee->getHiredDate().toString() 
						 << setw(30) << foundEmployee->getEmail() << "\n";
					found = true;
					count++;
					
					// Delete Employee from Vector
					for (size_t i = 0; i < employees.size(); ++i) {
						if (employees[i].getIC() == ICvalue) {
						    found = true;
						    
						    // Confirm deletion
						    char confirm;
						    cout << "\nConfirm deletion of record? (y/n): ";
						    cin >> confirm;
						    cin.ignore();  // Ignore leftover newline character
						    
						    if (confirm == 'y' || confirm == 'Y') {
						        employees.erase(employees.begin() + i);
						        cout << "\nRecord deleted successfully!\n";
						        
						        // Use the new validation-enabled display function instead
						        displayEmployeesWithDateValidation(employees, true);
						    } else {
						        cout << "Deletion canceled.\n";
						    }                      
						    break;  // Exit loop after deleting
						}
					}
				}
				else {
					cout << "Error: Employee with IC '" << ICvalue << "' not found.\n";
				}
				break;
			}

			case 11: {			
				cout << "\n-----------------------------------------------------\n";
				cout << "Writing data from Employee DB to an output file ...\n";
				cout << "-----------------------------------------------------\n";
				cout << "Please enter the output (CSV) file's name: ";
				cin >> filename;
				
				outFile.open(filename);
				
				if(!outFile) {
					cerr << "\nError: Could not open the file for writing";
					break;
				}
				outFile << "IC,Name,Phone,Birth Date,Hired Date,Email\n";
				
				int recordCount = 0;
				for (const Employee& emp : employees) {
					outFile << emp.getIC() << ","
						    << emp.getName() << ","
						    << emp.getPhoneNum() << ","
						    << emp.getBirthDate().toString() << ","
						    << emp.getHiredDate().toString() << ","
						    << emp.getEmail() << "\n";
					recordCount++;
				}
				
				// Close the file
				outFile.close();

				// Output final message matching the format
				cout << "\nDone! Total no. of records written to output file '" << filename << "' = " << recordCount << " records\n";
				break;
			}
	         default:
                cout << "\nInvalid Choice => " << userEnteredNumber << ", please try again!"; 
                break;      
        
        } 
        cout << endl;
        
    } while (userEnteredNumber != 12);

    cout << "\nThank you for using this program, have a nice day!";

    return 0;
} 

// Function to print the welcome message
void printWelcomeMsg() {
    cout << "\n-----------------------------------------------------";
	cout << "\n- Welcome to My Assn P2 Program! -";
	cout << "\n-----------------------------------------------------";
	cout << "\n- Student Number: < 2401708 >";
	cout << "\n- Student Name: < Glenda Chong Yi Xuan >";
	cout << "\n\n-----------------------------------------------------";
}

// Function to print the main menu and get user input
int printMainMenuOptions() {
    cout << "\n-----------------------------------------------------";
    cout << "\n\n1) Get current no. of records in Employee Database";
	cout << "\n2) Read Data From File and Populate Employee DB";
	cout << "\n3) Display All Records";
	cout << "\n4) Search for records by IC";
	cout << "\n5) Search for records by Name";
	cout << "\n6) Search for records by Email";
	cout << "\n7) Search for records by Phone Number";
	cout << "\n8) INSERT New Employee Record";
	cout << "\n9) Search (by ic) & UPDATE Existing Employee Record";
	cout << "\n10) Search (by ic) & DELETE Existing Employee Record";
	cout << "\n11) Write Data From Employee DB To File";
	cout << "\n12) Quit";
	cout << "\n\n-----------------------------------------------------";

    int userEnteredNumber;
    while (true) { // Keep looping until a valid number is entered
        cout << "\n\nPlease enter your choice (1 - 12): ";
        cin >> userEnteredNumber;

        // Check if input is an integer and within the valid range
        if (cin.fail() || userEnteredNumber < 1 || userEnteredNumber > 12) {
            cout << "Invalid input! Please enter a number between 1 and 12";
            cin.clear(); // Clear error flags
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard invalid input
        } else {
            return userEnteredNumber; // Valid input, return the choice
        }
    }
}

Employee* searchExactMatchByIC(vector<Employee>& employees, const string& ICvalue) {
    for (Employee& emp : employees) {
        if (emp.getIC() == ICvalue) {
            return &emp;  // Return pointer to the found employee
        }
    }
    return nullptr; // Return null if not found
}

//case2
void readCSV(const std::string& filename, std::vector<Employee>& employees) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error opening file!" << std::endl;
        return;
    }

    std::string line;
    bool firstLine = true; // Skip header row
    while (std::getline(file, line)) {
        if (firstLine) { firstLine = false; continue; }

        // Check if employee limit is reached before adding
        if (employees.size() >= MAX_NO_OF_RECORDS) {
            cout << "Warning: Maximum number of records (" << MAX_NO_OF_RECORDS << ") reached. Skipping remaining records.\n";
            break; // Stop reading further
        }

        stringstream ss(line);
        string cell;

        string name, email, ic, phoneNum;
        Date hireDate, birthDate;
        int idx;

        getline(ss, cell, ','); idx = std::stoi(cell);
        getline(ss, name, ',');
        getline(ss, email, ',');
        getline(ss, ic, ',');
        getline(ss, phoneNum, ',');

        getline(ss, cell, ','); // Parse hire date
        int hDay, hMonth, hYear;
        sscanf(cell.c_str(), "%d/%d/%d", &hDay, &hMonth, &hYear);
        hireDate = Date(hDay, hMonth, hYear);

        getline(ss, cell, ','); // Parse birth date
        int bDay, bMonth, bYear;
        sscanf(cell.c_str(), "%d/%d/%d", &bDay, &bMonth, &bYear);
        birthDate = Date(bDay, bMonth, bYear);

        Employee emp(name, email, ic, phoneNum, hireDate, birthDate);
        employees.push_back(emp);
    }

    file.close();
}

bool isCSVFile(const string& filename) {
    return filename.size() > 4 && filename.substr(filename.size() - 4) == ".csv";
}

//case3
void displayEmployeesWithDateValidation(const std::vector<Employee>& employees, bool showIndex) {
    // Create separate vectors for valid and invalid employees
    std::vector<Employee> validEmployees;
    std::vector<Employee> invalidEmployees;
    
    // Separate employees based on birth date vs hired date
    for (const auto& emp : employees) {
        if (emp.getBirthDate() < emp.getHiredDate()) {
            validEmployees.push_back(emp);
        } else {
            invalidEmployees.push_back(emp);
        }
    }
    
    // Display valid employees first
    cout << "\n" << setw(70) << "Valid Employee Records (Birth date before Hired date) (total = " + to_string(validEmployees.size()) + ")\n";
    
    // Print table header for valid employees
    if (showIndex) {
        cout << "\n======================================================================================================================\n"
             << left << setw(5) << "Idx"   
             << setw(12) << "IC" 
             << setw(30) << "Name" 
             << setw(15) << "Phone" 
             << setw(12) << "Birth Date" 
             << setw(12) << "Hired Date" 
             << setw(25) << "Email" 
             << "\n======================================================================================================================\n";
    } else {
        cout << "\n======================================================================================================================\n"            
             << left << setw(12) << "IC" 
             << setw(30) << "Name" 
             << setw(15) << "Phone" 
             << setw(12) << "Birth Date" 
             << setw(12) << "Hired Date" 
             << setw(25) << "Email" 
             << "\n======================================================================================================================\n";
    }
    
    // Print each valid employee record
    for (size_t i = 0; i < validEmployees.size(); ++i) { 
        if (showIndex) {
            cout << left << setw(5) << i;
        }
        cout << left << setw(12) << validEmployees[i].getIC()
             << setw(30) << validEmployees[i].getName()
             << setw(15) << validEmployees[i].getPhoneNum()
             << setw(12) << validEmployees[i].getBirthDate().toString()
             << setw(12) << validEmployees[i].getHiredDate().toString()
             << setw(25) << validEmployees[i].getEmail()
             << "\n";
    }
    
    // Display invalid employees next
    cout << "\n" << setw(70) << "Invalid Employee Records (Birth date not before Hired date) (total = " + to_string(invalidEmployees.size()) + ")\n";
    
    // Print table header for invalid employees
    if (showIndex) {
        cout << "\n======================================================================================================================\n"
             << left << setw(5) << "Idx"   
             << setw(12) << "IC" 
             << setw(30) << "Name" 
             << setw(15) << "Phone" 
             << setw(12) << "Birth Date" 
             << setw(12) << "Hired Date" 
             << setw(25) << "Email" 
             << "\n======================================================================================================================\n";
    } else {
        cout << "\n======================================================================================================================\n"            
             << left << setw(12) << "IC" 
             << setw(30) << "Name" 
             << setw(15) << "Phone" 
             << setw(12) << "Birth Date" 
             << setw(12) << "Hired Date" 
             << setw(25) << "Email" 
             << "\n======================================================================================================================\n";
    }
    
    // Print each invalid employee record
    for (size_t i = 0; i < invalidEmployees.size(); ++i) { 
        if (showIndex) {
            cout << left << setw(5) << i;
        }
        cout << left << setw(12) << invalidEmployees[i].getIC()
             << setw(30) << invalidEmployees[i].getName()
             << setw(15) << invalidEmployees[i].getPhoneNum()
             << setw(12) << invalidEmployees[i].getBirthDate().toString()
             << setw(12) << invalidEmployees[i].getHiredDate().toString()
             << setw(25) << invalidEmployees[i].getEmail()
             << "\n";
    }
}

//case4
int printICValue() {
    // Print the current IC value, which will be updated globally
    cout << "\n-----------------------------------------------------";
    cout << "\n1) Enter an ic\t\t(current value = '"<< ICvalue << "')"; 
    cout << "\n2) Search for employee IC\t       = '" << ICvalue << "' (i.e. EXACT MATCH)";
    cout << "\n3) Search for employee IC containing\t '" << ICvalue << "' (i.e. PARTIAL MATCH)";
    cout << "\n4) Back to main menu ...";
    cout << "\n-----------------------------------------------------";
    
    int userEnteredNumber1;
    while (true) { // Keep looping until a valid number is entered
        cout << "\nPlease enter your choice (1 - 4): ";
        cin >> userEnteredNumber1;

        // Check if input is an integer and within the valid range
        if (cin.fail() || userEnteredNumber1 < 1 || userEnteredNumber1 > 4) {
            cout << "Invalid input! Please enter a number between 1 and 4";
            cin.clear(); // Clear error flags
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard invalid input
        } else {
            return userEnteredNumber1; // Valid input, return the choice
        }
    }
}

void searchExactMatch(const vector<Employee>& employees, const string& ic) {
    bool found = false;
    int count = 0; // Counter for matched records

    cout << "\nRecords with IC EXACTLY matching '" << ic << "' :\n";

	// Loop through employees and print all matching records
	for (const auto& emp : employees) {
	    if (emp.getIC() == ic) { 
	    	if (!found) {
				// Print table headers once
				cout << "============================================================================================================\n";
				cout << left << setw(12) << "IC"
					 << setw(20) << "Name"
					 << setw(15) << "Phone"
					 << setw(12) << "Birth Date"
					 << setw(12) << "Hired Date"
					 << setw(30) << "Email";
				cout << "\n============================================================================================================\n";
			}
	        cout << left << setw(12) << emp.getIC()
	             << setw(20) << emp.getName()
	             << setw(15) << emp.getPhoneNum()
	             << setw(12) << emp.getBirthDate().toString()
	             << setw(12) << emp.getHiredDate().toString()
	             << setw(30) << emp.getEmail() << "\n";
	        found = true;
	        count++;
	    }
 	}       
    // Display result summary
    if (found) {    	
        cout << "\n" << count << " records found, with name EXACTLY matching '" << ic << "' !!\n";
    } else {
        cout << "\nNo records found with exact match for name '" << ic << "' !!\n";
    }
}
	    	
void searchPartialMatchByIC(const vector<Employee>& employees, const string& ic) {
    bool found = false;
    int count = 0; // Counter for matched records
    
	string lowerIC = ic;
    transform(lowerIC.begin(), lowerIC.end(), lowerIC.begin(), ::tolower);
    
    cout << "\nRecords with IC PARTIALLY matching '" << ic << "' :\n";
    
	// Loop through employees and print all matching records
	for (const auto& emp : employees) {
		string lowerEmpIC = emp.getIC();
        transform(lowerEmpIC.begin(), lowerEmpIC.end(), lowerEmpIC.begin(), ::tolower);
        if (lowerEmpIC.find(lowerIC) != string::npos) {
	    	if (!found) {
	    		// Print table headers once
				cout << "============================================================================================================\n";
				cout << left << setw(12) << "IC"
					 << setw(20) << "Name"
					 << setw(15) << "Phone"
					 << setw(12) << "Birth Date"
					 << setw(12) << "Hired Date"
					 << setw(30) << "Email";
				cout << "\n============================================================================================================\n";
			}
	        cout << left << setw(12) << emp.getIC()
	             << setw(20) << emp.getName()
	             << setw(15) << emp.getPhoneNum()
	             << setw(12) << emp.getBirthDate().toString()
	             << setw(12) << emp.getHiredDate().toString()
	             << setw(30) << emp.getEmail() << "\n";
	        found = true;
	        count++;
	    }
	}
    // Display result summary
    if (found) {		
        cout << "\n" << count << " records found, with IC PARTIALLY matching '" << ic << "' !!\n";
    } else {
        cout << "\nNo records found with partial match for IC '" << ic << "' !!\n";
    }
}
     
//case5
int printNameValue() {
    // Print the current Name value, which will be updated globally
    cout << "\n-----------------------------------------------------";
    cout << "\n1) Enter a name\t\t(current value = '"<< Namevalue << "')";
    cout << "\n2) Search for employee name\t       = '" << Namevalue << "' (i.e. EXACT MATCH)";
    cout << "\n3) Search for employee name containing\t '" << Namevalue << "' (i.e. PARTIAL MATCH)";
    cout << "\n4) Back to main menu ...";
    cout << "\n-----------------------------------------------------";
    
    int userEnteredNumber2;
    while (true) { // Keep looping until a valid number is entered
        cout << "\nPlease enter your choice (1 - 4): ";
        cin >> userEnteredNumber2;

        // Check if input is an integer and within the valid range
        if (cin.fail() || userEnteredNumber2 < 1 || userEnteredNumber2 > 4) {
            cout << "Invalid input! Please enter a number between 1 and 4";
            cin.clear(); // Clear error flags
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard invalid input
        } else {
            return userEnteredNumber2; // Valid input, return the choice
        }
    }
}

void searchExactMatchByName(const vector<Employee>& employees, const string &name) {
    bool found = false;
    int count = 0; // Counter for matched records

    cout << "\nRecords with name EXACTLY matching '" << name << "' :\n";

	// Loop through employees and print all matching records
	for (const auto& emp : employees) {
	    if (emp.getName() == name) { 
	    	if (!found) {
				// Print table headers once
				cout << "============================================================================================================\n";
				cout << left << setw(12) << "IC"
					 << setw(20) << "Name"
					 << setw(15) << "Phone"
					 << setw(12) << "Birth Date"
					 << setw(12) << "Hired Date"
					 << setw(30) << "Email";
				cout << "\n============================================================================================================\n";
			}
	        cout << left << setw(12) << emp.getIC()
	             << setw(20) << emp.getName()
	             << setw(15) << emp.getPhoneNum()
	             << setw(12) << emp.getBirthDate().toString()
	             << setw(12) << emp.getHiredDate().toString()
	             << setw(30) << emp.getEmail() << "\n";
	        found = true;
	        count++;
	    }
 	}       
    // Display result summary
    if (found) {    	
        cout << "\n" << count << " records found, with name EXACTLY matching '" << name << "' !!\n";
    } else {
        cout << "\nNo records found with exact match for name '" << name << "' !!\n";
    }
}

void searchPartialMatchByName(const vector<Employee>& employees, const string &name) {
    bool found = false;
    int count = 0; // Counter for matched records
	
    // Convert search query to lowercase
    string lowerName = name;
    transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);
    
    cout << "\nRecords with name PARTIALLY matching '" << name << "' :\n";

    // Search for matching names
    for (const auto& emp : employees) {
        string lowerEmpName = emp.getName();
        transform(lowerEmpName.begin(), lowerEmpName.end(), lowerEmpName.begin(), ::tolower);
        // Check for partial match
        if (lowerEmpName.find(lowerName) != string::npos) {
            if (!found) { 
                // Print table headers ONCE when the first match is found
                cout << "============================================================================================================\n";
                cout << left << setw(12) << "IC"
                     << setw(20) << "Name"
                     << setw(15) << "Phone"
                     << setw(12) << "Birth Date"
                     << setw(12) << "Hired Date"
                     << setw(30) << "Email";
                cout << "\n============================================================================================================\n";
                found = true; // Mark that we found at least one record
            }

            // Print employee record
            cout << left << setw(12) << emp.getIC()
                 << setw(20) << emp.getName()
                 << setw(15) << emp.getPhoneNum()
                 << setw(12) << emp.getBirthDate().toString()
                 << setw(12) << emp.getHiredDate().toString()
                 << setw(30) << emp.getEmail()
                 << endl;
            
            count++; // Increment match count
        }
    }

    // Display final result summary
    if (found) {
        cout << "\n" << count << " records found, with name PARTIALLY matching '" << name << "' !!\n";
    } else {
        cout << "\nNo records found with partial match for name '" << name << "' !!\n";
    }
}

//case6
int printEmailValue() {
    // Print the current email value, which will be updated globally
    cout << "\n-----------------------------------------------------";
    cout << "\n1) Enter a email\t(current value = '"<< Emailvalue << "')";  // Display current email value with leading zero
    cout << "\n2) Search for employee email\t       = '" << Emailvalue << "' (i.e. EXACT MATCH)";
    cout << "\n3) Search for employee email containing\t '" << Emailvalue << "' (i.e. PARTIAL MATCH)";
    cout << "\n4) Back to main menu ...";
    cout << "\n-----------------------------------------------------";
    
    int userEnteredNumber3;
    while (true) { // Keep looping until a valid number is entered
        cout << "\nPlease enter your choice (1 - 4): ";
        cin >> userEnteredNumber3;

        // Check if input is an integer and within the valid range
        if (cin.fail() || userEnteredNumber3 < 1 || userEnteredNumber3 > 4) {
            cout << "Invalid input! Please enter a number between 1 and 4";
            cin.clear(); // Clear error flags
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard invalid input
        } else {
            return userEnteredNumber3; // Valid input, return the choice
        }
    }
}

void searchExactMatchByEmail(const vector<Employee>& employees, const string &email) {
    bool found = false;
    int count = 0; // Counter for matched records

    cout << "\nRecords with email EXACTLY matching '" << email << "' :\n";

	// Loop through employees and print all matching records
	for (const auto& emp : employees) {
	    if (emp.getEmail() == email) { 
	   		if (!found) {
	   			cout << "============================================================================================================\n";
				cout << left << setw(12) << "IC"
					 << setw(20) << "Name"
					 << setw(15) << "Phone"
					 << setw(12) << "Birth Date"
					 << setw(12) << "Hired Date"
					 << setw(30) << "Email";
				cout << "\n============================================================================================================\n";
			}
	        cout << left << setw(12) << emp.getIC()
	             << setw(20) << emp.getName()
	             << setw(15) << emp.getPhoneNum()
	             << setw(12) << emp.getBirthDate().toString()
	             << setw(12) << emp.getHiredDate().toString()
	             << setw(30) << emp.getEmail() << "\n";
	        found = true;
	        count++;
	    }
 	}    
    // Display result summary
    if (found) {   	
        cout << "\n" << count << " records found, with email EXACTLY matching '" << email << "' !!\n";
    } else {
        cout << "\nNo records found with exact match for email '" << email << "' !!\n";
    }
}

void searchPartialMatchByEmail(const vector<Employee>& employees, const string &email) {
    bool found = false;
    int count = 0; // Counter for matched records

    cout << "\nRecords with email PARTIALLY matching '" << email << "' :\n";
    
	// Loop through employees and print all matching records
	for (const auto& emp : employees) {
	    if (emp.getEmail().find(email) != string::npos) { 
	    	if (!found) { 
	    		// Print table headers once
				cout << "============================================================================================================\n";
				cout << left << setw(12) << "IC"
					 << setw(20) << "Name"
					 << setw(15) << "Phone"
					 << setw(12) << "Birth Date"
					 << setw(12) << "Hired Date"
					 << setw(30) << "Email";
				cout << "\n============================================================================================================\n";
			}
	        cout << left << setw(12) << emp.getIC()
	             << setw(20) << emp.getName()
	             << setw(15) << emp.getPhoneNum()
	             << setw(12) << emp.getBirthDate().toString()
	             << setw(12) << emp.getHiredDate().toString()
	             << setw(30) << emp.getEmail() << "\n";
	        found = true;
	        count++;
	    }
	}
    // Display result summary
    if (found) {    	
        cout << "\n" << count << " records found, with email PARTIALLY matching '" << email << "' !!\n";
    } else {
        cout << "\nNo records found with partial match for email '" << email << "' !!\n";
    }
}
//case7
int printPhoneNumValue() {
    // Print the current phone num value, which will be updated globally
    cout << "\n-----------------------------------------------------";
    cout << "\n1) Enter a phone number\t\t(current value = '"<< PhoneNumvalue << "')";  // Display current phone number value with leading zero
    cout << "\n2) Search for employee phone number\t       = '" << PhoneNumvalue << "' (i.e. EXACT MATCH)";
    cout << "\n3) Search for employee phone number containing  '" << PhoneNumvalue << "' (i.e. PARTIAL MATCH)";
    cout << "\n4) Back to main menu ...";
    cout << "\n-----------------------------------------------------";
    
    int userEnteredNumber4;
    while (true) { // Keep looping until a valid number is entered
        cout << "\nPlease enter your choice (1 - 4): ";
        cin >> userEnteredNumber4;

        // Check if input is an integer and within the valid range
        if (cin.fail() || userEnteredNumber4 < 1 || userEnteredNumber4 > 4) {
            cout << "Invalid input! Please enter a number between 1 and 4";
            cin.clear(); // Clear error flags
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard invalid input
        } else {
            return userEnteredNumber4; // Valid input, return the choice
        }
    }
}

void searchExactMatchByPhoneNum(const vector<Employee>& employees, const string &phoneNum) {
    bool found = false;
    int count = 0; // Counter for matched records

    cout << "\nRecords with phone number EXACTLY matching '" << phoneNum << "' :\n";

	// Loop through employees and print all matching records
	for (const auto& emp : employees) {
	    if (emp.getPhoneNum() == phoneNum) { 
	    	if (!found) {
				cout << "============================================================================================================\n";
				cout << left << setw(12) << "IC"
					 << setw(20) << "Name"
					 << setw(15) << "Phone"
					 << setw(12) << "Birth Date"
					 << setw(12) << "Hired Date"
					 << setw(30) << "Email";
				cout << "\n============================================================================================================\n";
			}
	        cout << left << setw(12) << emp.getIC()
	             << setw(20) << emp.getName()
	             << setw(15) << emp.getPhoneNum()
	             << setw(12) << emp.getBirthDate().toString()
	             << setw(12) << emp.getHiredDate().toString()
	             << setw(30) << emp.getEmail() << "\n";
	        found = true;
	        count++;
	    }
 	} 
    // Display result summary
    if (found) {    	
        cout << "\n" << count << " records found, with phone number EXACTLY matching '" << phoneNum << "' !!\n";
    } else {
        cout << "\nNo records found with exact match for phone number '" << phoneNum << "' !!\n";
    }
}

void searchPartialMatchByPhoneNum(const vector<Employee>& employees, const string &phoneNum) {
    bool found = false;
    int count = 0; // Counter for matched records

    cout << "\nRecords with phone number PARTIALLY matching '" << phoneNum << "' :\n";
   	
	// Loop through employees and print all matching records
	for (const auto& emp : employees) {
	    if (emp.getPhoneNum().find(phoneNum) != string::npos) { 
	    	if (!found) {
	    		// Print table headers once
				cout << "============================================================================================================\n";
				cout << left << setw(12) << "IC"
					 << setw(20) << "Name"
					 << setw(15) << "Phone"
					 << setw(12) << "Birth Date"
					 << setw(12) << "Hired Date"
					 << setw(30) << "Email";
				cout << "\n============================================================================================================\n";
			}
	        cout << left << setw(12) << emp.getIC()
	             << setw(20) << emp.getName()
	             << setw(15) << emp.getPhoneNum()
	             << setw(12) << emp.getBirthDate().toString()
	             << setw(12) << emp.getHiredDate().toString()
	             << setw(30) << emp.getEmail() << "\n";
	        found = true;
	        count++;
	    }
	}     
    // Display result summary
    if (found) {    	
        cout << "\n" << count << " records found, with phone number PARTIALLY matching '" << phoneNum << "' !!\n";
    } else {
        cout << "\nNo records found with partial match for phone number '" << phoneNum << "' !!\n";
    }
}
// Leap year function
bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// Function to check if a given date is valid
bool isValidDate(int day, int month, int year) {
    // Days in each month
    int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    // Adjust for leap years in February
    if (month == 2 && isLeapYear(year)) {
        daysInMonth[2] = 29;
    }

    // Validate day and month
    return (month >= 1 && month <= 12 && day >= 1 && day <= daysInMonth[month]);
}

// Function to get a valid date from user input
Date getDateFromUser(const string& prompt) {
    int day, month, year;
    char dash1, dash2; // To capture '-' characters

    while (true) {
        cout << prompt;
        string dateInput;
        cin >> dateInput; // Read full date as string

        // Use stringstream to parse input
        stringstream ss(dateInput);
        if (ss >> day >> dash1 >> month >> dash2 >> year &&
            dash1 == '-' && dash2 == '-' &&
            isValidDate(day, month, year) &&
            year > 1900) {  // Ensure valid date          

            return Date(day, month, year);
        } else {
            cout << "Invalid date format or values! Please enter a valid date in dd-mm-yyyy format.\n";
        }
    }
}

//case9
void displayUpdateMenu(const string& ic, const string& email, const string& name, const string& phoneNum, const Date& birthDate, const Date& hireDate) {
    cout << "\n+++++++++++++++++++++++++++++++++++++++\n";
    cout << "+++       Item to be updated ...      +++\n";
    cout << "+++++++++++++++++++++++++++++++++++++++++\n";

    cout << "1) Update IC            (curr. value = '" << ic << "')\n";
    cout << "2) Update Email         (curr. value = '" << email << "')\n";
    cout << "3) Update Name          (curr. value = '" << name << "')\n";
    cout << "4) Update Phone Number  (curr. value = '" << phoneNum << "')\n";
    cout << "5) Update Birth Date    (curr. value = '" << birthDate.toString() << "')\n";
    cout << "6) Update Hired Date    (curr. value = '" << hireDate.toString() << "')\n";
    cout << "7) Done with updates\n";

    cout << "+++++++++++++++++++++++++++++++++++++++\n";
}

int queryCurrentNoOfEmpRecs() {
  return (empDBSize);
}  
