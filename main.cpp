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
        // Inherited classes for different roles
};

// Maybe separate class for transactions
// Main library class; using templates(?)

int main() {
    cout << "Hello World!";
    return 0;
}