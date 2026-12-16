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
void Library ::issueBook()
{
      if (currUser == nullptr) {
        cout << "Please login first.\n";
        return;
    }
    if (!currUser->valid) {
        cout << "Your account is not active. Contact the librarian.\n";
        return;
    }
    time)T now-time(nullptr);
}
// ===================== 1. RETURN BOOK =====================
// Flow: ask copy ID -> find its open loan -> check permission ->
//       record return date -> calculate fine -> mark copy available again.
void Library::returnBook() {
    if (!currUser) {
        cout << "Please login first.\n";
        return;
    }

    string copyId;
    cout << "Enter copy ID to return: ";
    cin >> copyId;

    // Find the open (not yet returned) transaction for this copy
    Transaction* t = findActiveTransaction(transactions, copyId);
    if (!t) {
        cout << "No active loan found for copy " << copyId << ".\n";
        return;
    }

    // A normal user can only return their own books; staff can return any.
    if (!isStaff(currUser) && t->userId != currUser->id) {
        cout << "This copy is not issued to you.\n";
        return;
    }

    time_t now = time(0);
    t->returnDate = now;                         // record when it came back
    t->fine = calcFine(t->dueDate, now);         // 0 if returned on time
    t->paid = (t->fine == 0);                    // nothing to pay -> already "paid"

    // Make the physical copy available for others again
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

int main() {
    cout << "Hello World!";
    return 0;
}
