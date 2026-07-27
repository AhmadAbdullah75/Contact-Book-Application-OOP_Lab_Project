# 📚 Contact Book Application - C++ OOP Lab Project

An advanced, feature-rich C++ console application built with Object-Oriented Programming (OOP) principles, clean 3-file modular design, inheritance, polymorphism, templates, operator overloading, and persistent storage.

---

## 🚀 Features & Modules

### 👨‍💻 Core Object-Oriented Architecture
- **Inheritance & Polymorphism**: Abstract base class `Person` with pure virtual methods (`print_details()`, `get_contact_type()`, `clone()`). Derived concrete classes include standard `Contact`, `PersonalContact` (with DOB & Relationship), and `WorkContact` (with Company Name & Job Title).
- **Generic Templates**: Custom dynamic resizable list class (`List<T>`) supporting arbitrary data types with bound checking and Rule of Three memory safety.
- **Operator Overloading**: Overloaded `==`, `!=`, `<`, `<<`, `>>`, and `=` across core domain models.
- **Memory Safety (Rule of Three)**: Full support for destructors, deep copy constructors, and assignment operators ensuring zero memory leaks.
- **3-File Architecture**: Clear separation of headers (`.h`), implementations (`.cpp`), and driver code (`main.cpp`).

---

### 🔍 Advanced Contact & Search Engine
- **Fuzzy Subsequence Matching**: Advance search functionality allowing character-level order-preserving fuzzy search across all fields (First Name, Last Name, Phone, Email, House, Street, City, Country, Group).
  - Search query `"sal"` matches `"Usman Ali"`.
  - Search query `"397"` matches `"03333907123"`.
- **Search History**: Automatic query logging reverse-sorted by Date/Time timestamps.
- **Top 5 Frequently Viewed**: Real-time tracking of contact views displaying top 5 most accessed contacts.

---

### 👥 Groups Management
- **Custom Groups**: Create, view, and delete contact groups (`Family`, `Friends`, `Work`, `Colleagues`, custom groups).
- **Group Membership**: Add and remove contacts to/from groups seamlessly.
- **Auto Cleanup**: When a contact is deleted or merged as a duplicate, its ID is automatically removed from all associated groups.

---

### 💾 Data Persistence
- **Automatic Auto-Save & Auto-Load**: All changes (contacts, groups, search history) auto-save to disk and auto-restore at application startup (`contacts.txt`, `groups.txt`, `history.txt`).
- **Manual Import/Export**: Save and load contact lists to custom file paths.

---

## 🛠️ Project File Structure

```text
├── list.h              # Generic template List<T> class
├── Address.h           # Address class header
├── Address.cpp         # Address implementation & operator overloads
├── Date.h              # Date header with auto system timestamp
├── Date.cpp            # Date implementation & operators
├── Time.h              # Time header with auto system timestamp
├── Time.cpp            # Time implementation & operators
├── Person.h            # Base abstract Person class (Inheritance)
├── Person.cpp          # Base Person implementation
├── Contact.h           # Contact, PersonalContact, WorkContact headers
├── Contact.cpp         # Contact implementation & deep copy logic
├── Group.h             # Group management class header
├── Group.cpp           # Group implementation
├── SearchHistory.h     # HistoryItem & SearchHistory headers
├── SearchHistory.cpp   # Reverse-sorted history implementation
├── ContactsBook.h      # Core engine header
├── ContactsBook.cpp    # Core engine implementation & fuzzy search
├── main.cpp            # Interactive menu-driven CLI application
├── file.txt            # Default persistence storage file
├── .gitignore          # Git ignore configuration
└── README.md           # Project documentation
```

---

## ⚙️ Compilation & Run Instructions

### Prerequisites
- GCC / MinGW g++ compiler (supporting C++17 or higher)

### Build Command
```powershell
g++ -std=c++17 -Wall -Wextra Address.cpp Date.cpp Time.cpp Person.cpp Contact.cpp Group.cpp SearchHistory.cpp ContactsBook.cpp main.cpp -o contacts_book.exe
```

### Run Command
```powershell
.\contacts_book.exe
```

---

## 📋 Interactive Menu Overview

1. **Add New Contact**: Standard, Personal (DOB, Relationship), or Work (Company, Job Title).
2. **View & Manage Contact Details**: Inspect complete details, increment view count, update fields, or delete contact.
3. **Merge Duplicate Contacts**: Detect and merge exact duplicate entries cleanly.
4. **Store To File / Load From File**: Export or import dataset from files.
5. **Print Contacts Sorted**: Sort by First Name or Last Name.
6. **Print All Contacts**: View table layout of stored contacts.
7. **Search Contacts**: Search by Name, Phone, or Address.
8. **Advanced Fuzzy Subsequence Search**: Perform character-level matching across all attributes.
9. **Display Total Count**: Output current contact count.
10. **View Search History**: Inspect reverse-sorted search logs with timestamps.
11. **View Top 5 Frequently Viewed**: View most frequently accessed contacts.
12. **Contact Groups Management**: Create groups, add/remove contacts, view contact groups, show groups.

---

## 📜 License
This project is open source and created as an Object-Oriented Programming Lab Mini Project & Extended Final Project.
