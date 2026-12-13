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
void Library:: addBook()
{ // permission check 1
  if(currUser == nullptr)
{
  cout<<"Please Login First.\n";
  return;
}
  if(currUser->role !="faculty")
{ //permission check 2
  cout<<"Only faculty/admin can add books.\n";
  return;
}
// reading ISBN  to detect copies
string isbn;
cout<<"Enter ISBN:";
cin>>ws;
getline(cin,isbn);

// Checking whetehr this ISBN alredy exists
bool exists=false;
for(auto &b :books) 
{
  if(b.isbn == isbn) 
      {
        exists=true;
        break;
      }
}
// if it's a new book collecting details
if(!exists){
string title,author,publisher,category;
int edition,year;

cout<<"Title:";        getline(cin,title);
cout<<"Author :";      getline(cin,author);
cout<<"Publisher:";    getline(cin,publisher);
cout<<"Category:" ;    getline(cin,category);
cout<<"Edition:";      cin>>edition;
cout<<"Publish Year:"; cin>>year;
// checks whether edition & year is  valid
if(cin.fail() || edition <=0 || year<=0)
{
   cin.clear();
   cin.ignore(1000,'\n');
   cout <<"Invlaid input . Book not added. \n";
}

books.push_back(Book(titll,author,publisher,category,edition,year));
cout<<"New book added.\n";}
else
{
  cout<<"Book alreday exists. Adding more copies. \n";
}

// no of copies adding
int n;
cout<<"How many copies to add? ";
cin>>n;
if (cin.fail() || n<=0) {
   cin.claer();
   cin.ignore(10000,'\n';
   cout<<"Invalid number of copies.\n";
   return;
}
// couting existing copies of this ISBN so copy IDs stay unique
int existing=0;
for(auto &c : copies) { 
  if(c.isbn ==isbn) existing++;
}

for(int i=1;i<=n;i++) 
{ 
  string copyid=isbn + "-" +to_string(existing +i);
  copies.push_back(BookCopy(copyId,isbn,"available"));
}
cout<<n<<"Copy/copies added.Total copies of thsi books:"<<existing +n<<"\n";

void Library ::editBook()
{ // permission check 1
  if(currUser == nullptr)
{
  cout<<"Please Login First.\n";
  return;
}
  if(currUser->role !="faculty")
{ //permission check 2
  cout<<"Only faculty/admin can add books.\n";
  return;
}
  string isbn;
    cout<<"Enter ISBN of the book to edit:";
    cin>>ws;
    getline(cin,isbn);

    Book* book = nullptr;
    for (auto &b : books) 
        {
            if(b.isbn ==isbn) 
            { 
                book=&b;
                break;
            }
        }
    if (book == nullptr)
    {
        cout<<"No book found with ISBN"<<isbn<<".\n";
        return;
    }
    // Show cuurent details 
    cout<<"\n Current details:\n";
    cout<<"Title:      "<<book->title <<"\n";
    cout<<"Author:     "<<book->author <<"\n";
    cout<<"Publisher:  "<<book->publisher<<"\n";
    cout<<"Category: "<< book->category <<"\n";
    cout<<"Edition : "<< book->edition <<"\n";
    cout<<"Year : "<< book->publishYear<<"\n";
    cout<<"\n Press Enter to keep a field unchange.\n\n"";
         // 4. Read new values (empty input = keep old value)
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

}


     
    

  
    

int main() {
    cout << "Hello World!";
    return 0;
}
