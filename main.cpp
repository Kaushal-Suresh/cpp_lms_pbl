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


int main() {
    cout << "Hello World!";
    return 0;
}