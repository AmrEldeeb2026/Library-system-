#include <iostream>
#include <vector>
#include <string>

using namespace std;

// ===================================================
// 1. Class: Book (يمثل كتاباً واحداً وخصائصه)
// ===================================================
class Book {
private:
    int id;
    string title;
    string author;
    bool isAvailable;

public:
    // Constructor لإنشاء كتاب جديد
    Book(int _id, string _title, string _author) {
        id = _id;
        title = _title;
        author = _author;
        isAvailable = true; // متاح افتراضياً عند الإضافة
    }

    // Getters & Setters
    int getId() const { return id; }
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    bool getIsAvailable() const { return isAvailable; }

    void setAvailable(bool status) { isAvailable = status; }

    // دالة عرض تفاصيل الكتاب
    void display() const {
        cout << "ID: " << id 
             << " | Title: " << title 
             << " | Author: " << author 
             << " | Status: " << (isAvailable ? "Available" : "Borrowed") << endl;
    }
};

// ===================================================
// 2. Class: User (يمثل المستخدم وحصلاحياته)
// ===================================================
class User {
private:
    string name;
    bool isAdmin;

public:
    User(string _name, bool _isAdmin) {
        name = _name;
        isAdmin = _isAdmin;
    }

    string getName() const { return name; }
    bool getIsAdmin() const { return isAdmin; }
};

// ===================================================
// 3. Class: LibrarySystem (المحرك الرئيسي والنظام)
// ===================================================
class LibrarySystem {
private:
    vector<Book> books;  // الـ Vector الإداري للكتب
    User* currentUser;   // مؤشر للمستخدم الحالي
    int nextBookId;      // توليد تلقائي للـ ID

public:
    LibrarySystem() {
        currentUser = nullptr;
        nextBookId = 101;

        // كتب افتراضية للتجربة عند تشغيل النظام
        books.push_back(Book(nextBookId++, "Clean Code", "Robert C. Martin"));
        books.push_back(Book(nextBookId++, "C++ Primer", "Stanley B. Lippman"));
        books.push_back(Book(nextBookId++, "Data Structures", "Mark Allen Weiss"));
    }

    ~LibrarySystem() {
        if (currentUser != nullptr) {
            delete currentUser;
        }
    }

    // --- تشغيل النظام والربط الرئيسي ---
    void run() {
        int choice = 0;
        while (true) {
            showMainMenu();
            cin >> choice;

            if (choice == 1) {
                // دخول كـ Admin
                currentUser = new User("Admin", true);
                adminMenuLoop();
            } 
            else if (choice == 2) {
                // دخول كـ User عادي
                currentUser = new User("Standard User", false);
                userMenuLoop();
            } 
            else if (choice == 3) {
                cout << "\nExiting System. Goodbye!\n";
                break;
            } 
            else {
                cout << "Invalid choice! Try again.\n";
            }
        }
    }

private:
    // --- القوائم (Menus) ---

    void showMainMenu() {
        cout << "\n===== Library System =====\n";
        cout << "1. Login as Admin\n";
        cout << "2. Login as User\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
    }

    void adminMenuLoop() {
        int choice = 0;
        while (true) {
            cout << "\n--- Admin Menu ---\n";
            cout << "1. Display all books\n";
            cout << "2. Add a book\n";
            cout << "3. Remove a book\n";
            cout << "4. Search for a book\n";
            cout << "5. Logout\n";
            cout << "Enter choice: ";
            cin >> choice;

            if (choice == 1) displayAllBooks();
            else if (choice == 2) addBook();
            else if (choice == 3) removeBook();
            else if (choice == 4) searchBook();
            else if (choice == 5) {
                logout();
                break;
            }
            else cout << "Invalid choice!\n";
        }
    }

    void userMenuLoop() {
        int choice = 0;
        while (true) {
            cout << "\n--- User Menu ---\n";
            cout << "1. Display all books\n";
            cout << "2. Search for a book\n";
            cout << "3. Borrow a book\n";
            cout << "4. Return a book\n";
            cout << "5. Logout\n";
            cout << "Enter choice: ";
            cin >> choice;

            if (choice == 1) displayAllBooks();
            else if (choice == 2) searchBook();
            else if (choice == 3) borrowBook();
            else if (choice == 4) returnBook();
            else if (choice == 5) {
                logout();
                break;
            }
            else cout << "Invalid choice!\n";
        }
    }

    // --- العمليات واللوجيك (Core Logic) ---

    void displayAllBooks() const {
        if (books.empty()) {
            cout << "\nNo books available in the library.\n";
            return;
        }
        cout << "\n--- Book List ---\n";
        for (const auto &b : books) {
            b.display();
        }
    }

    void addBook() {
        cin.ignore();
        string title, author;

        cout << "\nEnter book name:\n";
        getline(cin, title);

        cout << "Enter author name:\n";
        getline(cin, author);

        // إنشاء كتاب بالقيم وتلقائياً يُعطى الـ ID الجديد
        books.push_back(Book(nextBookId++, title, author));
        cout << "Book '" << title << "' added successfully!\n";
    }

    void removeBook() {
        if (books.empty()) {
            cout << "\nLibrary is empty!\n";
            return;
        }

        int targetId;
        cout << "\nEnter Book ID to remove: ";
        cin >> targetId;

        for (auto it = books.begin(); it != books.end(); ++it) {
            if (it->getId() == targetId) {
                cout << "Book '" << it->getTitle() << "' removed successfully!\n";
                books.erase(it); // مسح العنصر بالـ Iterator
                return;
            }
        }
        cout << "Book ID not found!\n";
    }

    void searchBook() const {
        cin.ignore();
        string title;
        cout << "\nEnter book name:\n";
        getline(cin, title);

        for (const auto &b : books) {
            if (b.getTitle() == title) {
                cout << "\nBook found!\n";
                if (b.getIsAvailable()) {
                    cout << "Book is available.\n";
                } else {
                    cout << "Sorry, this book is not available.\n";
                }
                return;
            }
        }
        cout << "\nBook not found in library!\n";
    }

    void borrowBook() {
        cin.ignore();
        string title;
        cout << "\nEnter book name:\n";
        getline(cin, title);

        for (auto &b : books) {
            if (b.getTitle() == title) {
                if (b.getIsAvailable()) {
                    b.setAvailable(false);
                    cout << "\nBook found!\nBook is available.\nBorrowing successful.\n";
                } else {
                    cout << "\nSorry, this book is not available.\n";
                }
                return;
            }
        }
        cout << "\nBook not found!\n";
    }

    void returnBook() {
        cin.ignore();
        string title;
        cout << "\nEnter book name:\n";
        getline(cin, title);

        for (auto &b : books) {
            if (b.getTitle() == title) {
                if (!b.getIsAvailable()) {
                    b.setAvailable(true);
                    cout << "\nBook returned successfully!\n";
                } else {
                    cout << "\nThis book was not borrowed.\n";
                }
                return;
            }
        }
        cout << "\nBook not found!\n";
    }

    void logout() {
        if (currentUser != nullptr) {
            delete currentUser;
            currentUser = nullptr;
        }
        cout << "\nLogged out successfully.\n";
    }
};

// ===================================================
// 4. Main Function (نقطة التشغيل البسيطة)
// ===================================================
int main() {
    LibrarySystem sys;
    sys.run(); // تشغيل النظام بكامله
    return 0;
}
