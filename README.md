<div align="center">

<!-- Animated Typing SVG Header -->
<img src="https://readme-typing-svg.demolab.com?font=Fira+Code&weight=600&size=24&pause=1000&color=38BDF8&center=true&vCenter=true&width=900&lines=Arbitrary+Precision+Calculator+(APC);Big+Integer+Arithmetic+in+C;Addition+%7C+Subtraction+%7C+Multiplication+%7C+Division" alt="Typing SVG" />

<br/>

![C](https://img.shields.io/badge/Language-C-00599C?style=for-the-badge&logo=c&logoColor=white)
![Data Structures](https://img.shields.io/badge/Data_Structure-Doubly_Linked_List-38BDF8?style=for-the-badge)
![Build](https://img.shields.io/badge/Build-Makefile-brightgreen?style=for-the-badge)

</div>

---

## ✨ Overview

**APC (Arbitrary Precision Calculator)** is a C-based command-line calculator capable of performing arithmetic operations on arbitrarily large integers that exceed standard 64-bit integer limits (`long long int`). Each digit of a number is stored in a **Doubly Linked List**, enabling exact, overflow-free calculations.

---

## 🚀 Features

- ➕ **Addition** (`+`) — Handles positive & negative numbers, carry propagation
- ➖ **Subtraction** (`-`) — Handles borrow propagation, sign comparison, and negative results
- ✖️ **Multiplication** (`x`) — Digit-by-digit multiplication with partial-product accumulation
- ➗ **Division** (`/` & `%`) — Long division supporting quotient and remainder
- 🧠 **Dynamic Memory** — Doubly Linked List representation scales to any number of digits

---

## 📁 Project Structure

```text
APC/
├── apc.h             # Header file with structs, macros, and function prototypes
├── main.c            # CLI argument parsing and operation dispatch
├── addition.c        # Arbitrary precision addition
├── subtraction.c     # Arbitrary precision subtraction
├── multiplication.c  # Arbitrary precision multiplication
├── division.c        # Arbitrary precision division
└── Makefile          # Simple build automation
```

---

## 🛠️ Build & Run

### Using `make`
```bash
make
./apc <operand1> <operator> <operand2>
```

### Examples
```bash
# Addition
./apc 999999999999999999999999 + 1

# Subtraction
./apc 1000000000000000000000 - 999999999999999999999

# Multiplication
./apc 12345678901234567890 x 98765432109876543210

# Division
./apc 100000000000000000000 / 25
```

### Clean Build Artifacts
```bash
make clean
```
