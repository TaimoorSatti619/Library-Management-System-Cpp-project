#include<iostream>
#include<cstring>
#include<algorithm>
#include<iomanip>
#include<fstream>
#include<vector>

using namespace std;

struct Creator{
    string username = "shubbu";
    string password ="alien";
};

struct Student {
    string name;
    string arid;
    string degree;
    string semester;
    string tel;
    string username;
    string password;
};

struct Admin{
    string name;
    string username;
    string password;
};

struct Book{
    string title;
    string author;
    string ISBN;
    string publish_date;
    string pages;
    string arid;
};


// function prototypes
void displayWelcome();
void displayMainMenu();
void userAuthentication();
void adminAuthentication();
void studentAuthentication();
void creatorAuthentication();

void display_Admin_Auth_Menu();
void loginAdmin();
void adminProperties();
void displayAdminMenu();

void display_Student_Auth_Menu();
void studentLogin();
bool strongPassword(string pass);
void studentProperties();
void signUpSuccess();
void insertStudentInfo(string fullName, string userName, string arid, string degree,
                       string semester, string telephone, string pass);
void studentSignUp();

void display_ceator_Auth_Menu();
void creatorLogin();
void creatorPortal();
void addAdmin();
void updateAdmin();
void deleteAdmin();
void searchAdmin();
void viewAdmins();

void addBook();
void updateBook();
void deleteBook();
void searchBook();
void viewAllBooks();
void viewStudents();
void addStudent();
void updateStudent();
void removeStudent();
void issueBook();
void returnBook();
void viewIssueBooks();
void viewAvailableBooks();

void requestBook();

// Global Memory 
Creator c;
vector<Admin> admins;
vector<Student> students;
vector<Book> available_books;
vector<Book> issued_books;

int main(){
    displayWelcome();
    userAuthentication();
    return 0;
}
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
    cout << "   3 ) Proceed as Super Admin.                     \n";
    cout << "   4 ) Exit the System.                             \n";
    cout << "=============================================\n";
    cout << "   Enter your choice: ";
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
                displayMainMenu(); 
                break;
            case 2:
                studentAuthentication();
                displayMainMenu(); 
                break;
            case 3:
                creatorAuthentication();
                displayMainMenu();
                break;
            case 4:
                exit(0); 
            default:
                cout << "---------------------------------------------\n";
                cout << "   You Entered a Wrong Choice. Please try again: ";
                break;
        }
    }
}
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
                return; 
            case 3:
                exit(0);
            default:
                cout << "Invalid choice. Please try again.\n";
                break;
        }
    }
}

void loginAdmin() {
    string username;
    string pass;
    string storedUsername;
    string storedPassword;
    bool foundPassword = false;
    bool foundUsername = false;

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
            cout << "Server Down username......!" << endl;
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
            cout << "Server Down password............!" << endl;
        }
        admin_password.close();  // Close the password file

        // Check if both username and password are correct
        if(foundUsername && foundPassword && username_line == password_line){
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
void adminProperties(){
    displayAdminMenu();
    int choice;
    while(true){
        cin >> choice;
    }
}
// display admin menu
void displayAdminMenu() {

    // Fetching student from files to struct
    students.clear();
    fstream nameFile, aridFile, degreeFile, semesterFile, usernameFile, passwordFile, telFile;
    nameFile.open("Data/Users/Student/fullName.txt");
    aridFile.open("Data/Users/Student/arid.txt");
    degreeFile.open("Data/Users/Student/degree.txt");
    semesterFile.open("Data/Users/Student/semester.txt");
    usernameFile.open("Data/Users/Student/username.txt");
    passwordFile.open("Data/Users/Student/password.txt");
    telFile.open("Data/Users/Student/telFile.txt");

    string name, arid, degree, semester, username, password, tel;
    while (getline(nameFile, name) && getline(aridFile,arid) && getline(degreeFile,degree) && getline(semesterFile,semester) && getline(usernameFile,username) && getline(passwordFile,password) && getline(telFile,tel)) {
        Student s;
        s.name = name;
        s.arid = arid;
        s.degree = degree;
        s.semester = semester;
        s.username = username;
        s.password = password;
        s.tel = tel;
        students.push_back(s);
    }

    nameFile.close();
    aridFile.close();
    degreeFile.close();
    semesterFile.close();
    usernameFile.close();
    passwordFile.close();
    telFile.close();


    // fetching available books from file to struct
    available_books.clear();
    fstream titleFile, isbnFile, authorFile, publishFile, pagesFile;
    titleFile.open("Data/Books/Available/title.txt");
    isbnFile.open("Data/Books/Available/isbn.txt");
    authorFile.open("Data/Books/Available/author.txt");
    publishFile.open("Data/Books/Available/publish_date.txt");
    pagesFile.open("Data/Books/Available/pages.txt");

    string title, isbn, author, publish, page;
    while(getline(titleFile, title) && getline(isbnFile, isbn) && getline(authorFile, author) && getline(publishFile, publish) && getline(pagesFile, page)){
        Book b;
        b.title = title;
        b.ISBN = isbn;
        b.author = author;
        b.publish_date = publish;
        b.pages = page;
        available_books.push_back(b);
    }
    titleFile.close();
    isbnFile.close();
    authorFile.close();
    publishFile.close();
    pagesFile.close();

    // fetching issued books from file to struct
    issued_books.clear();
    fstream ItitleFile, IisbnFile, IauthorFile, IpublishFile, IpagesFile, IaridFile;
    ItitleFile.open("Data/Books/Issued/title.txt");
    IisbnFile.open("Data/Books/Issued/isbn.txt");
    IauthorFile.open("Data/Books/Issued/author.txt");
    IpublishFile.open("Data/Books/Issued/publish_date.txt");
    IpagesFile.open("Data/Books/Issued/pages.txt");
    IaridFile.open("Data/Books/Issued/arid.txt");

    string Ititle, Iisbn, Iauthor, Ipublish, Ipage, iarid;
    while(getline(ItitleFile, Ititle) && getline(IisbnFile, Iisbn) && getline(IauthorFile, Iauthor) && getline(IpublishFile, Ipublish) && getline(IpagesFile, Ipage) && getline(IaridFile, iarid)){
        Book i;
        i.title = Ititle;
        i.ISBN = Iisbn;
        i.author = Iauthor;
        i.publish_date = Ipublish;
        i.pages = Ipage;
        i.arid = iarid;
        issued_books.push_back(i);
    }
    ItitleFile.close();
    IisbnFile.close();
    IauthorFile.close();
    IpublishFile.close();
    IpagesFile.close();
    IaridFile.close();

    int choice;
    while(true){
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
        cout << "   13 ) View Available Books" << endl;
        cout << "   14 ) Logout." << endl;
        cout << "   15 ) Exit the system." << endl;
        cout << "=============================================\n";
        cout << "   Enter your choice: ";
        cin >> choice;
        switch(choice){
            case 1:
                addBook();
                break;
            case 2:
                updateBook();
                break;
            case 3:
                deleteBook();
                break;
            case 4:
                searchBook();
                break;
            case 5:
                viewAllBooks();
                break;
            case 6:
                viewStudents();
                break;
            case 7:
                addStudent();
                break;
            case 8:
                updateStudent();
                break;
            case 9:
                removeStudent();
                break;
            case 10:
                issueBook();
                break;
            case 11:
                returnBook();
                break;
            case 12:
                viewIssueBooks();
                break;
            case 13:
                viewAvailableBooks();
                break;
            case 14:
                cout << "\n\n";
                userAuthentication();
                break;
            case 15:
                exit(0);
            default:
                cout << "\nInvalid Choice | Try Again\n";
         }

        // backed to save data students after operation
        fstream nameFile, aridFile, degreeFile, semesterFile, usernameFile, passwordFile, telFile;
        nameFile.open("Data/Users/Student/fullName.txt", ios::out | ios::trunc);
        aridFile.open("Data/Users/Student/arid.txt", ios::out | ios::trunc);
        degreeFile.open("Data/Users/Student/degree.txt", ios::out | ios::trunc);
        semesterFile.open("Data/Users/Student/semester.txt", ios::out | ios::trunc);
        usernameFile.open("Data/Users/Student/username.txt", ios::out | ios::trunc);
        passwordFile.open("Data/Users/Student/password.txt", ios::out | ios::trunc);
        telFile.open("Data/Users/Student/telFile.txt", ios::out | ios::trunc);

        for (int i = 0; i<students.size(); i++){
            nameFile << students[i].name << endl;
            aridFile << students[i].arid << endl;
            degreeFile << students[i].degree << endl;
            semesterFile << students[i].semester << endl;
            usernameFile << students[i].username << endl;
            passwordFile << students[i].password << endl;
            telFile << students[i].tel << endl;
        }

        // saving available books to files
        fstream titleFile, isbnFile, authorFile, publishFile, pagesFile;
        titleFile.open("Data/Books/Available/title.txt", ios::out | ios::trunc);
        isbnFile.open("Data/Books/Available/isbn.txt", ios::out | ios::trunc);
        authorFile.open("Data/Books/Available/author.txt", ios::out | ios::trunc);
        publishFile.open("Data/Books/Available/publish_date.txt", ios::out | ios::trunc);
        pagesFile.open("Data/Books/Available/pages.txt", ios::out | ios::trunc);

        for (int i = 0; i<available_books.size(); i++){
            titleFile << available_books[i].title << endl;
            isbnFile << available_books[i].ISBN << endl;
            authorFile << available_books[i].author << endl;
            publishFile << available_books[i].publish_date << endl;
            pagesFile << available_books[i].pages << endl;
        }

        titleFile.close();
        isbnFile.close();
        authorFile.close();
        publishFile.close();
        pagesFile.close();

        // saving issued books to files
        fstream ItitleFile, IisbnFile, IauthorFile, IpublishFile, IpagesFile, IaridFile;
        ItitleFile.open("Data/Books/Issued/title.txt", ios::out | ios::trunc);
        IisbnFile.open("Data/Books/Issued/isbn.txt", ios::out | ios::trunc);
        IauthorFile.open("Data/Books/Issued/author.txt", ios::out | ios::trunc);
        IpublishFile.open("Data/Books/Issued/publish_date.txt", ios::out | ios::trunc);
        IpagesFile.open("Data/Books/Issued/pages.txt", ios::out | ios::trunc);
        IaridFile.open("Data/Books/Issued/arid.txt", ios::out | ios::trunc);


        for (int i = 0; i<issued_books.size(); i++){
            ItitleFile << issued_books[i].title << endl;
            IisbnFile << issued_books[i].ISBN << endl;
            IauthorFile << issued_books[i].author << endl;
            IpublishFile << issued_books[i].publish_date << endl;
            IpagesFile << issued_books[i].pages << endl;
            IaridFile << issued_books[i].arid << endl;
        }
        
        ItitleFile.close();
        IisbnFile.close();
        IauthorFile.close();
        IpublishFile.close();
        ItitleFile.close();
        IaridFile.close();
    }
}

// admin here .............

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
void studentProperties(){
    // Fetching student from files to struct
    students.clear();
    fstream nameFile, aridFile, degreeFile, semesterFile, usernameFile, passwordFile, telFile;
    nameFile.open("Data/Users/Student/fullName.txt");
    aridFile.open("Data/Users/Student/arid.txt");
    degreeFile.open("Data/Users/Student/degree.txt");
    semesterFile.open("Data/Users/Student/semester.txt");
    usernameFile.open("Data/Users/Student/username.txt");
    passwordFile.open("Data/Users/Student/password.txt");
    telFile.open("Data/Users/Student/telFile.txt");

    string name, arid, degree, semester, username, password, tel;
    while (getline(nameFile, name) && getline(aridFile,arid) && getline(degreeFile,degree) && getline(semesterFile,semester) && getline(usernameFile,username) && getline(passwordFile,password) && getline(telFile,tel)) {
        Student s;
        s.name = name;
        s.arid = arid;
        s.degree = degree;
        s.semester = semester;
        s.username = username;
        s.password = password;
        s.tel = tel;
        students.push_back(s);
    }

    nameFile.close();
    aridFile.close();
    degreeFile.close();
    semesterFile.close();
    usernameFile.close();
    passwordFile.close();
    telFile.close();


    // fetching available books from file to struct
    available_books.clear();
    fstream titleFile, isbnFile, authorFile, publishFile, pagesFile;
    titleFile.open("Data/Books/Available/title.txt");
    isbnFile.open("Data/Books/Available/isbn.txt");
    authorFile.open("Data/Books/Available/author.txt");
    publishFile.open("Data/Books/Available/publish_date.txt");
    pagesFile.open("Data/Books/Available/pages.txt");

    string title, isbn, author, publish, page;
    while(getline(titleFile, title) && getline(isbnFile, isbn) && getline(authorFile, author) && getline(publishFile, publish) && getline(pagesFile, page)){
        Book b;
        b.title = title;
        b.ISBN = isbn;
        b.author = author;
        b.publish_date = publish;
        b.pages = page;
        available_books.push_back(b);
    }
    titleFile.close();
    isbnFile.close();
    authorFile.close();
    publishFile.close();
    pagesFile.close();

    // fetching issued books from file to struct
    issued_books.clear();
    fstream ItitleFile, IisbnFile, IauthorFile, IpublishFile, IpagesFile, IaridFile;
    ItitleFile.open("Data/Books/Issued/title.txt");
    IisbnFile.open("Data/Books/Issued/isbn.txt");
    IauthorFile.open("Data/Books/Issued/author.txt");
    IpublishFile.open("Data/Books/Issued/publish_date.txt");
    IpagesFile.open("Data/Books/Issued/pages.txt");
    IaridFile.open("Data/Books/Issued/arid.txt");

    string Ititle, Iisbn, Iauthor, Ipublish, Ipage, Iarid;
    while(getline(ItitleFile, Ititle) && getline(IisbnFile, Iisbn) && getline(IauthorFile, Iauthor) && getline(IpublishFile, Ipublish) && getline(IpagesFile, Ipage) && getline(IaridFile, Iarid)){
        Book i;
        i.title = Ititle;
        i.ISBN = Iisbn;
        i.author = Iauthor;
        i.publish_date = Ipublish;
        i.pages = Ipage;
        i.arid = Iarid;
        issued_books.push_back(i);
    }
    ItitleFile.close();
    IisbnFile.close();
    IauthorFile.close();
    IpublishFile.close();
    IpagesFile.close();
    IaridFile.close();

    int choice;
    while(true){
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
    cin >> choice;
    switch(choice){
        case 1:
            viewAvailableBooks();
            break;
        case 2:
            searchBook();
            break;
        case 3:
            viewIssueBooks();
            break;
        case 4:
            requestBook();
            break;
        case 5:
            returnBook();
            break;
        case 6:
            updateStudent();
            break;
        case 7:
            cout << "\n\n";
            userAuthentication();
            break;
        case 8:
            exit(0);
        default:
            cout << "\n\tInvalid Choice | Try Again\n";
        }
        // backed to save data students after operation
        fstream nameFile, aridFile, degreeFile, semesterFile, usernameFile, passwordFile, telFile;
        nameFile.open("Data/Users/Student/fullName.txt", ios::out | ios::trunc);
        aridFile.open("Data/Users/Student/arid.txt", ios::out | ios::trunc);
        degreeFile.open("Data/Users/Student/degree.txt", ios::out | ios::trunc);
        semesterFile.open("Data/Users/Student/semester.txt", ios::out | ios::trunc);
        usernameFile.open("Data/Users/Student/username.txt", ios::out | ios::trunc);
        passwordFile.open("Data/Users/Student/password.txt", ios::out | ios::trunc);
        telFile.open("Data/Users/Student/telFile.txt", ios::out | ios::trunc);

        for (int i = 0; i<students.size(); i++){
            nameFile << students[i].name << endl;
            aridFile << students[i].arid << endl;
            degreeFile << students[i].degree << endl;
            semesterFile << students[i].semester << endl;
            usernameFile << students[i].username << endl;
            passwordFile << students[i].password << endl;
            telFile << students[i].tel << endl;
        }
        nameFile.close();
        aridFile.close();
        degreeFile.close();
        semesterFile.close();
        usernameFile.close();
        passwordFile.close();
        telFile.close();

        // saving available books to files
        fstream titleFile, isbnFile, authorFile, publishFile, pagesFile;
        titleFile.open("Data/Books/Available/title.txt", ios::out | ios::trunc);
        isbnFile.open("Data/Books/Available/isbn.txt", ios::out | ios::trunc);
        authorFile.open("Data/Books/Available/author.txt", ios::out | ios::trunc);
        publishFile.open("Data/Books/Available/publish_date.txt", ios::out | ios::trunc);
        pagesFile.open("Data/Books/Available/pages.txt", ios::out | ios::trunc);

        for (int i = 0; i<available_books.size(); i++){
            titleFile << available_books[i].title << endl;
            isbnFile << available_books[i].ISBN << endl;
            authorFile << available_books[i].author << endl;
            publishFile << available_books[i].publish_date << endl;
            pagesFile << available_books[i].pages << endl;
        }

        titleFile.close();
        isbnFile.close();
        authorFile.close();
        publishFile.close();
        pagesFile.close();

        // saving issued books to files
        fstream ItitleFile, IisbnFile, IauthorFile, IpublishFile, IpagesFile, IaridFile;
        ItitleFile.open("Data/Books/Issued/title.txt", ios::out | ios::trunc);
        IisbnFile.open("Data/Books/Issued/isbn.txt", ios::out | ios::trunc);
        IauthorFile.open("Data/Books/Issued/author.txt", ios::out | ios::trunc);
        IpublishFile.open("Data/Books/Issued/publish_date.txt", ios::out | ios::trunc);
        IpagesFile.open("Data/Books/Issued/pages.txt", ios::out | ios::trunc);
        IaridFile.open("Data/Books/Issued/arid.txt", ios::out | ios::trunc);


        for (int i = 0; i<issued_books.size(); i++){
            ItitleFile << issued_books[i].title << endl;
            IisbnFile << issued_books[i].ISBN << endl;
            IauthorFile << issued_books[i].author << endl;
            IpublishFile << issued_books[i].publish_date << endl;
            IpagesFile << issued_books[i].pages << endl;
            IaridFile << issued_books[i].arid << endl;
        }
        
        ItitleFile.close();
        IisbnFile.close();
        IauthorFile.close();
        IpublishFile.close();
        ItitleFile.close();
        IaridFile.close();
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
// insert student info to data base 
void insertStudentInfo(string fullName, string userName, string arid, string degree, 
    string semester, string telephone, string pass){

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

        // enter semester
        fstream semesterFile;
        semesterFile.open("Data/Users/Student/semester.txt",ios::out | ios::app);
        semesterFile << semester << endl;
        semesterFile.close();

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
        cout << "\t\tPlease Login! \n";
        studentAuthentication();
}

// student signUp
void studentSignUp(){
    string fullName;
    string arid;
    string degree;
    string semester;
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
    cout << "\tSemester : ";
    getline(cin, semester);
    cout << "\tTel : ";
    getline(cin, telephone);
    cout << "\tPassword : ";
    while(true){
        getline(cin,pass);
        if(strongPassword(pass)){
            cout << endl;
            cout << "\t\tSignup Successfully !" << endl;
            insertStudentInfo(fullName, userName, arid, degree, semester, telephone, pass);
            break;
        }
        else{
            cout << "\tWeak Password, Enter Again : ";
        }
    }
}
void creatorAuthentication(){
    display_ceator_Auth_Menu();
    int choice;
    while(true){
        cin >> choice;
        switch(choice){
            case 1 :
                creatorLogin();
                break;
            case 2 :
                return;
            case 3 :
                exit(0);
            default :
                cout << "Wrong choice , enter again " << endl;
        }
    }
}
void display_ceator_Auth_Menu() {
    int choice;
    cout << "\n=============================================\n";
    cout << "         Super Admin Authentication           \n";
    cout << "=============================================\n";
    cout << "   1 ) Login.\n";
    cout << "   2 ) Back to Main Menu.\n";
    cout << "   3 ) Exit.\n";
    cout << "=============================================\n";
    cout << "   Enter your choice: ";
}
void creatorLogin(){
    string username;
    string password;
    // Display login prompt
    cout << "\n=============================================\n";
    cout << "   SUPER-ADMIN LOGIN - Please enter details    \n";
    cout << "=============================================\n";
    cin.ignore();
    while(true){
        cout << "\t    Username: ";
        getline(cin, username);  // Accept username input
        cout << "\t    Password: ";
        getline(cin, password);  // Accept password input

        if(username == c.username && password == c.password){
            cout << "\n\t    Login Successfully !" << endl;
            creatorPortal();
        }
        else{
            cout << "\n\tInvalid info | Try again " << endl;
            cout << endl;
        }
    }
}
void creatorPortal() {
    // Fetching admin data from files to struct
    admins.clear();
    fstream nameFile,
    usernameFile, passwordFile;
    nameFile.open("Data/Users/Admin/name.txt");
    usernameFile.open("Data/Users/Admin/username.txt");
    passwordFile.open("Data/Users/Admin/password.txt");

    string name, user, pass;
    while (getline(nameFile, name) && getline(usernameFile, user) && getline(passwordFile, pass)) {
        Admin admin;
        admin.name = name;
        admin.username = user;
        admin.password = pass;
        admins.push_back(admin);
    }

    nameFile.close();
    usernameFile.close();
    passwordFile.close();

    while (true) {
        cout << "=============================================\n";
        cout << "             SUPER-ADMIN PORTAL             " << endl;
        cout << "=============================================\n";
        cout << "   1 ) Add New Admin" << endl;
        cout << "   2 ) Update Admin Information" << endl;
        cout << "   3 ) Delete Admin" << endl;
        cout << "   4 ) Search for an Admin" << endl;
        cout << "   5 ) View All Admins" << endl;
        cout << "   6 ) Logout." << endl;
        cout << "   7 ) Exit the system." << endl;
        cout << "=============================================\n";
        cout << "   Enter your choice: ";
        int choice;
        cin >> choice;

        switch (choice) {
            case 1:
                addAdmin();
                break;
            case 2:
                updateAdmin();
                break;
            case 3:
                deleteAdmin();
                break;
            case 4:
                searchAdmin();
                break;
            case 5:
                viewAdmins();
                break;
            case 6:
                cout << "\n\n";
                userAuthentication();
                break;
            case 7:
                exit(0);
            default:
                cout << "\n\tInvalid choice | Enter Again\n";
                continue;
        }

        // Write updated admin data to files after each operation
        nameFile.open("Data/Users/Admin/name.txt", ios::out | ios::trunc);
        usernameFile.open("Data/Users/Admin/username.txt", ios::out | ios::trunc);
        passwordFile.open("Data/Users/Admin/password.txt", ios::out | ios::trunc);


        for (int i = 0; i < admins.size(); i++){
            nameFile << admins[i].name << endl;
            usernameFile << admins[i].username<<endl;
            passwordFile << admins[i].password<<endl;
        }

        nameFile.close();
        usernameFile.close();
        passwordFile.close();
    }
}

void addAdmin() {
    cout << "\n=============================================\n";
    cout << "             Adding New Admin             " << endl;
    cout << "=============================================\n";
    Admin newAdmin;
    cin.ignore(); // Clear the input buffer
    cout << "\n\tEnter Name : ";
    getline(cin, newAdmin.name);
    cout << "\tEnter Username : ";
    getline(cin, newAdmin.username);
    cout << "\tEnter Password : ";
    getline(cin, newAdmin.password);
    admins.push_back(newAdmin);
    cout << "\n\tAdmin Added Successfully!\n";
}
void updateAdmin(){
    cout << "\n=============================================\n";
    cout << "             Updating  Admin             " << endl;
    cout << "==============================================\n";
    string username;
    cin.ignore();
    cout << "\n\tEnter username : ";
    getline(cin, username);
    bool isPresent = false;
    for (int i = 0; i < admins.size(); i++){
        if(admins[i].username == username){
            cout << "\n\tEnter new details =>" << endl;
            cout << "\tEnter Name : ";
            getline(cin, admins[i].name);
             cout << "\tEnter User_Name : ";
            getline(cin, admins[i].username);
             cout << "\tEnter Password : ";
            getline(cin, admins[i].password);
            cout << "\n\tUpdated Admin Successfully!\n";
            isPresent = true;
            break;
        }
    }
    if(!isPresent){
        cout << "\n\tAdmin Not Found.\n";
    }
}
void deleteAdmin(){
    cout << "\n=============================================\n";
    cout << "                 Deleating Admin                " << endl;
    cout << "==============================================\n";
    string username;
    cin.ignore();
    cout << "\n\tEnter username : ";
    getline(cin, username);
    bool isPresent = false;
    for (int i = 0; i < admins.size(); i++){
        if(admins[i].username == username){
            admins.erase(admins.begin() + i);
            isPresent = true;
            break;
        }
    }
    if(!isPresent){
        cout << "\n\tAdmin Not Found.\n";
    }
    else{
         cout << "\n\tAdmin deleted Successfully.\n";
    }
}
void searchAdmin(){
    cout << "\n=============================================\n";
    cout << "                Searching Admin                " << endl;
    cout << "==============================================\n";
    string username;
    cin.ignore();
    cout << "\n\tEnter username : ";
    getline(cin, username);
    bool isPresent = false;
    for (int i = 0; i < admins.size(); i++){
        if(admins[i].username == username){
            cout << "\n\t\tAdmin Found.\n";
            cout << "------------------------------------------\n";
            cout << "\tName : " << admins[i].name << endl;
            cout << "\tUserName : " << admins[i].username << endl;
            cout << "\tPassword : " << admins[i].password << endl;
            cout << "__________________________________________\n";
            isPresent = true;
        }
    }
    if(!isPresent){
        cout << "\n\tAdmin Not Found.\n";
    }
}
void viewAdmins(){
    cout << "\n=============================================\n";
    cout << "                All Admins                " << endl;
    cout << "==============================================\n";
    for (int i = 0; i < admins.size(); i++){
        cout << "\t" << i + 1 << " ) Admin Info =>" << endl;
        cout << "---------------------------------------------" << endl;
        cout << "\t Name     : " << admins[i].name << endl;
        cout << "\t UserName : " << admins[i].username << endl;
        cout << "\t Password : " << admins[i].password << endl;
        cout << "==============================================\n"; 
    }
    cout << "\t\tAll Admin Printed.\n" << endl;
}

void addBook(){
    cout << "\n=============================================\n";
    cout << "                Adding Book                " << endl;
    cout << "==============================================\n";
    Book b;
    cin.ignore();
    cout << "\tEnter Name : ";
    getline(cin, b.title);
    cout<<"\tEnter ISBN : ";
    getline(cin, b.ISBN);
    cout << "\tEnter Author : ";
    getline(cin, b.author);
    cout << "\tEnter Publish Date : ";
    getline(cin, b.publish_date);
    cout << "\tEnter Pages : ";
    getline(cin, b.pages);
    available_books.push_back(b);
    cout << "\n\tBook Added Successfully!\n";
}


void updateBook(){
    cout << "\n=============================================\n";
    cout << "                Updating Book                " << endl;
    cout << "==============================================\n";
    string isbn;
    cin.ignore();
    cout << "\n\tEnter ISBN | Title : ";
    getline(cin, isbn);
    Book u;
    bool updated = false;
    for(int i=0; i<available_books.size(); i++){
        if(available_books[i].ISBN == isbn || available_books[i].title == isbn){
            cout << "\n\tEnter new Info =>\n";
            cout << "\tEnter Title : ";
            getline(cin, u.title);
            cout << "\tEnter ISBN : ";
            getline(cin, u.ISBN);
            cout << "\tEnter Author : ";
            getline(cin, u.author);
            cout << "\tEnter Pages : ";
            getline(cin, u.pages);
            cout<<"\tEnter Publish Date : ";
            getline(cin, u.publish_date);
            available_books[i] = u;
            updated = true;
            break;
        }
    }
    if(updated){
        cout << "\n\tBook Updated Successfully !\n";
    }
    else{
        cout << "\n\tBook not Found.\n";
    }
}
void deleteBook(){
    cout << "\n=============================================\n";
    cout << "                Deleting Book                " << endl;
    cout << "==============================================\n"; 
    string isbn;
    cin.ignore();
    cout << "\n\tEnter ISBN | Title : ";
    getline(cin, isbn);  
    bool deleted = false;
    for(int i=0; i<available_books.size(); i++){
        if(available_books[i].ISBN == isbn || available_books[i].title == isbn){
            available_books.erase(available_books.begin() + i);
            deleted = true;
            break; 
        }
    }
    if(deleted){
        cout << "\n\tBook Deleted Successfully !\n";
    }
    else{
        cout << "\n\tBook not Found.\n";
    }
}
void searchBook(){
    cout << "\n=============================================\n";
    cout << "                Searching Book                " << endl;
    cout << "==============================================\n";
    string isbn;
    cin.ignore();
    cout << "\n\tEnter ISBN | Title : ";
    getline(cin, isbn);
    bool present = false;
    for(int i=0; i<available_books.size(); i++){
        if(available_books[i].ISBN == isbn || available_books[i].title == isbn){
            cout << "\n\t\tBook Found.\n";
            cout << "------------------------------------------\n";
            cout << "\tTitle        : " << available_books[i].title << endl;
            cout << "\tAuthor       : " << available_books[i].author << endl;
            cout << "\tPages        : " << available_books[i].pages << endl;
            cout << "\tISBN         : " << available_books[i].ISBN << endl;
            cout << "\tPublish Date : " << available_books[i].publish_date << endl;
            cout << "__________________________________________\n"; 
            present = true;           
        }
    }
    if(!present){
        cout << "\n\tBook Not Found.\n";
    }
}
void viewAllBooks(){
    int idx=0;
    cout << "\n=============================================\n";
    cout << "                All Books                " << endl;
    cout << "==============================================\n"; 
    for(int i=0; i<available_books.size(); i++){
        cout << "\t" << i + 1 << " ) Book Info =>" << endl;
        cout << "---------------------------------------------" << endl;
        cout << "\tTitle        : " << available_books[i].title << endl;
        cout << "\tAuthor       : " << available_books[i].author << endl;
        cout << "\tPages        : " << available_books[i].pages << endl;           
        cout << "\tISBN         : " << available_books[i].ISBN << endl;
        cout << "\tPublish Date : " << available_books[i].publish_date << endl;
        cout << "==============================================\n";
        idx++;
    }
    for(int j=0; j<issued_books.size(); j++){
        cout << "\t" << idx + 1 << " ) Book Info =>" << endl;
        cout << "---------------------------------------------" << endl;
        cout << "\tTitle        : " << issued_books[j].title << endl;
        cout << "\tAuthor       : " << issued_books[j].author << endl;
        cout << "\tPages        : " << issued_books[j].pages << endl;           
        cout << "\tISBN         : " << issued_books[j].ISBN << endl;
        cout << "\tPublish Date : " << issued_books[j].publish_date << endl;
        cout << "==============================================\n";        
    }
    cout << "\t\tAll Books Printed.\n" << endl;
}
void viewStudents(){
    cout << "\n=============================================\n";
    cout << "                All Students                " << endl;
    cout << "==============================================\n"; 
    for(int i=0; i<students.size(); i++){
        cout << "\t" << i + 1 << " ) Student Info =>" << endl;
        cout << "---------------------------------------------" << endl;
        cout << "\tFull Name  : " << students[i].name << endl;
        cout << "\tDegree     : " << students[i].degree << endl;
        cout << "\tSemester   : " << students[i].semester << endl;
        cout << "\tArid No    : " << students[i].arid << endl;
        cout << "\tContact No : " << students[i].tel << endl;
        cout << "\tUsername   : " << students[i].username << endl;
        cout << "\tPassword   : " << students[i].password << endl;
        cout << "==============================================\n";        
    }
    cout << "\t\tAll Students Printed.\n" << endl;  
}
void addStudent(){
    cout << "\n=============================================\n";
    cout << "                Adding Student                " << endl;
    cout << "==============================================\n"; 
    Student s;
    cin.ignore();
    cout << "\tEnter Full name : ";
    getline(cin, s.name);
    cout<<"\tEnter Degree : ";
    getline(cin, s.degree);
    cout << "\tEnter Semester : ";
    getline(cin, s.semester);
    cout << "\tEnter Arid No : ";
    getline(cin, s.arid);
    cout << "\tEnter Contact No : ";
    getline(cin, s.tel);
    cout << "\tEnter Username : ";
    getline(cin, s.username);
    cout << "\tEnter Password : ";
    getline(cin, s.password);    

    students.push_back(s);
    cout << "\n\tStudent Added Successfully!\n";
}
void updateStudent(){
    cout << "\n=============================================\n";
    cout << "                Updating Book                " << endl;
    cout << "==============================================\n";
    string Name;
    cin.ignore();
    cout << "\n\tEnter Name | Arid No : ";
    getline(cin, Name);
    Student u;
    bool updated = false;
    for(int i=0; i<students.size(); i++){
        if(students[i].arid == Name || students[i].name == Name){
            cout << "\n\tEnter new Info =>\n";
            cout << "\tEnter Full Name : ";
            getline(cin, u.name);
            cout << "\tEnter Degree : ";
            getline(cin, u.degree);
            cout << "\tEnter Semester : ";
            getline(cin, u.semester);
            cout << "\tEnter Arid No : ";
            getline(cin, u.arid);
            cout<<"\tEnter Contact No : ";
            getline(cin, u.tel);
            cout << "\tEnter Username : ";
            getline(cin, u.username);
            cout << "\tEnter Password : ";
            getline(cin, u.password); 
            students[i] = u;
            updated = true;
            break;
        }           
    }
    if(updated){
        cout << "\n\tStudent Updated Successfully !\n";
    }
    else{
        cout << "\n\tStudent not Found.\n";
    }
}
void removeStudent(){
    cout << "\n=============================================\n";
    cout << "                Removing Student                " << endl;
    cout << "==============================================\n"; 
    string Name;
    cin.ignore();
    cout << "\n\tEnter Name | Arid No : ";
    getline(cin, Name);
    bool deleted = false;
    for(int i=0; i<students.size(); i++){
        if(students[i].arid == Name || students[i].name == Name){
            students.erase(students.begin() + i);
            deleted = true;
            break;           
        }       
    }
    if(deleted){
        cout << "\n\tStudent Deleted Successfully !\n";
    }
    else{
        cout << "\n\tStudent not Found.\n";
    }    
}

void issueBook(){
    cout << "\n=============================================\n";
    cout << "                Issuing Books               " << endl;
    cout << "==============================================\n";
    string isbn_title;
    string aridStudent;
    cin.ignore();
    cout << "\n\tEnter ISBN | Title : ";
    getline(cin, isbn_title);  
    cout<<"\tEnter Student Arid No. : ";
    getline(cin,aridStudent);
    bool issued=false;
     for(int i=0; i<available_books.size(); i++){
        if(available_books[i].ISBN == isbn_title || available_books[i].title == isbn_title){
            Book z = available_books[i];
            z.arid = aridStudent;
            available_books.erase(available_books.begin() + i);
            issued_books.push_back(z); 
            issued = true;
            break; 
        }
    }
    if(issued){
        cout<<"\n\tBook issued successfully\n";
    }
    else{
        cout<<"\n\tBook not found\n";
    }
}
void returnBook(){
    cout << "\n=============================================\n";
    cout << "                Returning Books               " << endl;
    cout << "==============================================\n"; 
     string isbn;
    cin.ignore();
    cout << "\n\tEnter ISBN | Title : ";
    getline(cin, isbn);  
    bool returned=false;
    for(int i=0; i<issued_books.size(); i++){
        if(issued_books[i].ISBN == isbn || issued_books[i].title == isbn){
            issued_books.erase(issued_books.begin() + i);
            available_books.push_back(issued_books[i]);
            returned = true;
            break; 
        }
    }
    if(returned){
        cout<<"\n\tBook returned successfully\n";
    }
    else{
        cout<<"\n\tBook not found\n";
    }
}
void viewIssueBooks(){
    cout << "\n=============================================\n";
    cout << "                All Issued Books               " << endl;
    cout << "==============================================\n"; 
    for(int i=0; i<issued_books.size(); i++){
        cout << "\t" << i + 1 << " ) Books Info =>" << endl;
        cout << "---------------------------------------------" << endl;
        cout << "\tBook Title     : " << issued_books[i].title << endl;
        cout << "\tBook Author    : " << issued_books[i].author << endl;
        cout << "\tBook ISBN      : " << issued_books[i].ISBN << endl;
        cout << "\tBook Pages     : " << issued_books[i].pages << endl;
        cout << "\tPublish Date   : " << issued_books[i].publish_date << endl;
        cout << "==============================================\n";        
    }
    cout << "\t\tAll Issued Books Printed.\n" << endl;  
}

void viewAvailableBooks(){
    cout << "\n=============================================\n";
    cout << "                All Available Books               " << endl;
    cout << "==============================================\n"; 
    for(int i=0; i<available_books.size(); i++){
        cout << "\t" << i + 1 << " ) Books Info =>" << endl;
        cout << "---------------------------------------------" << endl;
        cout << "\tBook Title     : " << available_books[i].title << endl;
        cout << "\tBook Author    : " << available_books[i].author << endl;
        cout << "\tBook ISBN      : " << available_books[i].ISBN << endl;
        cout << "\tBook Pages     : " << available_books[i].pages << endl;
        cout << "\tPublish Date   : " << available_books[i].publish_date << endl;
        cout << "==============================================\n";        
    }
    cout << "\t\tAll Available Books Printed.\n" << endl;  
}
void requestBook(){
    cout << "\n=============================================\n";
    cout << "                Requesting  Books               " << endl;
    cout << "==============================================\n"; 
        string isbn_title;
    string aridStudent;
    cin.ignore();
    cout << "\n\tEnter ISBN | Title : ";
    getline(cin, isbn_title);  
    cout<<"\tEnter Student Arid No. : ";
    getline(cin,aridStudent);
    bool issued=false;
     for(int i=0; i<available_books.size(); i++){
        if(available_books[i].ISBN == isbn_title || available_books[i].title == isbn_title){
            Book z = available_books[i];
            z.arid = aridStudent;
            available_books.erase(available_books.begin() + i);
            issued_books.push_back(z); 
            issued = true;
            break; 
        }
    }
    if(issued){
        cout<<"\n\tBook issued successfully\n";
    }
    else{
        cout<<"\n\tBook not found\n";
    }
}
