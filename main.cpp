
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <limits>
#include <cctype>
#include <cstdio>

using namespace std;

const string BOOK_FILE = "data/books.txt";
const string STUDENT_FILE = "data/students.txt";
const string TRANSACTION_FILE = "data/transactions.txt";

const int LOAN_DAYS = 14;
const int FINE_PER_DAY = 10;

struct Book
{
    string bookId, title, author, category;
    int quantity, available;
};

struct Student
{
    string studentId, name, department, semester, phone;
};

struct Transaction
{
    string transactionId, bookId, studentId;
    string issueDate, status, returnDate;
    int fine;
};

// ================= GENERAL FUNCTIONS =================

void clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool validText(string value)
{
    return !value.empty() &&
           value.find('|') == string::npos;
}

bool isNumber(string value)
{
    if (value.empty())
        return false;

    for (size_t i = 0; i < value.length(); i++)
    {
        if (!isdigit(value[i]))
            return false;
    }

    return true;
}

int getNumber(string message)
{
    int number;

    while (true)
    {
        cout << message;

        if (cin >> number)
        {
            clearInput();
            return number;
        }

        cout << "\nInvalid input! Enter a number.\n";
        clearInput();
    }
}

string getText(string message)
{
    string value;

    cout << message;
    getline(cin, value);

    return value;
}

// ================= DATE FUNCTIONS =================

bool isLeapYear(int year)
{
    return (year % 400 == 0 ||
           (year % 4 == 0 && year % 100 != 0));
}

bool isValidDate(string date)
{
    if (date.length() != 10 ||
        date[2] != '-' || date[5] != '-')
        return false;

    for (int i = 0; i < 10; i++)
    {
        if (i == 2 || i == 5)
            continue;

        if (!isdigit(date[i]))
            return false;
    }

    int day = (date[0] - '0') * 10 +
              (date[1] - '0');

    int month = (date[3] - '0') * 10 +
                (date[4] - '0');

    int year = (date[6] - '0') * 1000 +
               (date[7] - '0') * 100 +
               (date[8] - '0') * 10 +
               (date[9] - '0');

    if (year < 1900 || month < 1 || month > 12)
        return false;

    int daysInMonth[] =
    {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    if (isLeapYear(year))
        daysInMonth[1] = 29;

    return day >= 1 && day <= daysInMonth[month - 1];
}

long dateToSerial(string date)
{
    int day = (date[0] - '0') * 10 +
              (date[1] - '0');

    int month = (date[3] - '0') * 10 +
                (date[4] - '0');

    int year = (date[6] - '0') * 1000 +
               (date[7] - '0') * 100 +
               (date[8] - '0') * 10 +
               (date[9] - '0');

    long total = 0;

    for (int y = 1; y < year; y++)
    {
        total += isLeapYear(y) ? 366 : 365;
    }

    int daysInMonth[] =
    {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    if (isLeapYear(year))
        daysInMonth[1] = 29;

    for (int m = 0; m < month - 1; m++)
        total += daysInMonth[m];

    total += day;

    return total;
}

string readValidDate(string message)
{
    string date;

    while (true)
    {
        date = getText(message);

        if (isValidDate(date))
            return date;

        cout << "Invalid date! Use DD-MM-YYYY format.\n";
    }
}

// ================= BOOK FILE FUNCTIONS =================

vector<Book> loadBooks()
{
    vector<Book> books;
    ifstream fin(BOOK_FILE.c_str());

    Book b;

    while (getline(fin, b.bookId, '|'))
    {
        string quantity, available;

        if (!getline(fin, b.title, '|')) break;
        if (!getline(fin, b.author, '|')) break;
        if (!getline(fin, b.category, '|')) break;
        if (!getline(fin, quantity, '|')) break;
        if (!getline(fin, available)) break;

        stringstream q(quantity), a(available);

        if (!(q >> b.quantity) || !(a >> b.available))
            continue;

        books.push_back(b);
    }

    fin.close();
    return books;
}

bool saveBooks(vector<Book> books)
{
    ofstream fout(BOOK_FILE.c_str());

    if (!fout)
        return false;

    for (size_t i = 0; i < books.size(); i++)
    {
        fout << books[i].bookId << "|"
             << books[i].title << "|"
             << books[i].author << "|"
             << books[i].category << "|"
             << books[i].quantity << "|"
             << books[i].available << "\n";
    }

    fout.close();
    return true;
}

int findBook(vector<Book> books, string id)
{
    for (size_t i = 0; i < books.size(); i++)
    {
        if (books[i].bookId == id)
            return (int)i;
    }

    return -1;
}

// ================= STUDENT FILE FUNCTIONS =================

vector<Student> loadStudents()
{
    vector<Student> students;
    ifstream fin(STUDENT_FILE.c_str());

    Student s;

    while (getline(fin, s.studentId, '|'))
    {
        if (!getline(fin, s.name, '|')) break;
        if (!getline(fin, s.department, '|')) break;
        if (!getline(fin, s.semester, '|')) break;
        if (!getline(fin, s.phone)) break;

        students.push_back(s);
    }

    fin.close();
    return students;
}

bool saveStudents(vector<Student> students)
{
    ofstream fout(STUDENT_FILE.c_str());

    if (!fout)
        return false;

    for (size_t i = 0; i < students.size(); i++)
    {
        fout << students[i].studentId << "|"
             << students[i].name << "|"
             << students[i].department << "|"
             << students[i].semester << "|"
             << students[i].phone << "\n";
    }

    fout.close();
    return true;
}

int findStudent(vector<Student> students, string id)
{
    for (size_t i = 0; i < students.size(); i++)
    {
        if (students[i].studentId == id)
            return (int)i;
    }

    return -1;
}

// ================= TRANSACTION FUNCTIONS =================

vector<Transaction> loadTransactions()
{
    vector<Transaction> transactions;
    ifstream fin(TRANSACTION_FILE.c_str());

    Transaction t;

    while (getline(fin, t.transactionId, '|'))
    {
        string fine;

        if (!getline(fin, t.bookId, '|')) break;
        if (!getline(fin, t.studentId, '|')) break;
        if (!getline(fin, t.issueDate, '|')) break;
        if (!getline(fin, t.status, '|')) break;
        if (!getline(fin, t.returnDate, '|')) break;
        if (!getline(fin, fine)) break;

        stringstream ss(fine);

        if (!(ss >> t.fine))
            t.fine = 0;

        transactions.push_back(t);
    }

    fin.close();
    return transactions;
}

bool saveTransactions(vector<Transaction> transactions)
{
    ofstream fout(TRANSACTION_FILE.c_str());

    if (!fout)
        return false;

    for (size_t i = 0; i < transactions.size(); i++)
    {
        fout << transactions[i].transactionId << "|"
             << transactions[i].bookId << "|"
             << transactions[i].studentId << "|"
             << transactions[i].issueDate << "|"
             << transactions[i].status << "|"
             << transactions[i].returnDate << "|"
             << transactions[i].fine << "\n";
    }

    fout.close();
    return true;
}

string generateTransactionId(vector<Transaction> transactions)
{
    int highest = 0;

    for (size_t i = 0; i < transactions.size(); i++)
    {
        string id = transactions[i].transactionId;

        if (id.length() > 1 && id[0] == 'T')
        {
            string number = id.substr(1);

            if (isNumber(number))
            {
                int n = atoi(number.c_str());

                if (n > highest)
                    highest = n;
            }
        }
    }

    stringstream ss;
    ss << "T" << highest + 1;

    return ss.str();
}

// ================= BOOK MANAGEMENT =================

void addBook()
{
    cout << "\n========== ADD NEW BOOK ==========\n";

    vector<Book> books = loadBooks();
    Book b;

    b.bookId = getText("Enter Book ID: ");

    if (!validText(b.bookId))
    {
        cout << "\nInvalid Book ID!\n";
        return;
    }

    if (findBook(books, b.bookId) != -1)
    {
        cout << "\nThis Book ID already exists!\n";
        return;
    }

    b.title = getText("Enter Book Title: ");
    b.author = getText("Enter Author Name: ");
    b.category = getText("Enter Book Category: ");

    if (!validText(b.title) ||
        !validText(b.author) ||
        !validText(b.category))
    {
        cout << "\nFields cannot be empty or contain | character!\n";
        return;
    }

    b.quantity = getNumber("Enter Total Quantity: ");

    if (b.quantity <= 0)
    {
        cout << "\nQuantity must be greater than zero!\n";
        return;
    }

    b.available = b.quantity;
    books.push_back(b);

    if (saveBooks(books))
        cout << "\nBook added successfully!\n";
    else
        cout << "\nError saving book file!\n";
}

void viewBooks()
{
    vector<Book> books = loadBooks();

    cout << "\n================ LIBRARY BOOK RECORDS ================\n";

    if (books.empty())
    {
        cout << "\nNo books found!\n";
        return;
    }

    cout << left
         << setw(12) << "Book ID"
         << setw(25) << "Title"
         << setw(20) << "Author"
         << setw(18) << "Category"
         << setw(12) << "Quantity"
         << "Available\n";

    cout << string(100, '-') << "\n";

    for (size_t i = 0; i < books.size(); i++)
    {
        cout << left
             << setw(12) << books[i].bookId
             << setw(25) << books[i].title
             << setw(20) << books[i].author
             << setw(18) << books[i].category
             << setw(12) << books[i].quantity
             << books[i].available << "\n";
    }
}

void searchBook()
{
    vector<Book> books = loadBooks();

    string id = getText("\nEnter Book ID to search: ");

    int index = findBook(books, id);

    if (index == -1)
    {
        cout << "\nBook not found!\n";
        return;
    }

    Book b = books[index];

    cout << "\n========== BOOK FOUND ==========\n";
    cout << "Book ID: " << b.bookId << "\n";
    cout << "Title: " << b.title << "\n";
    cout << "Author: " << b.author << "\n";
    cout << "Category: " << b.category << "\n";
    cout << "Total Quantity: " << b.quantity << "\n";
    cout << "Available Copies: " << b.available << "\n";
}

void updateBook()
{
    vector<Book> books = loadBooks();

    string id = getText("\nEnter Book ID to update: ");

    int index = findBook(books, id);

    if (index == -1)
    {
        cout << "\nBook not found!\n";
        return;
    }

    Book &b = books[index];

    cout << "\nCurrent Book Details:\n";
    cout << "Title: " << b.title << "\n";
    cout << "Author: " << b.author << "\n";
    cout << "Category: " << b.category << "\n";
    cout << "Quantity: " << b.quantity << "\n";

    string value;

    value = getText("\nEnter New Title: ");
    if (!validText(value)) return;
    b.title = value;

    value = getText("Enter New Author: ");
    if (!validText(value)) return;
    b.author = value;

    value = getText("Enter New Category: ");
    if (!validText(value)) return;
    b.category = value;

    int newQuantity = getNumber("Enter New Total Quantity: ");

    int issued = b.quantity - b.available;

    if (newQuantity <= 0 || newQuantity < issued)
    {
        cout << "\nInvalid quantity! It cannot be less than issued copies.\n";
        return;
    }

    b.quantity = newQuantity;
    b.available = newQuantity - issued;

    if (saveBooks(books))
        cout << "\nBook updated successfully!\n";
    else
        cout << "\nError updating book file!\n";
}

void deleteBook()
{
    vector<Book> books = loadBooks();

    string id = getText("\nEnter Book ID to delete: ");

    int index = findBook(books, id);

    if (index == -1)
    {
        cout << "\nBook not found!\n";
        return;
    }

    vector<Transaction> transactions = loadTransactions();

    for (size_t i = 0; i < transactions.size(); i++)
    {
        if (transactions[i].bookId == id &&
            transactions[i].status == "ISSUED")
        {
            cout << "\nCannot delete! This book has an active issue record.\n";
            return;
        }
    }

    cout << "Are you sure you want to delete this book? (y/n): ";

    string confirm;
    getline(cin, confirm);

    if (confirm != "y" && confirm != "Y")
    {
        cout << "\nDelete operation cancelled!\n";
        return;
    }

    books.erase(books.begin() + index);

    if (saveBooks(books))
        cout << "\nBook deleted successfully!\n";
    else
        cout << "\nError deleting book!\n";
}

void bookManagement()
{
    int choice;

    do
    {
        cout << "\n========== BOOK MANAGEMENT ==========\n";
        cout << "1. Add New Book\n";
        cout << "2. View All Books\n";
        cout << "3. Search Book\n";
        cout << "4. Update Book\n";
        cout << "5. Delete Book\n";
        cout << "6. Back to Main Menu\n";

        choice = getNumber("\nEnter your choice: ");

        switch (choice)
        {
            case 1: addBook(); break;
            case 2: viewBooks(); break;
            case 3: searchBook(); break;
            case 4: updateBook(); break;
            case 5: deleteBook(); break;
            case 6: cout << "\nReturning to Main Menu...\n"; break;
            default: cout << "\nInvalid choice!\n";
        }

    } while (choice != 6);
}

// ================= STUDENT MANAGEMENT =================

void registerStudent()
{
    cout << "\n========== REGISTER NEW STUDENT ==========\n";

    vector<Student> students = loadStudents();
    Student s;

    s.studentId = getText("Enter Student ID: ");

    if (!validText(s.studentId))
    {
        cout << "\nInvalid Student ID!\n";
        return;
    }

    if (findStudent(students, s.studentId) != -1)
    {
        cout << "\nThis Student ID already exists!\n";
        return;
    }

    s.name = getText("Enter Student Name: ");
    s.department = getText("Enter Department: ");
    s.semester = getText("Enter Semester: ");
    s.phone = getText("Enter Phone Number: ");

    if (!validText(s.name) ||
        !validText(s.department) ||
        !validText(s.semester) ||
        !validText(s.phone))
    {
        cout << "\nFields cannot be empty or contain | character!\n";
        return;
    }

    students.push_back(s);

    if (saveStudents(students))
        cout << "\nStudent registered successfully!\n";
    else
        cout << "\nError saving student file!\n";
}

void viewStudents()
{
    vector<Student> students = loadStudents();

    cout << "\n================ STUDENT RECORDS ================\n";

    if (students.empty())
    {
        cout << "\nNo students found!\n";
        return;
    }

    cout << left
         << setw(15) << "Student ID"
         << setw(22) << "Name"
         << setw(25) << "Department"
         << setw(15) << "Semester"
         << "Phone\n";

    cout << string(90, '-') << "\n";

    for (size_t i = 0; i < students.size(); i++)
    {
        cout << left
             << setw(15) << students[i].studentId
             << setw(22) << students[i].name
             << setw(25) << students[i].department
             << setw(15) << students[i].semester
             << students[i].phone << "\n";
    }
}

void searchStudent()
{
    vector<Student> students = loadStudents();

    string id = getText("\nEnter Student ID to search: ");

    int index = findStudent(students, id);

    if (index == -1)
    {
        cout << "\nStudent not found!\n";
        return;
    }

    Student s = students[index];

    cout << "\n========== STUDENT FOUND ==========\n";
    cout << "Student ID: " << s.studentId << "\n";
    cout << "Name: " << s.name << "\n";
    cout << "Department: " << s.department << "\n";
    cout << "Semester: " << s.semester << "\n";
    cout << "Phone: " << s.phone << "\n";
}

void updateStudent()
{
    vector<Student> students = loadStudents();

    string id = getText("\nEnter Student ID to update: ");

    int index = findStudent(students, id);

    if (index == -1)
    {
        cout << "\nStudent not found!\n";
        return;
    }

    Student &s = students[index];

    cout << "\nEnter updated student information:\n";

    string value;

    value = getText("Enter New Name: ");
    if (!validText(value)) return;
    s.name = value;

    value = getText("Enter New Department: ");
    if (!validText(value)) return;
    s.department = value;

    value = getText("Enter New Semester: ");
    if (!validText(value)) return;
    s.semester = value;

    value = getText("Enter New Phone: ");
    if (!validText(value)) return;
    s.phone = value;

    if (saveStudents(students))
        cout << "\nStudent updated successfully!\n";
    else
        cout << "\nError updating student file!\n";
}

void deleteStudent()
{
    vector<Student> students = loadStudents();

    string id = getText("\nEnter Student ID to delete: ");

    int index = findStudent(students, id);

    if (index == -1)
    {
        cout << "\nStudent not found!\n";
        return;
    }

    vector<Transaction> transactions = loadTransactions();

    for (size_t i = 0; i < transactions.size(); i++)
    {
        if (transactions[i].studentId == id &&
            transactions[i].status == "ISSUED")
        {
            cout << "\nCannot delete! Student has an active issued book.\n";
            return;
        }
    }

    cout << "Are you sure you want to delete this student? (y/n): ";

    string confirm;
    getline(cin, confirm);

    if (confirm != "y" && confirm != "Y")
    {
        cout << "\nDelete operation cancelled!\n";
        return;
    }

    students.erase(students.begin() + index);

    if (saveStudents(students))
        cout << "\nStudent deleted successfully!\n";
    else
        cout << "\nError deleting student!\n";
}

void studentManagement()
{
    int choice;

    do
    {
        cout << "\n========== STUDENT MANAGEMENT ==========\n";
        cout << "1. Register New Student\n";
        cout << "2. View All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Back to Main Menu\n";

        choice = getNumber("\nEnter your choice: ");

        switch (choice)
        {
            case 1: registerStudent(); break;
            case 2: viewStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: cout << "\nReturning to Main Menu...\n"; break;
            default: cout << "\nInvalid choice!\n";
        }

    } while (choice != 6);
}

// ================= ISSUE BOOK =================

void issueBook()
{
    cout << "\n========== ISSUE BOOK ==========\n";

    vector<Book> books = loadBooks();
    vector<Student> students = loadStudents();
    vector<Transaction> transactions = loadTransactions();

    string bookId = getText("Enter Book ID: ");
    int bookIndex = findBook(books, bookId);

    if (bookIndex == -1)
    {
        cout << "\nBook not found!\n";
        return;
    }

    string studentId = getText("Enter Student ID: ");
    int studentIndex = findStudent(students, studentId);

    if (studentIndex == -1)
    {
        cout << "\nStudent not found!\n";
        return;
    }

    if (books[bookIndex].available <= 0)
    {
        cout << "\nNo copies available for issue!\n";
        return;
    }

    for (size_t i = 0; i < transactions.size(); i++)
    {
        if (transactions[i].bookId == bookId &&
            transactions[i].studentId == studentId &&
            transactions[i].status == "ISSUED")
        {
            cout << "\nThis student already has this book issued!\n";
            return;
        }
    }

    string issueDate = readValidDate("Enter Issue Date (DD-MM-YYYY): ");

    Transaction t;

    t.transactionId = generateTransactionId(transactions);
    t.bookId = bookId;
    t.studentId = studentId;
    t.issueDate = issueDate;
    t.status = "ISSUED";
    t.returnDate = "NOT_RETURNED";
    t.fine = 0;

    transactions.push_back(t);
    books[bookIndex].available--;

    if (!saveBooks(books))
    {
        cout << "\nError updating book availability!\n";
        return;
    }

    if (!saveTransactions(transactions))
    {
        books[bookIndex].available++;
        saveBooks(books);

        cout << "\nError saving transaction!\n";
        return;
    }

    cout << "\n========== BOOK ISSUED SUCCESSFULLY ==========\n";
    cout << "Transaction ID: " << t.transactionId << "\n";
    cout << "Book: " << books[bookIndex].title << "\n";
    cout << "Student: " << students[studentIndex].name << "\n";
    cout << "Issue Date: " << issueDate << "\n";
    cout << "Available Copies: " << books[bookIndex].available << "\n";
    cout << "Return Period: " << LOAN_DAYS << " days\n";
}

// ================= RETURN BOOK =================

void returnBook()
{
    cout << "\n========== RETURN BOOK ==========\n";

    vector<Transaction> transactions = loadTransactions();
    vector<Book> books = loadBooks();

    string transactionId = getText("Enter Transaction ID: ");

    int transactionIndex = -1;

    for (size_t i = 0; i < transactions.size(); i++)
    {
        if (transactions[i].transactionId == transactionId)
        {
            transactionIndex = (int)i;
            break;
        }
    }

    if (transactionIndex == -1)
    {
        cout << "\nTransaction not found!\n";
        return;
    }

    Transaction &t = transactions[transactionIndex];

    if (t.status != "ISSUED")
    {
        cout << "\nThis book has already been returned!\n";
        return;
    }

    int bookIndex = findBook(books, t.bookId);

    if (bookIndex == -1)
    {
        cout << "\nBook record not found! Cannot complete return.\n";
        return;
    }

    string returnDate = readValidDate("Enter Return Date (DD-MM-YYYY): ");

    long issueSerial = dateToSerial(t.issueDate);
    long returnSerial = dateToSerial(returnDate);

    if (returnSerial < issueSerial)
    {
        cout << "\nReturn date cannot be earlier than issue date!\n";
        return;
    }

    long totalDays = returnSerial - issueSerial;
    long overdueDays = totalDays - LOAN_DAYS;

    if (overdueDays < 0)
        overdueDays = 0;

    int fine = (int)(overdueDays * FINE_PER_DAY);

    t.status = "RETURNED";
    t.returnDate = returnDate;
    t.fine = fine;

    books[bookIndex].available++;

    if (!saveBooks(books))
    {
        cout << "\nError updating book availability!\n";
        return;
    }

    if (!saveTransactions(transactions))
    {
        books[bookIndex].available--;
        saveBooks(books);

        cout << "\nError saving return transaction!\n";
        return;
    }

    cout << "\n========== BOOK RETURNED SUCCESSFULLY ==========\n";
    cout << "Transaction ID: " << t.transactionId << "\n";
    cout << "Book ID: " << t.bookId << "\n";
    cout << "Student ID: " << t.studentId << "\n";
    cout << "Issue Date: " << t.issueDate << "\n";
    cout << "Return Date: " << t.returnDate << "\n";
    cout << "Total Days: " << totalDays << "\n";
    cout << "Allowed Days: " << LOAN_DAYS << "\n";
    cout << "Overdue Days: " << overdueDays << "\n";
    cout << "Fine: Rs. " << fine << "\n";
    cout << "Available Copies Now: " << books[bookIndex].available << "\n";
}

// ================= REPORTS =================

void reportBooks()
{
    vector<Book> books = loadBooks();

    int totalBooks = 0;
    int totalAvailable = 0;
    int totalIssued = 0;

    for (size_t i = 0; i < books.size(); i++)
    {
        totalBooks += books[i].quantity;
        totalAvailable += books[i].available;
        totalIssued += books[i].quantity - books[i].available;
    }

    cout << "\n========== BOOK INVENTORY REPORT ==========\n";
    cout << "Different Book Titles: " << books.size() << "\n";
    cout << "Total Book Copies: " << totalBooks << "\n";
    cout << "Available Copies: " << totalAvailable << "\n";
    cout << "Currently Issued Copies: " << totalIssued << "\n";
}

void reportStudents()
{
    vector<Student> students = loadStudents();

    cout << "\n========== STUDENT REPORT ==========\n";
    cout << "Total Registered Students: " << students.size() << "\n";
}

void reportTransactions()
{
    vector<Transaction> transactions = loadTransactions();

    int issued = 0;
    int returned = 0;
    int totalFine = 0;

    cout << "\n========== TRANSACTION REPORT ==========\n";

    if (transactions.empty())
    {
        cout << "\nNo transactions found!\n";
        return;
    }

    cout << left
         << setw(12) << "Trans. ID"
         << setw(12) << "Book ID"
         << setw(15) << "Student ID"
         << setw(14) << "Issue Date"
         << setw(14) << "Status"
         << setw(14) << "Return Date"
         << "Fine\n";

    cout << string(95, '-') << "\n";

    for (size_t i = 0; i < transactions.size(); i++)
    {
        Transaction t = transactions[i];

        cout << left
             << setw(12) << t.transactionId
             << setw(12) << t.bookId
             << setw(15) << t.studentId
             << setw(14) << t.issueDate
             << setw(14) << t.status
             << setw(14) << t.returnDate
             << "Rs. " << t.fine << "\n";

        if (t.status == "ISSUED")
            issued++;

        if (t.status == "RETURNED")
            returned++;

        totalFine += t.fine;
    }

    cout << "\nTotal Transactions: " << transactions.size() << "\n";
    cout << "Currently Issued: " << issued << "\n";
    cout << "Returned Books: " << returned << "\n";
    cout << "Total Fine Collected/Recorded: Rs. " << totalFine << "\n";
}

void reports()
{
    int choice;

    do
    {
        cout << "\n========== LIBRARY REPORTS ==========\n";
        cout << "1. Book Inventory Report\n";
        cout << "2. Student Report\n";
        cout << "3. Issue and Return Report\n";
        cout << "4. Back to Main Menu\n";

        choice = getNumber("\nEnter your choice: ");

        switch (choice)
        {
            case 1: reportBooks(); break;
            case 2: reportStudents(); break;
            case 3: reportTransactions(); break;
            case 4: cout << "\nReturning to Main Menu...\n"; break;
            default: cout << "\nInvalid choice!\n";
        }

    } while (choice != 4);
}

// ================= MAIN MENU =================

int main()
{
    int choice;

    do
    {
        cout << "\n============================================\n";
        cout << "          LIBRARY MANAGEMENT SYSTEM\n";
        cout << "============================================\n";

        cout << "1. Book Management\n";
        cout << "2. Student Management\n";
        cout << "3. Issue Book\n";
        cout << "4. Return Book\n";
        cout << "5. Reports\n";
        cout << "6. Exit\n";

        choice = getNumber("\nEnter your choice: ");

        switch (choice)
        {
            case 1:
                bookManagement();
                break;

            case 2:
                studentManagement();
                break;

            case 3:
                issueBook();
                break;

            case 4:
                returnBook();
                break;

            case 5:
                reports();
                break;

            case 6:
                cout << "\nThank you for using Library Management System!\n";
                cout << "Have a nice day!\n";
                break;

            default:
                cout << "\nInvalid choice! Enter 1 to 6.\n";
        }

    } while (choice != 6);

    return 0;
}
