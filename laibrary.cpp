#include <iostream>
using namespace std;
class LibraryItem {
private:
    string title, author, dueDate;

public:
    LibraryItem(string t, string a, string d) {
        title = t; author = a; dueDate = d;
    }
    string getTitle() { return title; }
    string getAuthor() { return author; }
    string getDueDate() { return dueDate; }

    void setTitle(string t) { title = t; }
    void setAuthor(string a) { author = a; }
    void setDueDate(string d) { dueDate = d; }

    virtual void checkOut() = 0;
    virtual void returnItem() = 0;
    virtual void displayDetails() = 0;

    virtual ~LibraryItem() {}
};
class Book : public LibraryItem {
public:
    Book(string t,string a,string d) : LibraryItem(t,a,d) {}

    void checkOut() override { cout << "Book Checked Out!\n"; }
    void returnItem() override { cout << "Book Returned!\n"; }
    void displayDetails() override {
        cout << "\n--- BOOK ---\n";
        cout << "Title: " << getTitle() << endl;
        cout << "Author: " << getAuthor() << endl;
        cout << "Due Date: " << getDueDate() << endl;
    }
};
class DVD : public LibraryItem {
    int duration;
public:
    DVD(string t,string a,string d,int dur) : LibraryItem(t,a,d) {
        if (dur < 0) throw "Duration cannot be negative!";
        duration = dur;
    }

    void checkOut() override { cout << "DVD Checked Out!\n"; }
    void returnItem() override { cout << "DVD Returned!\n"; }
    void displayDetails() override {
        cout << "\n--- DVD ---\n";
        cout << "Title: " << getTitle() << endl;
        cout << "Author: " << getAuthor() << endl;
        cout << "Due Date: " << getDueDate() << endl;
        cout << "Duration: " << duration << " mins\n";
    }
};

class Magazine : public LibraryItem {
    int issueNo;
public:
    Magazine(string t,string a,string d,int i) : LibraryItem(t,a,d) {
        if (i <= 0) throw "Issue number invalid!";
        issueNo = i;
    }

    void checkOut() override { cout << "Magazine Checked Out!\n"; }
    void returnItem() override { cout << "Magazine Returned!\n"; }
    void displayDetails() override {
        cout << "\n--- MAGAZINE ---\n";
        cout << "Title: " << getTitle() << endl;
        cout << "Author: " << getAuthor() << endl;
        cout << "Due Date: " << getDueDate() << endl;
        cout << "Issue No: " << issueNo << endl;
    }
};

int main() {
    const int MAX = 20;
    LibraryItem* items[MAX];
    int count = 0, ch;

    while (true) {
        cout << "\n1. Add Book\n2. Add DVD\n3. Add Magazine\n4. Show All\n5. Exit\nEnter Choice: ";
        cin >> ch;

        try {
            if (ch == 1) {
                string t,a,d;
                cout << "Enter Title Author DueDate: ";
                cin >> t >> a >> d;
                items[count++] = new Book(t,a,d);
            }

            else if (ch == 2) {
                string t,a,d; int dur;
                cout << "Enter Title Author DueDate Duration: ";
                cin >> t >> a >> d >> dur;
                items[count++] = new DVD(t,a,d,dur);
            }

            else if (ch == 3) {
                string t,a,d; int issue;
                cout << "Enter Title Author DueDate IssueNo: ";
                cin >> t >> a >> d >> issue;
                items[count++] = new Magazine(t,a,d,issue);
            }

            else if (ch == 4) {
                for (int i = 0; i < count; i++)
                    items[i]->displayDetails();
            }

            else if (ch == 5) break;
            else throw "Invalid Menu Choice!";
        }
        catch(const char* e) {
            cout << "Error: " << e << endl;
        }
        catch(...) {
            cout << "Unknown Error!\n";
        }
    }
    for (int i = 0; i < count; i++) delete items[i];

    return 0;
}
