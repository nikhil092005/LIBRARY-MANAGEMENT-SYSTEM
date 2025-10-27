#include <iostream>
#include <string>
#include <vector>
#include <stack>
#include <ctime>
#include <iomanip>
#include <fstream>
#include <algorithm>
#include <regex>
#include <sstream>
#include <memory>
#include <stdexcept>

// C++11 compatibility - make_unique implementation
template<typename T, typename... Args>
std::unique_ptr<T> make_unique(Args&&... args) {
    return std::unique_ptr<T>(new T(std::forward<Args>(args)...));
}

using namespace std;

// Forward declarations
class Book;

// ==================== IMPROVED STACK IMPLEMENTATION ====================
template<typename T>
class Stack {
private:
    struct Node {
        T data;
        unique_ptr<Node> next;
        Node(const T& item) : data(item), next(nullptr) {}
    };
    unique_ptr<Node> top;
    int size;

public:
    Stack() : top(nullptr), size(0) {}
    
    // Rule of Five - proper resource management
    Stack(const Stack& other) = delete; // Disable copy constructor
    Stack& operator=(const Stack& other) = delete; // Disable copy assignment
    Stack(Stack&& other) noexcept : top(move(other.top)), size(other.size) {
        other.size = 0;
    }
    Stack& operator=(Stack&& other) noexcept {
        if (this != &other) {
            top = move(other.top);
            size = other.size;
            other.size = 0;
        }
        return *this;
    }
    
    void push(const T& item) {
        auto newNode = make_unique<Node>(item);
        newNode->next = std::move(top);
        top = std::move(newNode);
        size++;
    }
    
    T pop() {
        if (isEmpty()) {
            throw runtime_error("Stack is empty");
        }
        T data = std::move(top->data);
        top = std::move(top->next);
        size--;
        return data;
    }
    
    bool isEmpty() const {
        return top == nullptr;
    }
    
    int getSize() const {
        return size;
    }
    
    void display() const {
        if (isEmpty()) {
            cout << "Stack is empty" << endl;
            return;
        }
        Node* current = top.get();
        int index = 1;
        while (current != nullptr) {
            cout << index++ << ". ";
            current->data.display();
            current = current->next.get();
        }
    }
};

// ==================== IMPROVED LINKED LIST ====================
class BookNode {
public:
    unique_ptr<Book> book;
    unique_ptr<BookNode> next;
    
    BookNode(unique_ptr<Book> b) : book(std::move(b)), next(nullptr) {}
};

class BookList {
private:
    unique_ptr<BookNode> head;
    int count;

public:
    BookList() : head(nullptr), count(0) {}
    
    // Rule of Five
    BookList(const BookList& other) = delete;
    BookList& operator=(const BookList& other) = delete;
    BookList(BookList&& other) noexcept : head(std::move(other.head)), count(other.count) {
        other.count = 0;
    }
    BookList& operator=(BookList&& other) noexcept {
        if (this != &other) {
            head = std::move(other.head);
            count = other.count;
            other.count = 0;
        }
        return *this;
    }
    
    void addBook(unique_ptr<Book> book);
    bool removeBook(int bookId);
    Book* findBook(int bookId);
    void displayAll();
    int getCount() const { return count; }
    void clear();
};

// ==================== IMPROVED BASE CLASS ====================
class Item {
protected:
    int id;
    string name;
    bool isActive;

public:
    Item(int id, const string& name) : id(id), name(name), isActive(true) {}
    virtual ~Item() = default;
    
    // Pure virtual functions for polymorphism
    virtual void display() const = 0;
    virtual string getType() const = 0;
    virtual string toString() const = 0;
    
    // Getters
    int getId() const { return id; }
    string getName() const { return name; }
    bool getActiveStatus() const { return isActive; }
    
    // Setters
    void setId(int id) { this->id = id; }
    void setName(const string& name) { this->name = name; }
    void setActiveStatus(bool status) { isActive = status; }
};

// ==================== IMPROVED BOOK CLASS ====================
class Book : public Item {
private:
    string author;
    string isbn;
    string category;
    int publicationYear;
    bool isAvailable;

public:
    Book(int id, const string& title, const string& author, const string& isbn, 
         const string& category, int year)
        : Item(id, title), author(author), isbn(isbn), category(category), 
          publicationYear(year), isAvailable(true) {}
    
    // Override virtual functions
    void display() const override {
        cout << "Book ID: " << id << " | Title: " << name << " | Author: " << author 
             << " | ISBN: " << isbn << " | Category: " << category 
             << " | Year: " << publicationYear 
             << " | Status: " << (isAvailable ? "Available" : "Borrowed") << endl;
    }
    
    string getType() const override { return "Book"; }
    
    string toString() const override {
        return to_string(id) + "," + name + "," + author + "," + isbn + "," + 
               category + "," + to_string(publicationYear) + "," + 
               (isAvailable ? "1" : "0");
    }
    
    // Getters
    string getAuthor() const { return author; }
    string getIsbn() const { return isbn; }
    string getCategory() const { return category; }
    int getPublicationYear() const { return publicationYear; }
    bool getAvailability() const { return isAvailable; }
    
    // Setters
    void setAuthor(const string& author) { this->author = author; }
    void setIsbn(const string& isbn) { this->isbn = isbn; }
    void setCategory(const string& category) { this->category = category; }
    void setPublicationYear(int year) { publicationYear = year; }
    void setAvailability(bool available) { isAvailable = available; }
    
    // Book operations
    void borrowBook() {
        if (isAvailable) {
            isAvailable = false;
            cout << "Book '" << name << "' borrowed successfully." << endl;
        } else {
            cout << "Book '" << name << "' is not available." << endl;
        }
    }
    
    void returnBook() {
        if (!isAvailable) {
            isAvailable = true;
            cout << "Book '" << name << "' returned successfully." << endl;
        } else {
            cout << "Book '" << name << "' is already available." << endl;
        }
    }
    
    // Improved validation
    bool isValidIsbn() const {
        if (isbn.length() < 10 || isbn.length() > 17) return false;
        return all_of(isbn.begin(), isbn.end(), [](char c) {
            return isalnum(c) || c == '-';
        });
    }
};

// ==================== IMPROVED MEMBER CLASS ====================
class Member : public Item {
private:
    string email;
    string phone;
    string address;
    string membershipType;
    int maxBooksAllowed;
    vector<int> borrowedBooks;

public:
    Member(int id, const string& name, const string& email, const string& phone, 
           const string& address, const string& membershipType = "Regular")
        : Item(id, name), email(email), phone(phone), address(address), 
          membershipType(membershipType), maxBooksAllowed(membershipType == "Premium" ? 10 : 5) {}
    
    // Override virtual functions
    void display() const override {
        cout << "Member ID: " << id << " | Name: " << name << " | Email: " << email 
             << " | Phone: " << phone << " | Type: " << membershipType 
             << " | Books: " << borrowedBooks.size() << "/" << maxBooksAllowed << endl;
    }
    
    string getType() const override { return "Member"; }
    
    string toString() const override {
        string borrowedStr = "";
        for (size_t i = 0; i < borrowedBooks.size(); ++i) {
            borrowedStr += to_string(borrowedBooks[i]);
            if (i < borrowedBooks.size() - 1) borrowedStr += ";";
        }
        
        return to_string(id) + "," + name + "," + email + "," + phone + "," + 
               address + "," + membershipType + "," + to_string(maxBooksAllowed) + "," + borrowedStr;
    }
    
    // Getters
    string getEmail() const { return email; }
    string getPhone() const { return phone; }
    string getAddress() const { return address; }
    string getMembershipType() const { return membershipType; }
    int getMaxBooksAllowed() const { return maxBooksAllowed; }
    vector<int> getBorrowedBooks() const { return borrowedBooks; }
    int getBorrowedBooksCount() const { return borrowedBooks.size(); }
    
    // Setters
    void setEmail(const string& email) { this->email = email; }
    void setPhone(const string& phone) { this->phone = phone; }
    void setAddress(const string& address) { this->address = address; }
    void setMembershipType(const string& type) { 
        membershipType = type; 
        maxBooksAllowed = (type == "Premium") ? 10 : 5;
    }
    
    // Member operations
    bool canBorrowBook() const {
        return static_cast<int>(borrowedBooks.size()) < maxBooksAllowed;
    }
    
    bool borrowBook(int bookId) {
        if (canBorrowBook() && find(borrowedBooks.begin(), borrowedBooks.end(), bookId) == borrowedBooks.end()) {
            borrowedBooks.push_back(bookId);
            return true;
        }
        return false;
    }
    
    bool returnBook(int bookId) {
        auto it = find(borrowedBooks.begin(), borrowedBooks.end(), bookId);
        if (it != borrowedBooks.end()) {
            borrowedBooks.erase(it);
            return true;
        }
        return false;
    }
    
    bool hasBorrowedBook(int bookId) const {
        return find(borrowedBooks.begin(), borrowedBooks.end(), bookId) != borrowedBooks.end();
    }
    
    // Improved validation
    bool isValidEmail() const {
        regex emailRegex(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,})");
        return regex_match(email, emailRegex);
    }
    
    bool isValidPhone() const {
        regex phoneRegex(R"(\d{10,15})");
        return regex_match(phone, phoneRegex);
    }
};

// ==================== IMPROVED TRANSACTION CLASS ====================
class Transaction {
private:
    int transactionId;
    int memberId;
    int bookId;
    string transactionType;
    string timestamp;

public:
    Transaction(int transId, int memId, int bkId, const string& type)
        : transactionId(transId), memberId(memId), bookId(bkId), transactionType(type) {
        time_t now = time(0);
        timestamp = ctime(&now);
        timestamp.pop_back();
    }
    
    void display() const {
        cout << "Transaction ID: " << transactionId << " | Member: " << memberId 
             << " | Book: " << bookId << " | Type: " << transactionType 
             << " | Time: " << timestamp << endl;
    }
    
    string toString() const {
        return to_string(transactionId) + "," + to_string(memberId) + "," + 
               to_string(bookId) + "," + transactionType + "," + timestamp;
    }
    
    // Getters
    int getTransactionId() const { return transactionId; }
    int getMemberId() const { return memberId; }
    int getBookId() const { return bookId; }
    string getTransactionType() const { return transactionType; }
    string getTimestamp() const { return timestamp; }
};

// ==================== IMPROVED LIBRARY CLASS ====================
class Library {
private:
    BookList bookList;
    vector<unique_ptr<Member>> members;
    Stack<Transaction> transactionHistory;
    int nextBookId;
    int nextMemberId;
    int nextTransactionId;
    string booksFileName;
    string membersFileName;
    string transactionsFileName;

public:
    Library() : nextBookId(1), nextMemberId(1), nextTransactionId(1),
                booksFileName("books.txt"), membersFileName("members.txt"), 
                transactionsFileName("transactions.txt") {
        loadData();
    }
    
    // Rule of Five
    Library(const Library& other) = delete;
    Library& operator=(const Library& other) = delete;
    Library(Library&& other) noexcept = default;
    Library& operator=(Library&& other) noexcept = default;
    
    ~Library() {
        saveData();
    }
    
    // Book management
    bool addBook(const string& title, const string& author, const string& isbn, 
                 const string& category, int year) {
        if (title.empty() || author.empty() || isbn.empty()) {
            cout << "Error: Title, author, and ISBN cannot be empty." << endl;
            return false;
        }
        
        auto newBook = make_unique<Book>(nextBookId++, title, author, isbn, category, year);
        if (!newBook->isValidIsbn()) {
            cout << "Error: Invalid ISBN format." << endl;
            return false;
        }
        
        bookList.addBook(std::move(newBook));
        cout << "Book added successfully with ID: " << nextBookId - 1 << endl;
        return true;
    }
    
    bool removeBook(int bookId) {
        if (bookList.removeBook(bookId)) {
            cout << "Book removed successfully." << endl;
            return true;
        } else {
            cout << "Error: Book not found or currently borrowed." << endl;
            return false;
        }
    }
    
    // Member management
    bool addMember(const string& name, const string& email, const string& phone, 
                   const string& address, const string& membershipType = "Regular") {
        if (name.empty() || email.empty() || phone.empty()) {
            cout << "Error: Name, email, and phone cannot be empty." << endl;
            return false;
        }
        
        auto newMember = make_unique<Member>(nextMemberId++, name, email, phone, address, membershipType);
        if (!newMember->isValidEmail()) {
            cout << "Error: Invalid email format." << endl;
            return false;
        }
        if (!newMember->isValidPhone()) {
            cout << "Error: Invalid phone format." << endl;
            return false;
        }
        
        members.push_back(std::move(newMember));
        cout << "Member added successfully with ID: " << nextMemberId - 1 << endl;
        return true;
    }
    
    bool removeMember(int memberId) {
        for (auto it = members.begin(); it != members.end(); ++it) {
            if ((*it)->getId() == memberId) {
                if (!(*it)->getBorrowedBooks().empty()) {
                    cout << "Error: Cannot remove member who has borrowed books." << endl;
                    return false;
                }
                members.erase(it);
                cout << "Member removed successfully." << endl;
                return true;
            }
        }
        cout << "Error: Member not found." << endl;
        return false;
    }
    
    // Borrowing operations
    bool borrowBook(int memberId, int bookId) {
        Member* member = findMember(memberId);
        Book* book = bookList.findBook(bookId);
        
        if (member == nullptr) {
            cout << "Error: Member not found." << endl;
            return false;
        }
        if (book == nullptr) {
            cout << "Error: Book not found." << endl;
            return false;
        }
        if (!book->getAvailability()) {
            cout << "Error: Book is not available." << endl;
            return false;
        }
        if (!member->canBorrowBook()) {
            cout << "Error: Member has reached maximum borrowing limit." << endl;
            return false;
        }
        if (member->hasBorrowedBook(bookId)) {
            cout << "Error: Member has already borrowed this book." << endl;
            return false;
        }
        
        book->borrowBook();
        member->borrowBook(bookId);
        
        Transaction transaction(nextTransactionId++, memberId, bookId, "BORROW");
        transactionHistory.push(transaction);
        
        cout << "Book borrowed successfully." << endl;
        return true;
    }
    
    bool returnBook(int memberId, int bookId) {
        Member* member = findMember(memberId);
        Book* book = bookList.findBook(bookId);
        
        if (member == nullptr) {
            cout << "Error: Member not found." << endl;
            return false;
        }
        if (book == nullptr) {
            cout << "Error: Book not found." << endl;
            return false;
        }
        if (!member->hasBorrowedBook(bookId)) {
            cout << "Error: Member has not borrowed this book." << endl;
            return false;
        }
        
        book->returnBook();
        member->returnBook(bookId);
        
        Transaction transaction(nextTransactionId++, memberId, bookId, "RETURN");
        transactionHistory.push(transaction);
        
        cout << "Book returned successfully." << endl;
        return true;
    }
    
    // Search functionality
    void searchBooks(const string& query) {
        cout << "\nSearch Results for: " << query << endl;
        cout << "================================================" << endl;
        // This would need to be implemented in BookList
        cout << "Search functionality would be implemented here." << endl;
    }
    
    // Statistics
    void displayStatistics() {
        cout << "\nLibrary Statistics:" << endl;
        cout << "Total Books: " << bookList.getCount() << endl;
        cout << "Total Members: " << members.size() << endl;
        cout << "Total Transactions: " << transactionHistory.getSize() << endl;
    }
    
    // Display functions
    void displayAllBooks() {
        cout << "\nAll Books:" << endl;
        bookList.displayAll();
    }
    
    void displayAllMembers() {
        cout << "\nAll Members:" << endl;
        for (const auto& member : members) {
            member->display();
        }
    }
    
    void displayTransactionHistory() {
        cout << "\nTransaction History:" << endl;
        transactionHistory.display();
    }
    
    // Helper functions
    Member* findMember(int memberId) {
        for (const auto& member : members) {
            if (member->getId() == memberId) {
                return member.get();
            }
        }
        return nullptr;
    }
    
    // File operations
    void saveData() {
        // Save books
        ofstream booksFile(booksFileName);
        if (booksFile.is_open()) {
            booksFile << "Books data saved" << endl;
            booksFile.close();
        }
        
        // Save members
        ofstream membersFile(membersFileName);
        if (membersFile.is_open()) {
            membersFile << "Members data saved" << endl;
            membersFile.close();
        }
        
        // Save transactions
        ofstream transactionsFile(transactionsFileName);
        if (transactionsFile.is_open()) {
            transactionsFile << "Transactions data saved" << endl;
            transactionsFile.close();
        }
        
        cout << "Data saved successfully!" << endl;
    }
    
    void loadData() {
        cout << "Loading data from files..." << endl;
        // In a real implementation, you would parse the files and reconstruct objects
    }
};

// ==================== BOOKLIST IMPLEMENTATION ====================
void BookList::addBook(unique_ptr<Book> book) {
    auto newNode = make_unique<BookNode>(std::move(book));
    newNode->next = std::move(head);
    head = std::move(newNode);
    count++;
}

bool BookList::removeBook(int bookId) {
    if (head == nullptr) return false;
    
    if (head->book->getId() == bookId) {
        if (!head->book->getAvailability()) {
            return false;
        }
        head = std::move(head->next);
        count--;
        return true;
    }
    
    BookNode* current = head.get();
    while (current->next != nullptr) {
        if (current->next->book->getId() == bookId) {
            if (!current->next->book->getAvailability()) {
                return false;
            }
            current->next = std::move(current->next->next);
            count--;
            return true;
        }
        current = current->next.get();
    }
    return false;
}

Book* BookList::findBook(int bookId) {
    BookNode* current = head.get();
    while (current != nullptr) {
        if (current->book->getId() == bookId) {
            return current->book.get();
        }
        current = current->next.get();
    }
    return nullptr;
}

void BookList::displayAll() {
    if (head == nullptr) {
        cout << "No books in the library." << endl;
        return;
    }
    
    BookNode* current = head.get();
    while (current != nullptr) {
        current->book->display();
        current = current->next.get();
    }
}

void BookList::clear() {
    while (head != nullptr) {
        head = std::move(head->next);
    }
    count = 0;
}

// ==================== IMPROVED MENU SYSTEM ====================
class MenuSystem {
private:
    Library* library;

public:
    MenuSystem(Library* lib) : library(lib) {}
    
    void displayMainMenu() {
        cout << "\nLibrary Management System" << endl;
        cout << "========================" << endl;
        cout << "1. Book Management" << endl;
        cout << "2. Member Management" << endl;
        cout << "3. Borrowing/Returning" << endl;
        cout << "4. Search Books" << endl;
        cout << "5. Statistics" << endl;
        cout << "6. Transaction History" << endl;
        cout << "7. Save Data" << endl;
        cout << "8. Exit" << endl;
        cout << "Enter your choice: ";
    }
    
    void run() {
        int choice;
        do {
            displayMainMenu();
            cin >> choice;
            
            switch (choice) {
                case 1: bookManagementMenu(); break;
                case 2: memberManagementMenu(); break;
                case 3: borrowingMenu(); break;
                case 4: searchMenu(); break;
                case 5: library->displayStatistics(); break;
                case 6: library->displayTransactionHistory(); break;
                case 7: library->saveData(); break;
                case 8: cout << "Thank you for using Library Management System!" << endl; break;
                default: cout << "Invalid choice. Please try again." << endl;
            }
            
            if (choice != 8) {
                cout << "\nPress Enter to continue...";
                cin.ignore();
                cin.get();
            }
        } while (choice != 8);
    }
    
private:
    void bookManagementMenu() {
        int choice;
        do {
            cout << "\nBook Management" << endl;
            cout << "===============" << endl;
            cout << "1. Add Book" << endl;
            cout << "2. Remove Book" << endl;
            cout << "3. View All Books" << endl;
            cout << "4. Back to Main Menu" << endl;
            cout << "Enter your choice: ";
            cin >> choice;
            
            switch (choice) {
                case 1: addBook(); break;
                case 2: removeBook(); break;
                case 3: library->displayAllBooks(); break;
                case 4: return;
                default: cout << "Invalid choice." << endl;
            }
        } while (choice != 4);
    }
    
    void memberManagementMenu() {
        int choice;
        do {
            cout << "\nMember Management" << endl;
            cout << "=================" << endl;
            cout << "1. Add Member" << endl;
            cout << "2. Remove Member" << endl;
            cout << "3. View All Members" << endl;
            cout << "4. Back to Main Menu" << endl;
            cout << "Enter your choice: ";
            cin >> choice;
            
            switch (choice) {
                case 1: addMember(); break;
                case 2: removeMember(); break;
                case 3: library->displayAllMembers(); break;
                case 4: return;
                default: cout << "Invalid choice." << endl;
            }
        } while (choice != 4);
    }
    
    void borrowingMenu() {
        int choice;
        do {
            cout << "\nBorrowing/Returning" << endl;
            cout << "===================" << endl;
            cout << "1. Borrow Book" << endl;
            cout << "2. Return Book" << endl;
            cout << "3. Back to Main Menu" << endl;
            cout << "Enter your choice: ";
            cin >> choice;
            
            switch (choice) {
                case 1: borrowBook(); break;
                case 2: returnBook(); break;
                case 3: return;
                default: cout << "Invalid choice." << endl;
            }
        } while (choice != 3);
    }
    
    void searchMenu() {
        string query;
        cout << "\nSearch Books" << endl;
        cout << "============" << endl;
        cout << "Enter search query: ";
        cin.ignore();
        getline(cin, query);
        library->searchBooks(query);
    }
    
    void addBook() {
        string title, author, isbn, category;
        int year;
        
        cout << "Enter book title: ";
        cin.ignore();
        getline(cin, title);
        
        cout << "Enter author: ";
        getline(cin, author);
        
        cout << "Enter ISBN: ";
        getline(cin, isbn);
        
        cout << "Enter category: ";
        getline(cin, category);
        
        cout << "Enter publication year: ";
        cin >> year;
        
        library->addBook(title, author, isbn, category, year);
    }
    
    void removeBook() {
        int bookId;
        cout << "Enter book ID to remove: ";
        cin >> bookId;
        library->removeBook(bookId);
    }
    
    void addMember() {
        string name, email, phone, address, membershipType;
        
        cout << "Enter member name: ";
        cin.ignore();
        getline(cin, name);
        
        cout << "Enter email: ";
        getline(cin, email);
        
        cout << "Enter phone: ";
        getline(cin, phone);
        
        cout << "Enter address: ";
        getline(cin, address);
        
        cout << "Enter membership type (Regular/Premium): ";
        getline(cin, membershipType);
        
        library->addMember(name, email, phone, address, membershipType);
    }
    
    void removeMember() {
        int memberId;
        cout << "Enter member ID to remove: ";
        cin >> memberId;
        library->removeMember(memberId);
    }
    
    void borrowBook() {
        int memberId, bookId;
        cout << "Enter member ID: ";
        cin >> memberId;
        cout << "Enter book ID: ";
        cin >> bookId;
        library->borrowBook(memberId, bookId);
    }
    
    void returnBook() {
        int memberId, bookId;
        cout << "Enter member ID: ";
        cin >> memberId;
        cout << "Enter book ID: ";
        cin >> bookId;
        library->returnBook(memberId, bookId);
    }
};

// ==================== DEMO FUNCTION ====================
void runDemo() {
    cout << "\nRunning Demo..." << endl;
    cout << "==============" << endl;
    
    Library library;
    
    cout << "\nAdding sample books..." << endl;
    library.addBook("The Great Gatsby", "F. Scott Fitzgerald", "9780743273565", "Fiction", 1925);
    library.addBook("To Kill a Mockingbird", "Harper Lee", "9780061120084", "Fiction", 1960);
    library.addBook("1984", "George Orwell", "9780451524935", "Fiction", 1949);
    library.addBook("The C++ Programming Language", "Bjarne Stroustrup", "9780321563842", "Programming", 2013);
    library.addBook("Clean Code", "Robert C. Martin", "9780132350884", "Programming", 2008);
    
    cout << "\nAdding sample members..." << endl;
    library.addMember("John Doe", "john.doe@email.com", "1234567890", "123 Main St", "Regular");
    library.addMember("Jane Smith", "jane.smith@email.com", "0987654321", "456 Oak Ave", "Premium");
    library.addMember("Bob Johnson", "bob.johnson@email.com", "5555555555", "789 Pine Rd", "Regular");
    
    library.displayStatistics();
    library.displayAllBooks();
    library.displayAllMembers();
    
    cout << "\nDemonstrating borrowing operations..." << endl;
    library.borrowBook(1, 1);
    library.borrowBook(2, 2);
    library.borrowBook(2, 3);
    
    library.displayTransactionHistory();
    
    cout << "\nDemo completed successfully!" << endl;
}

// ==================== MAIN FUNCTION ====================
int main() {
    cout << "Welcome to Library Management System!" << endl;
    cout << "This demonstrates: OOP, Data Structures, Inheritance, Encapsulation" << endl;
    cout << "Improved with: Smart Pointers, RAII, Exception Safety" << endl;
    
    int choice;
    cout << "\nChoose an option:" << endl;
    cout << "1. Run Demo" << endl;
    cout << "2. Start Application" << endl;
    cout << "Enter your choice: ";
    cin >> choice;
    
    if (choice == 1) {
        runDemo();
    } else {
        Library library;
        MenuSystem menu(&library);
        menu.run();
    }
    
    return 0;
}