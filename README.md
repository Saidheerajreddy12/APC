# 🧮 Arbitrary Precision Calculator

This project implements an **Arbitrary Precision Calculator** using **Doubly Linked Lists in C**, enabling arithmetic operations on integers of virtually unlimited size. Since standard data types have storage limitations, each digit is stored in a node of a doubly linked list, allowing the calculator to process very large numbers efficiently.

---

## 📌 Features

- 🔹 Supports arbitrary-length integers
- 🔹 Handles positive and negative numbers
- 🔹 Addition (`+`)
- 🔹 Subtraction (`-`)
- 🔹 Multiplication (`x`)
- 🔹 Division (`/`)
- 🔹 Proper sign handling
- 🔹 Leading zero removal
- 🔹 Dynamic memory allocation
- 🔹 Modular and reusable code design

---

## ⚙️ Tech Stack

| Component | Technology |
|------------|------------|
| Language | C |
| Data Structure | Doubly Linked List |
| Concepts | Dynamic Memory Allocation, Pointers |
| Operations | Addition, Subtraction, Multiplication, Division |
| Platform | Linux |

---

## 🧠 How It Works

| Operation | Input | Output |
|------------|--------|---------|
| Addition | Large Integer + Large Integer | Sum |
| Subtraction | Large Integer - Large Integer | Difference |
| Multiplication | Large Integer × Large Integer | Product |
| Division | Large Integer ÷ Large Integer | Quotient |

Each digit of a number is stored as a node in a doubly linked list, enabling digit-by-digit arithmetic similar to manual calculations.

---

## 📂 Project Structure

```text
Arbitrary-Precision-Calculator/
│
├── main.c
├── addition.c
├── subtraction.c
├── multiplication.c
├── division.c
├── list_operations.c
├── header.h
└── README.md
```

---

## 🚀 Usage

### 🔸 Compilation

```bash
gcc *.c -o apc
```

---

### 🔸 Execution

```bash
./apc
```

Examples:

```bash
./apc 4321 + 123456
```

```bash
./apc -99999999 x 88888888
```

```bash
./apc 123456789012345 / 12345
```

---

## 📌 Input Validation

The calculator validates:

- Correct number of arguments
- Valid integer operands
- Optional '+' or '-' sign
- Valid operators

Supported Operators:

```text
+
-
x
/
```

Invalid inputs are rejected with appropriate error messages.

---

## 📌 Sample Output

### Addition

```text
RESULT

4321 + 123456 = 127777
```

### Multiplication

```text
RESULT

99999 x 99999 = 9999800001
```

### Division

```text
RESULT

123456789 / 123 = 1003713
```

---

## 🎯 Key Concepts Demonstrated

- Doubly Linked Lists
- Dynamic Memory Allocation
- Pointer Manipulation
- Large Integer Arithmetic
- Algorithm Design
- Modular Programming
- Sign Handling
- Memory Management

---

## 📚 What I Learned

- Implementation of Doubly Linked Lists
- Handling large numbers beyond data type limits
- Dynamic memory management using malloc()
- Arithmetic algorithm design
- Modular software development
- Efficient data representation

---

## 📎 Future Enhancements

- ✔ Modulo Operation (%)
- ✔ Exponentiation Support
- ✔ Floating Point Precision
- ✔ Optimized Division Algorithm
- ✔ Expression Evaluation
- ✔ Unit Testing Framework

---

## 👨‍💻 Author

**Sai Dheeraj Reddy**

- Embedded Systems & Software Developer
- C | C++ | Data Structures | Linux
- GitHub: https://github.com/Saidheerajreddy12
- LinkedIn: https://www.linkedin.com/in/sai-dheeraj-reddy-bobba-a19863316

---

⭐ If you found this project useful, consider giving it a star.
