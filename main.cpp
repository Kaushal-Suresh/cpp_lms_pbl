#include<bits/stdc++.h>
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

void Library::regist() {
    string uid, nam, pwd;
    int ch;
    cout << "Register as\n";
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

int main() {
    cout << "Hello World!";
    return 0;
}