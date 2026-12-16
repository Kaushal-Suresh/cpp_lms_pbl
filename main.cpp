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
    time_T now-time(nullptr);

    int activeLoans=0;
    for (auto &t: trancactions)
        {
            if(t.userId !=currUser->id) continue;

            if (t.returnDate==0)
            {
                activeLoans++;
                if(t.dueDate <now)
                {
                    cout<<"You have an ovedue book (copy"<<t.copyId<<"). Return it before borrowing more. \n";
                    return;
                }
            }
            if(t.fine >0 && !t.paid)
            {
                cout<<"You have an unpaid fine of "<<t.fine<<".Pay it before borrowing.\n";
                return;
            }
    //Check the borrowing limit
    if (activeLoans >= curruser->maxVooks())
    {
        cout<<"Limit reached: you can borrow at most "<<curruser->maxBooks()<<"books\n";
        return;
    }
    //4.Find the book
    string isbn;
    cout<<"Enter ISBN of the book to issue: ";
    cin>>ws;
    getline(cin,isbn);

    Book* book=nullptr;
    for(auto &b :books)
    {
        if(b.isbn++isbn)
        {
            book=&b;
            break;
        }
    }
    if(book==nullptr) 
    {
        cout<<"No book found with ISBN "<<isbn<<".\n";
        return;
    }
    //stop users from borrowing two copies of the same book
    for(auto &t : transactions)
        {
            if(t.userid !=currUser->id || t.returnDate !=0) continue;
            for(auto &c : copies)
                {
                    if(c.copyId== t.copyId && c.isbn==isbn)
                    {
                        cout<<"You already have a copy of this book . \n";
                        return;
                    }
                }
        }
             // 6. Find an available copy
    BookCopy* copy = nullptr;
    for (auto &c : copies) {
        if (c.isbn == isbn && c.status == "available") {
            copy = &c;
            break;
        }
    }
    if (copy == nullptr) {
        cout << "Sorry, no copies of \"" << book->title
             << "\" are available right now.\n";
        return;
    }

    // 7. Create the transaction
    time_t due = now + (time_t)currUser->loanDays() * 24 * 60 * 60;
    string tId = "T" + to_string(transactions.size() + 1);

    transactions.push_back(Transaction(tId, copy->copyId, currUser->id, now, due));
    copy->status = "issued";

    // 8. Confirmation
    char buf[32];
    strftime(buf, sizeof(buf), "%d-%m-%Y", localtime(&due));

    cout << "\nBook issued successfully!\n";
    cout << "Transaction ID: " << tId << "\n";
    cout << "Title:          " << book->title << "\n";
    cout << "Copy ID:        " << copy->copyId << "\n";
    cout << "Due date:       " << buf << "\n";
}
        
    
        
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

// ===================== 2. RENEW BOOK =====================
// Rules: only your own loan, only if not overdue, only ONCE,
//        and not if you have unpaid fines. Renewal adds one more loan period.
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

    // Rule 1: overdue books can't be renewed
    if (now > t->dueDate) {
        cout << "Cannot renew: book is overdue. Please return it and pay the fine.\n";
        return;
    }

    // Rule 2: block renewal if the user has unpaid fines from earlier returns
    for (auto& x : transactions) {
        if (x.userId == currUser->id && x.returnDate != 0 && x.fine > 0 && !x.paid) {
            cout << "Cannot renew: you have unpaid fines. Clear them first.\n";
            return;
        }
    }

    // Rule 3: only one renewal. If the current loan is already longer than
    // a normal loan period, it has been renewed before.
    long long loanSeconds = (long long)currUser->loanDays() * SECONDS_PER_DAY;
    if ((long long)(t->dueDate - t->issueDate) > loanSeconds) {
        cout << "Cannot renew: this book was already renewed once.\n";
        return;
    }

    // All checks passed -> extend due date by one loan period
    t->dueDate += (time_t)loanSeconds;
    cout << "Renewed successfully. New due date: " << fmtDate(t->dueDate) << ".\n";
}

// ===================== 3. FINES =====================
// Shows the logged-in user's fines and lets them pay the settled ones.
//  - Returned books with unpaid fine  -> can be paid now
//  - Books still borrowed but overdue -> fine is still growing, shown as "accruing"
void Library::fines() {
    if (!currUser) {
        cout << "Please login first.\n";
        return;
    }

    time_t now = time(0);
    double payable = 0, accruing = 0;

    cout << "\n--- Fines for " << currUser->name << " ---\n";
    for (auto& t : transactions) {
        if (t.userId != currUser->id) continue;

        if (t.returnDate != 0 && t.fine > 0 && !t.paid) {
            // Book is back, fine is fixed and waiting to be paid
            cout << "Copy " << t.copyId << " | returned " << fmtDate(t.returnDate)
                 << " | fine Rs. " << fixed << setprecision(2) << t.fine << " (unpaid)\n";
            payable += t.fine;
        } else if (t.returnDate == 0 && now > t.dueDate) {
            // Still borrowed and late: fine so far (not final)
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
            cout << "Payment received. Thank you!\n";
        }
    }
}

// ===================== 4. REPORT =====================
// Staff-only summary: inventory, loans, overdue list, fines, category breakdown.
void Library::report() {
    if (!isStaff(currUser)) {
        cout << "Access denied: only staff can view reports.\n";
        return;
    }

    time_t now = time(0);

    // ---- Inventory ----
    int available = 0, issued = 0;
    for (auto& c : copies) (c.status == "available") ? available++ : issued++;

    cout << "\n========== LIBRARY REPORT (" << fmtDate(now) << ") ==========\n";
    cout << "Titles: " << books.size() << " | Copies: " << copies.size()
         << " | Available: " << available << " | Issued: " << issued << "\n";

    // ---- Loans, overdue list, fines ----
    int activeLoans = 0, overdue = 0;
    double collected = 0, pending = 0, accruing = 0;

    cout << "\nOverdue books:\n";
    for (auto& t : transactions) {
        if (t.returnDate == 0) {                       // still borrowed
            activeLoans++;
            if (now > t.dueDate) {
                overdue++;
                double f = calcFine(t.dueDate, now);
                accruing += f;
                cout << "  Copy " << t.copyId << " | user " << t.userId
                     << " | due " << fmtDate(t.dueDate) << " | "
                     << overdueDays(t.dueDate, now) << " day(s) late | Rs. "
                     << fixed << setprecision(2) << f << "\n";
            }
        } else if (t.fine > 0) {                       // returned late
            (t.paid ? collected : pending) += t.fine;
        }
    }
    if (overdue == 0) cout << "  None\n";

    cout << "\nActive loans: " << activeLoans << " | Overdue: " << overdue << "\n";
    cout << "Fines collected: Rs. " << fixed << setprecision(2) << collected
         << " | Pending: Rs. " << pending
         << " | Accruing on overdue: Rs. " << accruing << "\n";

    // ---- Number of copies per category ----
    // Look up each copy's book by ISBN to find its category
    map<string, int> byCategory;
    for (auto& c : copies)
        for (auto& b : books)
            if (b.isbn == c.isbn) { byCategory[b.category]++; break; }

    cout << "\nCopies by category:\n";
    for (auto& kv : byCategory) cout << "  " << kv.first << ": " << kv.second << "\n";
    cout << "=========================================\n";
}

int main() {
    cout << "Hello World!";
    return 0;
}
