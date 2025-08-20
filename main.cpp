#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <chrono>
#include <sstream>

using namespace std;

// Book structure
struct Book {
    int id;
    string title;
    string author;
    string category;
    double price;
    int quantity;

    Book() : id(0), price(0.0), quantity(0) {}
    Book(int i, string t, string a, string c, double p, int q)
        : id(i), title(t), author(a), category(c), price(p), quantity(q) {
    }
};

// Sale structure
struct Sale {
    int saleId;
    int bookId;
    string bookTitle;
    int quantitySold;
    double unitPrice;
    double totalAmount;
    string date;

    Sale() : saleId(0), bookId(0), quantitySold(0), unitPrice(0.0), totalAmount(0.0) {}
    Sale(int sid, int bid, string title, int qty, double price, string d)
        : saleId(sid), bookId(bid), bookTitle(title), quantitySold(qty),
        unitPrice(price), totalAmount(qty* price), date(d) {
    }
};

// User structure
struct User {
    string username;
    string password;

    User() {}
    User(string u, string p) : username(u), password(p) {}
};

class GeniusBooksSystem {
private:
    vector<Book> books;
    vector<Sale> sales;
    vector<User> users;
    bool isLoggedIn;
    string currentUser;
    int nextBookId;
    int nextSaleId;

    // File names
    const string BOOKS_FILE = "books.txt";
    const string SALES_FILE = "sales.txt";
    const string USERS_FILE = "users.txt";

public:

    GeniusBooksSystem() : isLoggedIn(false), nextBookId(1), nextSaleId(1) {
        loadData();
        initializeDefaultUsers();
    }

    ~GeniusBooksSystem() {
        saveData();
    }

    // Initialize default users
    void initializeDefaultUsers() {
        if (users.empty()) {
            users.push_back(User("admin", "admin123"));
            users.push_back(User("staff", "staff123"));
            saveUsers();
        }
    }

    // File operations
    void loadData() {
        loadBooks();
        loadSales();
        loadUsers();
    }

    void saveData() {
        saveBooks();
        saveSales();
        saveUsers();
    }

    void loadBooks() {
        ifstream file(BOOKS_FILE);
        if (file.is_open()) {
            books.clear();
            int id, quantity;
            string title, author, category;
            double price;

            while (file >> id) {
                file.ignore();
                getline(file, title);
                getline(file, author);
                getline(file, category);
                file >> price >> quantity;
                file.ignore();

                books.push_back(Book(id, title, author, category, price, quantity));
                if (id >= nextBookId) nextBookId = id + 1;
            }
            file.close();
        }
    }

    void saveBooks() {
        ofstream file(BOOKS_FILE);
        if (file.is_open()) {
            for (const auto& book : books) {
                file << book.id << "\n"
                    << book.title << "\n"
                    << book.author << "\n"
                    << book.category << "\n"
                    << book.price << " " << book.quantity << "\n";
            }
            file.close();
        }
    }

    void loadSales() {
        ifstream file(SALES_FILE);
        if (file.is_open()) {
            sales.clear();
            int saleId, bookId, quantity;
            string title, date;
            double unitPrice, totalAmount;

            while (file >> saleId >> bookId) {
                file.ignore();
                getline(file, title);
                file >> quantity >> unitPrice >> totalAmount;
                file.ignore();
                getline(file, date);

                sales.push_back(Sale(saleId, bookId, title, quantity, unitPrice, date));
                if (saleId >= nextSaleId) nextSaleId = saleId + 1;
            }
            file.close();
        }
    }

    void saveSales() {
        ofstream file(SALES_FILE);
        if (file.is_open()) {
            for (const auto& sale : sales) {
                file << sale.saleId << " " << sale.bookId << "\n"
                    << sale.bookTitle << "\n"
                    << sale.quantitySold << " " << sale.unitPrice << " " << sale.totalAmount << "\n"
                    << sale.date << "\n";
            }
            file.close();
        }
    }

    void loadUsers() {
        ifstream file(USERS_FILE);
        if (file.is_open()) {
            users.clear();
            string username, password;

            while (getline(file, username) && getline(file, password)) {
                users.push_back(User(username, password));
            }
            file.close();
        }
    }

    void saveUsers() {
        ofstream file(USERS_FILE);
        if (file.is_open()) {
            for (const auto& user : users) {
                file << user.username << "\n" << user.password << "\n";
            }
            file.close();
        }
    }

    // Utility functions
    void clearScreen() {
    #ifdef _WIN32
       system("cls");
    #else
       system("clear");
    #endif
    }

    void pauseSystem() {
        cout << "\nPress Enter to continue...";
        cin.ignore();
        cin.get();
    }

    string getCurrentDate() {
        auto now = chrono::system_clock::now();
        auto time_t_val = chrono::system_clock::to_time_t(now);

        stringstream ss;

        #ifdef _WIN32
        // Windows-specific safe version
        struct tm timeinfo;
        if (localtime_s(&timeinfo, &time_t_val) == 0) {
            ss << put_time(&timeinfo, "%Y-%m-%d %H:%M:%S");
        }
        else {
            ss << "Date unavailable";
        }
        #else
        // POSIX-compliant systems (Linux, macOS, etc.)
        struct tm* timeinfo = localtime(&time_t_val);
        if (timeinfo != nullptr) {
            ss << put_time(timeinfo, "%Y-%m-%d %H:%M:%S");
        }
        else {
            ss << "Date unavailable";
        }
        #endif

        return ss.str();
    }

    // Authentication
    bool login() {
        string username, password;
        int attempts = 0;

        while (attempts < 3) {
            clearScreen();
            cout << "====================================\n";
            cout << "     GENIUS BOOKS - USER LOGIN\n";
            cout << "====================================\n\n";

            cout << "Username: ";
            cin >> username;
            cout << "Password: ";
            cin >> password;

            for (const auto& user : users) {
                if (user.username == username && user.password == password) {
                    isLoggedIn = true;
                    currentUser = username;
                    cout << "\nLogin successful! Welcome " << username << "!\n";
                    pauseSystem();
                    return true;
                }
            }

            attempts++;
            cout << "\nInvalid credentials! Attempts remaining: " << (3 - attempts) << "\n";
            if (attempts < 3) pauseSystem();
        }

        cout << "\nToo many failed attempts. Exiting...\n";
        return false;
    }

    void logout() {
        isLoggedIn = false;
        currentUser = "";
        cout << "\nLogged out successfully!\n";
        pauseSystem();
    }

    // Book management
    void viewBooks() {
        clearScreen();
        cout << "====================================\n";
        cout << "        AVAILABLE BOOKS\n";
        cout << "====================================\n\n";

        if (books.empty()) {
            cout << "No books available in the system.\n";
        }
        else {
            cout << setw(5) << "ID" << setw(25) << "Title" << setw(20) << "Author"
                << setw(15) << "Category" << setw(10) << "Price" << setw(8) << "Qty\n";
            cout << string(85, '-') << "\n";

            for (const auto& book : books) {
                cout << setw(5) << book.id
                    << setw(25) << book.title.substr(0, 22)
                    << setw(20) << book.author.substr(0, 17)
                    << setw(15) << book.category.substr(0, 12)
                    << setw(10) << fixed << setprecision(2) << book.price
                    << setw(8) << book.quantity << "\n";
            }
        }

        pauseSystem();
    }

    void addBook() {
        clearScreen();
        cout << "====================================\n";
        cout << "          ADD NEW BOOK\n";
        cout << "====================================\n\n";

        Book newBook;
        newBook.id = nextBookId++;

        cin.ignore();
        cout << "Enter book title: ";
        getline(cin, newBook.title);

        cout << "Enter author: ";
        getline(cin, newBook.author);

        cout << "Enter category: ";
        getline(cin, newBook.category);

        cout << "Enter price: $";
        while (!(cin >> newBook.price) || newBook.price < 0) {
            cout << "Invalid price! Please enter a positive number: $";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        cout << "Enter quantity: ";
        while (!(cin >> newBook.quantity) || newBook.quantity < 0) {
            cout << "Invalid quantity! Please enter a positive number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        books.push_back(newBook);
        saveBooks();

        cout << "\nBook added successfully with ID: " << newBook.id << "\n";
        pauseSystem();
    }

    void updateBook() {
        clearScreen();
        cout << "====================================\n";
        cout << "          UPDATE BOOK\n";
        cout << "====================================\n\n";

        if (books.empty()) {
            cout << "No books available to update.\n";
            pauseSystem();
            return;
        }

        int bookId;
        cout << "Enter Book ID to update: ";
        while (!(cin >> bookId)) {
            cout << "Invalid input! Please enter a valid Book ID: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        auto it = find_if(books.begin(), books.end(),
            [bookId](const Book& b) { return b.id == bookId; });

        if (it != books.end()) {
            cin.ignore();
            cout << "\nCurrent details:\n";
            cout << "Title: " << it->title << "\n";
            cout << "Author: " << it->author << "\n";
            cout << "Category: " << it->category << "\n";
            cout << "Price: $" << it->price << "\n";
            cout << "Quantity: " << it->quantity << "\n\n";

            cout << "Enter new title (or press Enter to keep current): ";
            string newTitle;
            getline(cin, newTitle);
            if (!newTitle.empty()) it->title = newTitle;

            cout << "Enter new author (or press Enter to keep current): ";
            string newAuthor;
            getline(cin, newAuthor);
            if (!newAuthor.empty()) it->author = newAuthor;

            cout << "Enter new category (or press Enter to keep current): ";
            string newCategory;
            getline(cin, newCategory);
            if (!newCategory.empty()) it->category = newCategory;

            cout << "Enter new price (or -1 to keep current): $";
            double newPrice;
            cin >> newPrice;
            if (newPrice >= 0) it->price = newPrice;

            cout << "Enter new quantity (or -1 to keep current): ";
            int newQuantity;
            cin >> newQuantity;
            if (newQuantity >= 0) it->quantity = newQuantity;

            saveBooks();
            cout << "\nBook updated successfully!\n";
        }
        else {
            cout << "Book with ID " << bookId << " not found!\n";
        }

        pauseSystem();
    }

    void deleteBook() {
        clearScreen();
        cout << "====================================\n";
        cout << "          DELETE BOOK\n";
        cout << "====================================\n\n";

        if (books.empty()) {
            cout << "No books available to delete.\n";
            pauseSystem();
            return;
        }

        int bookId;
        cout << "Enter Book ID to delete: ";
        while (!(cin >> bookId)) {
            cout << "Invalid input! Please enter a valid Book ID: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        auto it = find_if(books.begin(), books.end(),
            [bookId](const Book& b) { return b.id == bookId; });

        if (it != books.end()) {
            cout << "\nBook to be deleted:\n";
            cout << "ID: " << it->id << "\n";
            cout << "Title: " << it->title << "\n";
            cout << "Author: " << it->author << "\n\n";

            char confirm;
            cout << "Are you sure you want to delete this book? (y/n): ";
            cin >> confirm;

            if (confirm == 'y' || confirm == 'Y') {
                books.erase(it);
                saveBooks();
                cout << "\nBook deleted successfully!\n";
            }
            else {
                cout << "\nDeletion cancelled.\n";
            }
        }
        else {
            cout << "Book with ID " << bookId << " not found!\n";
        }

        pauseSystem();
    }

    // Sales management
    void manageSales() {
        int choice;

        do {
            clearScreen();
            cout << "====================================\n";
            cout << "       SALES MANAGEMENT\n";
            cout << "====================================\n\n";
            cout << "1. Process New Sale\n";
            cout << "2. View Sales History\n";
            cout << "3. Back to Main Menu\n\n";
            cout << "Enter your choice (1-3): ";

            while (!(cin >> choice) || choice < 1 || choice > 3) {
                cout << "Invalid choice! Please enter 1-3: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            switch (choice) {
            case 1: processNewSale(); break;
            case 2: viewSalesHistory(); break;
            case 3: break;
            }
        } while (choice != 3);
    }

    void processNewSale() {
        clearScreen();
        cout << "====================================\n";
        cout << "        PROCESS NEW SALE\n";
        cout << "====================================\n\n";

        if (books.empty()) {
            cout << "No books available for sale.\n";
            pauseSystem();
            return;
        }

        int bookId, quantity;
        cout << "Enter Book ID to sell: ";
        while (!(cin >> bookId)) {
            cout << "Invalid input! Please enter a valid Book ID: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        auto it = find_if(books.begin(), books.end(),
            [bookId](const Book& b) { return b.id == bookId; });

        if (it != books.end()) {
            cout << "\nBook found:\n";
            cout << "Title: " << it->title << "\n";
            cout << "Author: " << it->author << "\n";
            cout << "Price: $" << it->price << "\n";
            cout << "Available Quantity: " << it->quantity << "\n\n";

            if (it->quantity == 0) {
                cout << "Sorry, this book is out of stock!\n";
                pauseSystem();
                return;
            }

            cout << "Enter quantity to sell: ";
            while (!(cin >> quantity) || quantity <= 0) {
                cout << "Invalid quantity! Please enter a positive number: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            if (quantity > it->quantity) {
                cout << "Insufficient stock! Available: " << it->quantity << "\n";
                pauseSystem();
                return;
            }

            // Process sale
            Sale newSale(nextSaleId++, bookId, it->title, quantity, it->price, getCurrentDate());
            sales.push_back(newSale);

            // Update book quantity
            it->quantity -= quantity;

            saveBooks();
            saveSales();

            cout << "\n====== SALE RECEIPT ======\n";
            cout << "Sale ID: " << newSale.saleId << "\n";
            cout << "Book: " << newSale.bookTitle << "\n";
            cout << "Quantity: " << newSale.quantitySold << "\n";
            cout << "Unit Price: $" << fixed << setprecision(2) << newSale.unitPrice << "\n";
            cout << "Total Amount: $" << newSale.totalAmount << "\n";
            cout << "Date: " << newSale.date << "\n";
            cout << "===========================\n";
            cout << "\nSale processed successfully!\n";
        }
        else {
            cout << "Book with ID " << bookId << " not found!\n";
        }

        pauseSystem();
    }

    void viewSalesHistory() {
        clearScreen();
        cout << "====================================\n";
        cout << "        SALES HISTORY\n";
        cout << "====================================\n\n";

        if (sales.empty()) {
            cout << "No sales records found.\n";
        }
        else {
            cout << setw(8) << "Sale ID" << setw(8) << "Book ID" << setw(25) << "Title"
                << setw(5) << "Qty" << setw(10) << "Price" << setw(12) << "Total" << "\n";
            cout << string(70, '-') << "\n";

            double totalRevenue = 0;
            for (const auto& sale : sales) {
                cout << setw(8) << sale.saleId
                    << setw(8) << sale.bookId
                    << setw(25) << sale.bookTitle.substr(0, 22)
                    << setw(5) << sale.quantitySold
                    << setw(10) << fixed << setprecision(2) << sale.unitPrice
                    << setw(12) << sale.totalAmount << "\n";
                totalRevenue += sale.totalAmount;
            }

            cout << string(70, '-') << "\n";
            cout << setw(58) << "Total Revenue: $" << fixed << setprecision(2) << totalRevenue << "\n";
        }

        pauseSystem();
    }

    // Company details
    void viewCompanyDetails() {
        clearScreen();
        cout << "====================================\n";
        cout << "        COMPANY DETAILS\n";
        cout << "====================================\n\n";
        cout << "Company Name: GENIUS BOOKS\n";
        cout << "Address: 123 Main Street, City Center\n";
        cout << "Phone: +1-234-567-8900\n";
        cout << "Email: info@geniusbooks.com\n";
        cout << "Website: www.geniusbooks.com\n\n";
        cout << "Business Hours:\n";
        cout << "Monday - Friday: 9:00 AM - 8:00 PM\n";
        cout << "Saturday: 9:00 AM - 6:00 PM\n";
        cout << "Sunday: 10:00 AM - 4:00 PM\n\n";
        cout << "Established: 2010\n";
        cout << "CEO: John Smith\n";
        cout << "Total Books in Stock: " << books.size() << "\n";
        cout << "Total Sales Transactions: " << sales.size() << "\n";

        pauseSystem();
    }

    // Main menu
    void showMainMenu() {
        int choice;

        do {
            clearScreen();
            cout << "====================================\n";
            cout << "      GENIUS BOOKS SYSTEM\n";
            cout << "====================================\n";
            cout << "Welcome, " << currentUser << "!\n\n";
            cout << "1. View Available Books\n";
            cout << "2. Add New Book\n";
            cout << "3. Update Book Details\n";
            cout << "4. Delete Book\n";
            cout << "5. Manage Sales\n";
            cout << "6. View Company Details\n";
            cout << "7. Logout\n";
            cout << "8. Exit\n\n";
            cout << "Enter your choice (1-8): ";

            while (!(cin >> choice) || choice < 1 || choice > 8) {
                cout << "Invalid choice! Please enter 1-8: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            switch (choice) {
            case 1: viewBooks(); break;
            case 2: addBook(); break;
            case 3: updateBook(); break;
            case 4: deleteBook(); break;
            case 5: manageSales(); break;
            case 6: viewCompanyDetails(); break;
            case 7:
                logout();
                return;
            case 8:
                cout << "\nThank you for using Genius Books System!\n";
                exit(0);
            }
        } while (choice != 7 && choice != 8);
    }

    // Run the system
    /*void run() {
        clearScreen();
        cout << "====================================\n";
        cout << "    WELCOME TO GENIUS BOOKS\n";
        cout << "====================================\n\n";

        if (login()) {
            showMainMenu();
        }
    }*/

    void run() {
        clearScreen();
        cout << "====================================\n";
        cout << "    WELCOME TO GENIUS BOOKS\n";
        cout << "====================================\n\n";

        // Keep the system running until user explicitly exits
        while (true) {
            if (login()) {
                showMainMenu();
                // After logout, the loop continues and shows login again
            } else {
                // If login fails (3 attempts exceeded), exit the system
                break;
            }
        }
    }

};

// Main function
int main() {
    try {
        GeniusBooksSystem system;
        system.run();
    }
    catch (const exception& e) {
        cout << "An error occurred: " << e.what() << endl;
        return 1;
    }

    return 0;
}