# Personal Diary Management System (C)

A menu-driven **Personal Diary Management System** implemented in **C**, designed to demonstrate the practical use of **Data Structures and Algorithms**.

This project allows users to securely maintain diary entries with features such as add, update, delete, search, sort, and undo operations. It is built as part of my DSA learning journey and focuses on correctness, clarity, and real-world applicability.

---

## 📌 Project Overview

The Personal Diary System helps users:
- Store daily diary entries with dates
- Search entries efficiently
- Maintain entries in sorted order
- Undo recent actions
- Protect access using a password

The project uses **linked lists, stacks, and sorting algorithms**, making it a strong example of applying DSA concepts in C.

---

## ✨ Features

- 🔐 Password-protected access
- ➕ Add new diary entries
- 👀 View all diary entries
- ✏️ Update existing entries
- ❌ Delete entries
- 🔍 Search entries by keyword
- 📅 Search entries within a date range
- 📊 Sort diary entries by date (Merge Sort)
- ↩️ Undo last action (using Stack)
- 🕒 Displays date and content clearly

---

## 📂 Project Structure

```markdown
Personal-Diary-Application-c-main/
├── src/          # Implementation (.c files)
├── include/      # Header files (.h files)
├── bin/          # Compiled binaries
├── build/        # Intermediate object files
├── Makefile      # Build automation script
├── README.md     # Documentation
└── LICENSE       # MIT License
```

---

## 🛠️ Data Structures Used

- **Singly Linked List** – to store diary entries dynamically  
- **Stack** – to implement undo functionality  
- **Merge Sort** – to sort entries by date  

---

## ⚙️ How to Compile and Run

### Requirements
- C Compiler (GCC recommended)
- `make` utility

### Steps
1. Open a terminal in the project folder.
2. Build the project using the Makefile:
   ```bash
   make
   ```
3. Run the compiled program:
   ```bash
   ./bin/diary
   ```
4. To clean the build files:
   ```bash
   make clean
   ```

> ℹ️ Note: The binary will be generated in the `bin/` directory.

---

## 🔐 Default Password
diary123
(You can change it directly in the source code if needed.)

---

## 🎯 Learning Outcomes

- Hands-on experience with **linked lists and stacks**
- Understanding undo operations using DSA
- Applying sorting algorithms to real data
- Writing modular, readable C code
- Building a complete mini project in C

---

## 🚀 Future Enhancements

- File handling to store diary entries permanently
- User-based login system
- Encryption for diary content
- Improved date validation
- Modular separation into multiple source files

---

## 👩‍💻 Author

**Mouthika G**  
Student | Early-stage Developer  
Focused on building strong foundations in C and Data Structures
