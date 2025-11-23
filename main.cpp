#include <iostream>
#include <cstring>
#include <fstream>
#include <algorithm>
#include <cmath>
#include <cctype> // for ispunct() function
using namespace std;


// function to display welcome at the start
void displayWelcome() {
    cout << "\n\n=============================================\n";
    cout << "        WELCOME TO AlienXoft LIBRARY       \n";
    cout << "=============================================\n\n";
}

// function to display main menu
void displayMainMenu() {
    cout << "        Please choose an option below:\n";
    cout << "---------------------------------------------\n";
    cout << "   1 ) Proceed as Admin.                           \n";
    cout << "   2 ) Proceed as Student.                         \n";
    cout << "   3 ) Exit the System.                             \n";
    cout << "=============================================\n";
    cout << "   Enter your choice: ";
}

// display admin menu
void displayAdminMenu() {
    cout << "=============================================\n";
    cout << "                ADMIN PORTAL             " << endl;
    cout << "=============================================\n";
    cout << "   1 ) Add New Book" << endl;
    cout << "   2 ) Update Book Information" << endl;
    cout << "   3 ) Delete Book" << endl;
    cout << "   4 ) Search for a Book" << endl;
    cout << "   5 ) View All Books" << endl;
    cout << "   6 ) View All Registered Students" << endl;
    cout << "   7 ) Add New Student" << endl;
    cout << "   8 ) Update Student Information" << endl;
    cout << "   9 ) Remove Student" << endl;
    cout << "   10 ) Issue Book to Student" << endl;
    cout << "   11 ) Return Book" << endl;
    cout << "   12 ) View Issued Books Report" << endl;
    cout << "   13 ) Manage Admins[just creator]." << endl;
    cout << "   14 ) Logout." << endl;
    cout << "   15 ) Exit the system." << endl;
    cout << "=============================================\n";
    cout << "   Enter your choice: ";
}
// student properties 
void adminProperties(){
    displayAdminMenu();
    int choice;
    while(true){
        cin >> choice;
    }
}
// function to login admin
void loginAdmin() {
    string username;
    string pass;
    string storedUsername;
    string storedPassword;
    bool foundPassword = false;
    bool foundUsername = false;

    string storedCusername;
    string storedCpassword;
    bool foundCusername = false;
    bool foundCpassword = false;

    // Display login prompt
    cout << "\n=============================================\n";
    cout << "      ADMIN LOGIN - Please enter details     \n";
    cout << "=============================================\n";
    cin.ignore();
    while(true){
        cout << "\t    Username: ";
        getline(cin, username);  // Accept username input
        cout << "\t    Password: ";
        getline(cin, pass);  // Accept password input

        // Open and read username file
        ifstream admin_username;
        admin_username.open("Data/Users/Admin/username.txt");
        int username_line = 0;
        while(getline(admin_username, storedUsername)){
            if(username == storedUsername){
                foundUsername = true;
                break; 
            }
            username_line++;
        }
        if(!admin_username.is_open()){
            cout << "Server Down u......!" << endl;
        }
        admin_username.close();  // Close the username file

        // Open and read password file
        ifstream admin_password;
        admin_password.open("Data/Users/Admin/password.txt");
        int password_line = 0;
        while(getline(admin_password, storedPassword)){
            if(pass == storedPassword && foundUsername){
                foundPassword = true;  // If the password matches and username was found
                break;  // Exit the loop if the password is correct
            }
            password_line++;
        }
        if(!admin_password.is_open()){
            cout << "Server Down p............!" << endl;
        }
        admin_password.close();  // Close the password file


        // creator    
        // Open and read username file
        ifstream creator_username;
        creator_username.open("Data/Users/Admin/creator/username.txt");
        while(getline(creator_username, storedCusername)){
            if(username == storedCusername){
                foundCusername = true;
                break; 
            }
        }
        creator_username.close();  // Close the username file

        // Open and read password file
        ifstream creator_password;
        creator_password.open("Data/Users/Admin/creator/password.txt");
        while(getline(creator_password, storedCpassword)){
            if(pass == storedCpassword && foundCusername){
                foundCpassword = true;  // If the password matches and username was found
                break;  // Exit the loop if the password is correct
            }
        }
        creator_password.close();  // Close the password file

        // Check if both username and password are correct
        if((foundUsername && foundPassword && username_line == password_line) || ( foundCpassword && foundCusername) ){
            cout << "\n\t    Login Successfully !\n";
            adminProperties();  // Proceed to admin panel
            break;  // Exit the while loop after successful login
        } else {
            cout << "\n\tInvalid username or password.\n\n";
        }
    }
}

// function to display admin authentication
void display_Admin_Auth_Menu() {
    cout << "\n=============================================\n";
    cout << "            Admin Authentication     \n";
    cout << "=============================================\n";
    cout << "   1 ) Login.\n";
    cout << "   2 ) Back to Main Menu.\n";
    cout << "   3 ) Exit.\n";
    cout << "=============================================\n";
    cout << "   Enter your choice: ";
}

// Function to display student authentication menu
void display_Student_Auth_Menu() {
    cout << "\n=============================================\n";
    cout << "            Student Authentication            \n";
    cout << "=============================================\n";
    cout << "   1 ) Login.\n";
    cout << "   2 ) Sign Up.\n";
    cout << "   3 ) Back to Main Menu.\n";
    cout << "   4 ) Exit.\n";
    cout << "=============================================\n";
    cout << "   Enter your choice: ";
}


// function for admin authentication
void adminAuthentication() {
    int choice;
    display_Admin_Auth_Menu();
    while (true) {
        cin >> choice;
        switch (choice) {
            case 1:
                loginAdmin();
                break;
            case 2:
                cout << endl;
                cout << "\tGoing back to the main menu...\n";
                return; // This will exit the admin authentication function and go back to main menu
            case 3:
                exit(0); // Exit the program
            default:
                cout << "Invalid choice. Please try again.\n";
                break;
        }
    }
}

void studentProperties(){

    cout << "\n=============================================\n";
    cout << "                STUDENT PORTAL                \n";
    cout << "=============================================\n";
    cout << "   1 ) View Available Books.\n";
    cout << "   2 ) Search for a Book.\n";
    cout << "   3 ) View Issued Books.\n";
    cout << "   4 ) Request a Book.\n";
    cout << "   5 ) Return a Book.\n";
    cout << "   6 ) Update Personal Information.\n";
    cout << "   7 ) Logout.\n";
    cout << "   8 ) Exit the system.\n";
    cout << "=============================================\n";
    cout << "   Enter your choice: ";
    int choice;
    while(true){
        cin >> choice;
    }
}

bool strongPassword(string pass){
    int len = pass.length();
    if(len < 8){
        return false;
    }
    int capital = 0;
    int special = 0;
    int digit = 0;

    for (int i = 0; i < len; i++){
        if(pass[i] >= 'A' && pass[i] <= 'Z'){
            capital++;
        }
        else if(pass[i] >= '0' && pass[i] <= '9'){
                digit++;
        }
        else if(ispunct(pass[i])){
            special++;
        }
    }

    if(capital >= 1 && digit >=1 && special >= 1){
        return true;
    }
    else{
        return false;
    }
}

void signUpSuccess(){
    cout << "\n\n";
    cout << "=============================================\n";
    cout << "              Congratulations!                \n";
    cout << "=============================================\n";
    cout << "  Your account has been successfully created! \n";
    cout << "    Welcome to the AlienXoft Library System!  \n";
    cout << "=============================================\n";
    cout << "         Happy Learning and Exploring!        \n";
    cout << "=============================================\n\n";
}
// student login system
void studentLogin(){
    string username;
    string pass;
    string storedUsername;
    string storedPassword;
    bool foundPassword = false;
    bool foundUsername = false;

    // Display login prompt 
    cout << "\n=============================================\n";
    cout << "    Student LOGIN - Please enter details\n";
    cout << "=============================================\n";
    cin.ignore();
    while(true){
        cout << "\tUsername: ";
        getline(cin, username);  // Accept username input

        cout << "\tPassword: ";
        getline(cin, pass);  // Accept password input
 
        // Open and read username file
        ifstream student_username;
        student_username.open("Data/Users/Student/username.txt",ios::in);
        int username_line = 0;
        while(getline(student_username, storedUsername)){
            if(username == storedUsername){
                foundUsername = true;
                break; 
            }
            username_line++;
        }
        if(!student_username.is_open()){
            cout << "Server Down u ....... !" << endl;
        }
        student_username.close();  // Close the username file

        // Open and read password file
        ifstream student_password;
        student_password.open("Data/Users/Student/password.txt",ios::in);
        int password_line = 0;
        while(getline(student_password, storedPassword)){
            if(pass == storedPassword && foundUsername){
                foundPassword = true;  // If the password matches and username was found
                break;  // Exit the loop if the password is correct
            }
            password_line++;
        }

        if(!student_password.is_open()){
            cout << "Server Down p........ !" << endl;
        }
        student_password.close();  // Close the password file

        // Check if both username and password are correct
        if(foundUsername && foundPassword && username_line == password_line){
            cout << "\n\t    Login Successfully !";
            studentProperties();  // Proceed to student panel
            break;  // Exit the while loop after successful login
        } else {
            cout << "\n\tInvalid username or password.\n\n";
        }
    }
}
// insert student info to data base 
void insertStudentInfo(string fullName, string userName, string arid, string degree, 
    string telephone, string pass){

        // enter name
        fstream nameFile;
        nameFile.open("Data/Users/Student/fullName.txt",ios::out | ios::app);
        nameFile << fullName << endl;
        nameFile.close();

        // enter username
        fstream usernameFile;
        usernameFile.open("Data/Users/Student/username.txt",ios::out | ios::app);
        usernameFile << userName << endl;
        usernameFile.close();

        // enter arid no
        fstream aridFile;
        aridFile.open("Data/Users/Student/arid.txt",ios::out | ios::app);
        aridFile << arid << endl;
        aridFile.close();

        
        // enter degree
        fstream degreeFile;
        degreeFile.open("Data/Users/Student/degree.txt",ios::out | ios::app);
        degreeFile << degree << endl;
        degreeFile.close();

        // enter telephone
        fstream telephoneFile;
        telephoneFile.open("Data/Users/Student/telephone.txt",ios::out | ios::app);
        telephoneFile << telephone << endl;
        telephoneFile.close();

        // enter password
        fstream passwordFile;
        passwordFile.open("Data/Users/Student/password.txt",ios::out | ios::app);
        passwordFile << pass << endl;
        passwordFile.close();

        signUpSuccess();
        studentProperties();
}
// student signUp
void studentSignUp(){
    string fullName;
    string arid;
    string degree;
    string telephone;
    string pass;
    string userName;

    // Display Sigunup prompt
    cout << endl;
    cout << "=============================================\n";
    cout << "    Student SignUP - Please enter details\n";
    cout << "=============================================\n";
    cout << "\tFull Name : ";
    cin.ignore();
    getline(cin,fullName);
    cout << "\tUser Name : ";
    getline(cin, userName);
    cout << "\tArid No : ";
    getline(cin, arid);
    cout << "\tDegree : ";
    getline(cin, degree);
    cout << "\tTel : ";
    getline(cin, telephone);
    cout << "\tPassword : ";
    while(true){
        getline(cin,pass);
        if(strongPassword(pass)){
            cout << endl;
            cout << "\t\tSignup Successfully !" << endl;
            insertStudentInfo(fullName, userName, arid, degree, telephone, pass);
            break;
        }
        else{
            cout << "\tWeak Password, Enter Again : ";
        }
    }
}

// function for student authentication
void studentAuthentication() {
    int choice;
    display_Student_Auth_Menu();
    while(true){
        cin >> choice;
        switch(choice){
            case 1:
                studentLogin();
                break;
            case 2 :
                studentSignUp();
            case 3 :
                cout << endl;
                cout << "\tGoing back to the main menu...\n";
                return;
            case 4:
                exit(0);
            default:
                cout << "\tInvalid choice." << endl;
                cout << "\tEnter choice again : ";
        }
    }
}

// function to check user authentication
void userAuthentication() {
    int choice;
    displayMainMenu();
    while (true) {
        cin >> choice;
        switch (choice) {
            case 1:
                adminAuthentication();
                displayMainMenu();  // Display the main menu again after admin authentication
                break;
            case 2:
                studentAuthentication();
                displayMainMenu();  // Display the main menu again after student authentication
                break;
            case 3:
                exit(0); // Exit the program
            default:
                cout << "---------------------------------------------\n";
                cout << "   You Entered a Wrong Choice. Please try again: ";
                break;
        }
    }
}

int main() {
    displayWelcome();
    userAuthentication();
    return 0;
}
