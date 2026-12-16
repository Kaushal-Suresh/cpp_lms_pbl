#include<bits/stdc++.h>
typedef long long ll;
using namespace std;

class Book {
    public:
        string title, author, isbn, publisher, category;
        int edition, publishYear;
        Book(string tit, string auth, string isb, string pub, string cat, int ed, int py) {
            title = tit;
            author = auth;
            isbn = isb;
            publisher = pub;
            category = cat;
            edition = ed;
            publishYear = py;
        }
};

class BookCopy {
    public:
        string copyId, isbn, status;
        BookCopy(string cId, string isb, string st) {
            copyId = cId;
            isbn = isb;
            status = st;
        }
};

class User {
    public:
        string id, name, password, role;
        bool valid;
        User (string uId, string nam, string pwd, string rol, bool val) {
            id = uId;
            name = nam;
            password = pwd;
            role = rol;
            valid = val;
        }
        virtual int maxBooks() = 0;
        virtual int loanDays() = 0;
        virtual ~User() {}
};
class Student: public User {
    public:
        Student(string uId, string nam, string pwd, bool val = true): User(uId, nam, pwd, "student", val) {}
        int maxBooks() {
            return 3;
        }
        int loanDays() {
            return 14;
        }
};
class Faculty: public User {
    public:
        Faculty(string uId, string nam, string pwd, bool val = true): User(uId, nam, pwd, "faculty", val) {}
        int maxBooks() {
            return 5;
        }
        int loanDays() {
            return 28;
        }
};
class Admin: public User {
    public:
        Admin(string uId, string nam, string pwd, bool val = true): User(uId, nam, pwd, "admin", val) {}
        int maxBooks() {
            return 0;
        }
        int loanDays() {
            return 0;
        }
};


class Transaction {
    public:
        string tId, copyId, userId;
        time_t issueDate, dueDate, returnDate;
        double fine;
        bool paid;
        Transaction(string tid, string cid, string uid, time_t issue, time_t due) {
            tId = tid;
            copyId = cid;
            userId = uid;
            issueDate = issue;
            dueDate = due;
            returnDate = 0;
            fine = 0;
            paid = false;
        }
};

class Library {
    public:
        vector<User*> users;
        vector<Book> books;
        vector<BookCopy> copies;
        vector<Transaction> transactions;
        User* currUser = 0;

        void regist();
        void login();
        void profile();
        void addBook();
        void editBook();
        void deleteBook();
        void searchBook();
        void issueBook();
        void returnBook();
        void renewBook();
        void fines();
        void report();
};

void Library::addBook() {
    if (currUser == nullptr) {
        cout << "Please Login First.\n";
        return;
    }
    if (currUser->role != "admin" && currUser->role != "faculty") {
        cout << "Only faculty/admin can add books.\n";
        return;
    }

    string isbn;
    cout << "Enter ISBN: ";
    cin >> ws;
    getline(cin, isbn);

    bool exists = false;
    for (auto &b : books) {
        if (b.isbn == isbn) {
            exists = true;
            break;
        }
    }

    if (!exists) {
        string title, author, publisher, category;
        int edition, year;

        cout << "Title: ";        getline(cin, title);
        cout << "Author: ";       getline(cin, author);
        cout << "Publisher: ";    getline(cin, publisher);
        cout << "Category: ";     getline(cin, category);
        cout << "Edition: ";      cin >> edition;
        cout << "Publish Year: "; cin >> year;

        if (cin.fail() || edition <= 0 || year <= 0) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Book not added.\n";
            return;
        }

        books.push_back(Book(title, author, isbn, publisher, category, edition, year));
        cout << "New book added.\n";
    } else {
        cout << "Book already exists. Adding more copies.\n";
    }

    int n;
    cout << "How many copies to add? ";
    cin >> n;
    if (cin.fail() || n <= 0) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid number of copies.\n";
        return;
    }

    int existing = 0;
    for (auto &c : copies) {
        if (c.isbn == isbn) existing++;
    }

    for (int i = 1; i <= n; i++) {
        string copyId = isbn + "-" + to_string(existing + i);
        copies.push_back(BookCopy(copyId, isbn, "available"));
    }
    cout << n << " copy/copies added. Total copies of this book: " << existing + n << "\n";
}

void Library::editBook() {
    if (currUser == nullptr) {
        cout << "Please Login First.\n";
        return;
    }
    if (currUser->role != "admin" && currUser->role != "faculty") {
        cout << "Only faculty/admin can edit books.\n";
        return;
    }

    string isbn;
    cout << "Enter ISBN of the book to edit: ";
    cin >> ws;
    getline(cin, isbn);

    Book* book = nullptr;
    for (auto &b : books) {
        if (b.isbn == isbn) {
            book = &b;
            break;
        }
    }
    if (book == nullptr) {
        cout << "No book found with ISBN " << isbn << ".\n";
        return;
    }

    cout << "\nCurrent details:\n";
    cout << "Title:     " << book->title << "\n";
    cout << "Author:    " << book->author << "\n";
    cout << "Publisher: " << book->publisher << "\n";
    cout << "Category:  " << book->category << "\n";
    cout << "Edition:   " << book->edition << "\n";
    cout << "Year:      " << book->publishYear << "\n";
    cout << "\nPress Enter to keep a field unchanged.\n\n";

    string input;
    cout << "New title: ";
    getline(cin, input);
    if (!input.empty()) book->title = input;

    cout << "New author: ";
    getline(cin, input);
    if (!input.empty()) book->author = input;

    cout << "New publisher: ";
    getline(cin, input);
    if (!input.empty()) book->publisher = input;

    cout << "New category: ";
    getline(cin, input);
    if (!input.empty()) book->category = input;

    cout << "New edition: ";
    getline(cin, input);
    if (!input.empty()) {
        try {
            int ed = stoi(input);
            if (ed > 0) book->edition = ed;
            else cout << "Edition must be positive. Kept old value.\n";
        } catch (...) {
            cout << "Invalid edition. Kept old value.\n";
        }
    }

    cout << "New publish year: ";
    getline(cin, input);
    if (!input.empty()) {
        try {
            int yr = stoi(input);
            if (yr > 0) book->publishYear = yr;
            else cout << "Year must be positive. Kept old value.\n";
        } catch (...) {
            cout << "Invalid year. Kept old value.\n";
        }
    }

    cout << "\nBook updated successfully.\n";
}

void Library::deleteBook() {
    if (currUser == nullptr) {
        cout << "Please login first.\n";
        return;
    }
    if (currUser->role != "admin" && currUser->role != "faculty") {
        cout << "Only faculty/admin can delete books.\n";
        return;
    }

    string isbn;
    cout << "Enter ISBN of the book to delete: ";
    cin >> ws;
    getline(cin, isbn);

    auto bookIt = books.end();
    for (auto it = books.begin(); it != books.end(); ++it) {
        if (it->isbn == isbn) {
            bookIt = it;
            break;
        }
    }
    if (bookIt == books.end()) {
        cout << "No book found with ISBN " << isbn << ".\n";
        return;
    }

    int totalCopies = 0;
    for (auto &c : copies) {
        if (c.isbn == isbn) {
            totalCopies++;
            if (c.status == "issued") {
                cout << "Cannot delete: copy " << c.copyId << " is currently issued.\n";
                return;
            }
        }
    }

    cout << "Delete \"" << bookIt->title << "\" and its " << totalCopies << " copy/copies? (y/n): ";
    char ch;
    cin >> ch;
    if (ch != 'y' && ch != 'Y') {
        cout << "Deletion cancelled.\n";
        return;
    }

    copies.erase(remove_if(copies.begin(), copies.end(), [&](const BookCopy &c) { return c.isbn == isbn; }), copies.end());
    books.erase(bookIt);

    cout << "Book and its copies deleted successfully.\n";
}

static string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return tolower(c); });
    return s;
}

void Library::searchBook() {
    if (currUser == nullptr) {
        cout << "Please login first.\n";
        return;
    }

    cout << "Search by:\n";
    cout << "1) Title\n2) Author\n3) ISBN\n4) Category\n";
    cout << "Choice: ";
    int choice;
    cin >> choice;
    if (cin.fail() || choice < 1 || choice > 4) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid Choice.\n";
        return;
    }

    string keyword;
    cout << "Enter Keyword: ";
    cin >> ws;
    getline(cin, keyword);
    keyword = toLower(keyword);

    if (keyword.empty()) {
        cout << "Keyword cannot be empty.\n";
        return;
    }

    int found = 0;
    for (auto &b : books) {
        string field;
        switch (choice) {
            case 1:
                field = b.title;
                break;
            case 2:
                field = b.author;
                break;
            case 3:
                field = b.isbn;
                break;
            case 4:
                field = b.category;
                break;
        }

        if (toLower(field).find(keyword) == string::npos)
            continue;

        int total = 0, available = 0;
        for (auto &c : copies) {
            if (c.isbn == b.isbn) {
                total++;
                if (c.status == "available") available++;
            }
        }

        found++;
        cout << "\nResult " << found << " \n";
        cout << "Title:     " << b.title << "\n";
        cout << "Author:    " << b.author << "\n";
        cout << "ISBN:      " << b.isbn << "\n";
        cout << "Publisher: " << b.publisher << "\n";
        cout << "Category:  " << b.category << "\n";
        cout << "Edition:   " << b.edition << "\n";
        cout << "Year:      " << b.publishYear << "\n";
        cout << "Copies:    " << available << " available / " << total << " total\n";
    }

    if (found == 0) cout << "No matching books found.\n";
}


void Library::regist() {
    string uid, nam, pwd;
    int ch;
    cout << "\nRegister as\n";
    cout << "1) Student\n2) Faculty\nEnter your choice: "; cin >> ch;
    cout << "Enter your user ID: "; cin >> uid;
    for (int i = 0; i < users.size(); i++) {
        if (users[i]->id == uid) {
            cout << "User ID already registered\n";
            return;
        }
    }
    cout << "Enter your name: ";
    cin.ignore();
    getline(cin, nam);
    cout << "Enter your password: "; cin >> pwd;
    switch (ch) {
        case 1:
            users.push_back(new Student(uid, nam, pwd));
            cout << "Student registered\n";
            break;
        case 2:
            users.push_back(new Faculty(uid, nam, pwd));
            cout << "Faculty registered\n";
            break;
        default:
            cout << "Invalid role\n";
            break;
    }
}

void Library::login() {
    string uid, pwd;
    cout << "\nLogin\n";
    cout << "Enter your user ID: "; cin >> uid;
    cout << "Enter your password: "; cin >> pwd;
    for (int i = 0; i < users.size(); i++) {
        if (users[i]->id == uid && users[i]->password == pwd) {
            if (!users[i]->valid) {
                cout << "Membership expired\n";
                return;
            }
            currUser = users[i];
            cout << "Welcome, " << currUser->name << "\n";
            return;
        }
    }
    cout << "Invalid user ID or password\n";
}

void Library::profile() {
    if (currUser == 0) return;
    int ch;
    cout << "\nProfile\n";
    cout << "User ID: " << currUser->id << "\nName: " << currUser->name << "\nDesignation: " << currUser->role << "\n"; 
    cout << "\nOptions\n1) Change username\n2) Change password\n";
    if (currUser->role == "admin") cout << "3) Change validity\n4) View users\n";
    cout << "Press 0 to go back\n";
    cout << "Enter your choice: "; cin >> ch;
    switch (ch) {
        case 1:
            cout << "Enter new name: ";
            cin.ignore();
            getline(cin, currUser->name);
            cout << "New name updated\n";
            break;
        case 2:
            cout << "Enter new password: ";
            cin >> currUser->password;
            cout << "Password updated\n";
            break;
        case 3:
            if (currUser->role == "admin") {
                string tid;
                cout << "Enter user ID: ";
                cin >> tid;
                for (int i = 0; i < users.size(); i++) {
                    if (users[i]->id == tid) {
                        users[i]->valid = !users[i]->valid;
                        cout << "Membership status: " << (users[i]->valid ? "Valid" : "Expired") << "\n";
                        return;
                    }
                }
                cout << "User not found\n";
            } else {
                cout << "Invalid choice\n";
            }
            break;
        case 4:
            if (currUser->role == "admin") {
                for (int i = 0; i < users.size(); i++) {
                    cout << users[i]->id << " | " << users[i]->name << " | " << users[i]->role << " | " << (users[i]->valid ? "Valid" : "Expired") << "\n";
                }
            } else {
                cout << "Invalid choice\n";
            }
            break;
        case 0:
            break;
        default:
            cout << "Invalid choice\n";
            break;
    }
}

const ll SECONDS_PER_DAY = 24 * 60 * 60;
const double FINE_PER_DAY = 5.0;

static bool isStaff(User* u) {
    return u != 0 && (u->role == "admin" || u->role == "faculty");
}

static string fmtDate(time_t t) {
    char buf[32];
    strftime(buf, sizeof(buf), "%d-%m-%Y", localtime(&t));
    return string(buf);
}

static int overdueDays(time_t dueDate, time_t now) {
    if (now <= dueDate) return 0;
    return (int)((now - dueDate + SECONDS_PER_DAY - 1) / SECONDS_PER_DAY);
}

static double calcFine(time_t dueDate, time_t now) {
    return overdueDays(dueDate, now) * FINE_PER_DAY;
}

static Transaction* findActiveTransaction(vector<Transaction>& transactions, const string& copyId) {
    for (int i = 0; i < transactions.size(); i++) {
        if (transactions[i].copyId == copyId && transactions[i].returnDate == 0)
            return &transactions[i];
    }
    return 0;
}

static BookCopy* findCopy(vector<BookCopy>& copies, const string& copyId) {
    for (int i = 0; i < copies.size(); i++) {
        if (copies[i].copyId == copyId)
            return &copies[i];
    }
    return 0;
}

void Library::issueBook() {
    if (currUser == nullptr) {
        cout << "Please login first.\n";
        return;
    }
    if (!currUser->valid) {
        cout << "Your account is not active. Contact the librarian.\n";
        return;
    }
    if (currUser->role == "admin") {
        cout << "Admin accounts cannot borrow books.\n";
        return;
    }

    time_t now = time(nullptr);
    int activeLoans = 0;
    for (auto &t : transactions) {
        if (t.userId != currUser->id) continue;

        if (t.returnDate == 0) {
            activeLoans++;
            if (t.dueDate < now) {
                cout << "You have an overdue book (copy " << t.copyId << "). Return it before borrowing more.\n";
                return;
            }
        }
        if (t.fine > 0 && !t.paid) {
            cout << "You have an unpaid fine of Rs. " << t.fine << ". Pay it before borrowing.\n";
            return;
        }
    }

    if (activeLoans >= currUser->maxBooks()) {
        cout << "Limit reached: you can borrow at most " << currUser->maxBooks() << " books.\n";
        return;
    }

    string isbn;
    cout << "Enter ISBN of the book to issue: ";
    cin >> ws;
    getline(cin, isbn);

    Book* book = nullptr;
    for (auto &b : books) {
        if (b.isbn == isbn) {
            book = &b;
            break;
        }
    }
    if (book == nullptr) {
        cout << "No book found with ISBN " << isbn << ".\n";
        return;
    }

    for (auto &t : transactions) {
        if (t.userId != currUser->id || t.returnDate != 0) continue;
        for (auto &c : copies) {
            if (c.copyId == t.copyId && c.isbn == isbn) {
                cout << "You already have a copy of this book.\n";
                return;
            }
        }
    }

    BookCopy* copy = nullptr;
    for (auto &c : copies) {
        if (c.isbn == isbn && c.status == "available") {
            copy = &c;
            break;
        }
    }
    if (copy == nullptr) {
        cout << "No copies of \"" << book->title << "\" are available right now.\n";
        return;
    }

    time_t due = now + (time_t)currUser->loanDays() * SECONDS_PER_DAY;
    string tId = "T" + to_string(transactions.size() + 1);

    transactions.push_back(Transaction(tId, copy->copyId, currUser->id, now, due));
    copy->status = "issued";

    cout << "\nBook issued successfully\n";
    cout << "Transaction ID: " << tId << "\n";
    cout << "Title:          " << book->title << "\n";
    cout << "Copy ID:        " << copy->copyId << "\n";
    cout << "Due date:       " << fmtDate(due) << "\n";
}

void Library::returnBook() {
    if (!currUser) {
        cout << "Please login first.\n";
        return;
    }

    string copyId;
    cout << "Enter copy ID to return: ";
    cin >> copyId;

    Transaction* t = findActiveTransaction(transactions, copyId);
    if (!t) {
        cout << "No active loan found for copy " << copyId << ".\n";
        return;
    }

    if (!isStaff(currUser) && t->userId != currUser->id) {
        cout << "This copy is not issued to you.\n";
        return;
    }

    time_t now = time(0);
    t->returnDate = now;
    t->fine = calcFine(t->dueDate, now);
    t->paid = (t->fine == 0);

    BookCopy* c = findCopy(copies, copyId);
    if (c) c->status = "available";

    cout << "Book returned on " << fmtDate(now) << ".\n";
    if (t->fine > 0)
        cout << "Overdue by " << overdueDays(t->dueDate, now)
             << " day(s). Fine: Rs. " << fixed << setprecision(2) << t->fine
             << " (see 'Fines' to pay).\n";
    else
        cout << "Returned on time. No fine.\n";
}

void Library::renewBook() {
    if (!currUser) {
        cout << "Please login first.\n";
        return;
    }

    string copyId;
    cout << "Enter copy ID to renew: ";
    cin >> copyId;

    Transaction* t = findActiveTransaction(transactions, copyId);
    if (!t || t->userId != currUser->id) {
        cout << "You have no active loan for copy " << copyId << ".\n";
        return;
    }

    time_t now = time(0);
    if (now > t->dueDate) {
        cout << "Cannot renew: book is overdue. Please return it and pay the fine.\n";
        return;
    }

    for (auto& x : transactions) {
        if (x.userId == currUser->id && x.returnDate != 0 && x.fine > 0 && !x.paid) {
            cout << "Cannot renew: you have unpaid fines. Clear them first.\n";
            return;
        }
    }

    ll loanSeconds = (ll)currUser->loanDays() * SECONDS_PER_DAY;
    if ((ll)(t->dueDate - t->issueDate) > loanSeconds) {
        cout << "Cannot renew: this book was already renewed once.\n";
        return;
    }

    t->dueDate += (time_t)loanSeconds;
    cout << "Renewed successfully. New due date: " << fmtDate(t->dueDate) << ".\n";
}

void Library::fines() {
    if (!currUser) {
        cout << "Please login first.\n";
        return;
    }
    time_t now = time(0);
    double payable = 0, accruing = 0;
    cout << "\nFines for " << currUser->name << "\n";
    for (auto& t : transactions) {
        if (t.userId != currUser->id) continue;

        if (t.returnDate != 0 && t.fine > 0 && !t.paid) {
            cout << "Copy " << t.copyId << " | returned " << fmtDate(t.returnDate)
                 << " | fine Rs. " << fixed << setprecision(2) << t.fine << " (unpaid)\n";
            payable += t.fine;
        } else if (t.returnDate == 0 && now > t.dueDate) {
            double f = calcFine(t.dueDate, now);
            cout << "Copy " << t.copyId << " | due " << fmtDate(t.dueDate)
                 << " | accruing Rs. " << fixed << setprecision(2) << f
                 << " (return the book to settle)\n";
            accruing += f;
        }
    }
    if (payable == 0 && accruing == 0) {
        cout << "You have no fines.\n";
        return;
    }
    cout << "Payable now: Rs. " << payable << " | Accruing: Rs. " << accruing << "\n";
    if (payable > 0) {
        char ch;
        cout << "Pay Rs. " << payable << " now? (y/n): ";
        cin >> ch;
        if (ch == 'y' || ch == 'Y') {
            for (auto& t : transactions)
                if (t.userId == currUser->id && t.returnDate != 0 && t.fine > 0 && !t.paid)
                    t.paid = true;
            cout << "Payment received.\n";
        }
    }
}

void Library::report() {
    if (!isStaff(currUser)) {
        cout << "Only admin or faculty can view reports.\n";
        return;
    }

    int avail = 0, issued = 0, overdue = 0;
    double collected = 0, pending = 0;
    time_t now = time(0);
    for (auto& c : copies) {
        if (c.status == "available") avail++;
        else if (c.status == "issued") issued++;
    }
    for (auto& t : transactions) {
        if (t.returnDate == 0 && now > t.dueDate) overdue++;
        if (t.fine > 0) {
            if (t.paid) collected += t.fine;
            else pending += t.fine;
        }
    }

    cout << "\nLibrary Report\n";
    cout << "Total Titles:     " << books.size() << "\n";
    cout << "Total Copies:     " << copies.size() << " (" << avail << " available, " << issued << " issued)\n";
    cout << "Registered Users: " << users.size() << "\n";
    cout << "Active Loans:     " << issued << " (" << overdue << " overdue)\n";
    cout << "Fines Collected:  Rs. " << fixed << setprecision(2) << collected << "\n";
    cout << "Fines Pending:    Rs. " << fixed << setprecision(2) << pending << "\n";
}


int main() {
    Library lib;

    // Demo recs
    lib.users.push_back(new Admin("admin", "Admin", "admin123"));
    lib.users.push_back(new Student("1RV24CS001", "John Doe", "1234"));
    lib.users.push_back(new Student("1RV24IS012", "Jane Doe", "1234"));
    lib.users.push_back(new Faculty("FAC01", "Dr. A N Other", "1234"));
    lib.books.push_back(Book("Clean Code", "Robert C. Martin", "9780132350884", "Prentice Hall", "Programming", 1, 2008));
    lib.copies.push_back(BookCopy("9780132350884-1", "9780132350884", "available"));
    lib.copies.push_back(BookCopy("9780132350884-2", "9780132350884", "available"));
    lib.books.push_back(Book("Introduction to Algorithms", "Thomas H. Cormen", "9780262033848", "MIT Press", "Algorithms", 3, 2009));
    lib.copies.push_back(BookCopy("9780262033848-1", "9780262033848", "issued"));
    lib.copies.push_back(BookCopy("9780262033848-2", "9780262033848", "available"));
    lib.books.push_back(Book("Operating System Concepts", "Abraham Silberschatz", "9781118063330", "Wiley", "Systems", 9, 2012));
    lib.copies.push_back(BookCopy("9781118063330-1", "9781118063330", "available"));
    lib.books.push_back(Book("Database System Concepts", "Henry F. Korth", "9780078022159", "McGraw-Hill", "Database", 7, 2019));
    lib.copies.push_back(BookCopy("9780078022159-1", "9780078022159", "available"));
    time_t now = time(0);
    lib.transactions.push_back(Transaction("T1", "9780262033848-1", "1RV24CS001", now - 17 * SECONDS_PER_DAY, now - 3 * SECONDS_PER_DAY));
    //

    int ch;
    while (true) {
        if (lib.currUser == 0) {
            cout << "\nRVCE Library System\n";
            cout << "1) Register\n2) Login\n3) Exit\nEnter your choice: ";
            if (!(cin >> ch)) {
                cin.clear();
                cin.ignore(1000, '\n');
                continue;
            }
            switch (ch) {
                case 1:
                    lib.regist();
                    break;
                case 2:
                    lib.login();
                    break;
                case 3:
                    return 0;
                default:
                    cout << "Invalid choice\n";
                    break;
            }
        } else if (lib.currUser->role == "admin") {
            cout << "\nAdmin Menu\n";
            cout << "1) Add Book\n2) Edit Book\n3) Delete Book\n4) Search Book\n";
            cout << "5) Return Book\n6) Reports\n7) Profile\n8) Logout\nEnter your choice: ";
            if (!(cin >> ch)) {
                cin.clear();
                cin.ignore(1000, '\n');
                continue;
            }
            switch (ch) {
                case 1:
                    lib.addBook();
                    break;
                case 2:
                    lib.editBook();
                    break;
                case 3:
                    lib.deleteBook();
                    break;
                case 4:
                    lib.searchBook();
                    break;
                case 5:
                    lib.returnBook();
                    break;
                case 6:
                    lib.report();
                    break;
                case 7:
                    lib.profile();
                    break;
                case 8:
                    lib.currUser = 0;
                    cout << "Logged out\n";
                    break;
                default:
                    cout << "Invalid choice\n";
                    break;
            }
        } else if (lib.currUser->role == "faculty") {
            cout << "\nFaculty Menu (" << lib.currUser->name << ")\n";
            cout << "1) Search Book\n2) Issue Book\n3) Return Book\n4) Renew Book\n5) Fines\n";
            cout << "6) Add Book\n7) Edit Book\n8) Delete Book\n9) Reports\n10) Profile\n11) Logout\nEnter your choice: ";
            if (!(cin >> ch)) {
                cin.clear();
                cin.ignore(1000, '\n');
                continue;
            }
            switch (ch) {
                case 1:
                    lib.searchBook();
                    break;
                case 2:
                    lib.issueBook();
                    break;
                case 3:
                    lib.returnBook();
                    break;
                case 4:
                    lib.renewBook();
                    break;
                case 5:
                    lib.fines();
                    break;
                case 6:
                    lib.addBook();
                    break;
                case 7:
                    lib.editBook();
                    break;
                case 8:
                    lib.deleteBook();
                    break;
                case 9:
                    lib.report();
                    break;
                case 10:
                    lib.profile();
                    break;
                case 11:
                    lib.currUser = 0;
                    cout << "Logged out\n";
                    break;
                default:
                    cout << "Invalid choice\n";
                    break;
            }
        } else {
            cout << "\nStudent Menu (" << lib.currUser->name << ")\n";
            cout << "1) Search Book\n2) Issue Book\n3) Return Book\n4) Renew Book\n";
            cout << "5) Fines\n6) Profile\n7) Logout\nEnter your choice: ";
            if (!(cin >> ch)) {
                cin.clear();
                cin.ignore(1000, '\n');
                continue;
            }
            switch (ch) {
                case 1:
                    lib.searchBook();
                    break;
                case 2:
                    lib.issueBook();
                    break;
                case 3:
                    lib.returnBook();
                    break;
                case 4:
                    lib.renewBook();
                    break;
                case 5:
                    lib.fines();
                    break;
                case 6:
                    lib.profile();
                    break;
                case 7:
                    lib.currUser = 0;
                    cout << "Logged out\n";
                    break;
                default:
                    cout << "Invalid choice\n";
                    break;
            }
        }
    }
    return 0;
}
