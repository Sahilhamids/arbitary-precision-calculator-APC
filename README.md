<div align="center">

<img src="https://readme-typing-svg.demolab.com?font=Fira+Code&weight=600&size=24&pause=1000&color=38BDF8&center=true&vCenter=true&width=900&lines=Arbitrary+Precision+Calculator+(APC);Big+Integer+Arithmetic+in+C;Addition+%7C+Subtraction+%7C+Multiplication+%7C+Division" alt="Arbitrary Precision Calculator" />

![C](https://img.shields.io/badge/Language-C-00599C?style=for-the-badge&logo=c&logoColor=white)
![Data Structure](https://img.shields.io/badge/Data_Structure-Doubly_Linked_List-38BDF8?style=for-the-badge)
![Build](https://img.shields.io/badge/Build-Makefile-brightgreen?style=for-the-badge)

[Overview](#-overview) • [How It Works](#-how-it-works) • [Digit by Digit](#-the-arithmetic-digit-by-digit) • [Build & Run](#%EF%B8%8F-build--run)

</div>

---

## ✨ Overview

**APC** is a command-line calculator written in C for integers larger than the 64-bit limit of `long long`. Digits are stored in 4-digit chunks, one per node, of a **doubly linked list**, so number size is limited only by available memory.

## 🚀 Features

| Operation | Operator | Highlights |
|---|:---:|---|
| Addition | `+` | Carry propagation |
| Subtraction | `-` | Borrow propagation, negative results |
| Multiplication | `x` | Partial-product accumulation |
| Division | `/` | Long division |

Positive and negative operands are supported.

## 🧠 How It Works

Each node holds a chunk of up to **4 digits** (0 to 9999). The string is cut from the right:

<div align="center"><img src="assets/list_build.svg" alt="987654321 becomes 9, 8765, 4321" width="760"/></div>

Inner chunks must be printed with `%04d`, so that `0368` does not turn into `368`.

### Operations on the lists

#### Addition: `987654321 + 56789999`
<div align="center"><img src="assets/list_add.svg" alt="Result 1044444320" width="760"/></div>

#### Subtraction: `987654321 - 56789999`
<div align="center"><img src="assets/list_sub.svg" alt="Result 930864322" width="760"/></div>

#### Multiplication: `12345678 x 20003`
<div align="center"><img src="assets/list_mul.svg" alt="Result 246950597034" width="760"/></div>

#### Division: `987654321 / 1234`
<div align="center"><img src="assets/list_div.svg" alt="Quotient 800368, remainder 209" width="760"/></div>

Addition, subtraction and multiplication insert each new result node at the **head**. Division inserts quotient nodes at the **tail**. The division example uses a single-node divisor.

## 🎬 The Arithmetic, Digit by Digit

### ➕ Addition: `9876 + 457`
<div align="center"><img src="assets/addition.svg" alt="9876 + 457 = 10333, carried digit by digit" width="760"/></div>

### ➖ Subtraction: `5002 - 1789`
<div align="center"><img src="assets/subtraction.svg" alt="5002 - 1789 = 3213, with borrowing" width="760"/></div>

### ✖️ Multiplication: `234 x 56`
<div align="center"><img src="assets/multiplication.svg" alt="234 x 56 = 13104, using partial products" width="760"/></div>

### ➗ Division: `9876 / 25`
<div align="center"><img src="assets/division.svg" alt="9876 / 25 = 395 remainder 1, using long division" width="760"/></div>

## 📁 Project Structure

```text
APC/
├── apc.h             # Structs, macros and prototypes
├── main.c            # Argument parsing and operation dispatch
├── addition.c
├── subtraction.c
├── multiplication.c
├── division.c
├── assets/           # README animations
└── Makefile
```

## 🛠️ Build & Run

```bash
make
./apc <operand1> <operator> <operand2>
```

```bash
./apc 999999999999999999999999 + 1
./apc 1000000000000000000000 - 999999999999999999999
./apc 12345678901234567890 x 98765432109876543210
./apc 100000000000000000000 / 25
```

> Multiplication uses `x` because the shell expands an unquoted `*` into file names.

Clean build files:

```bash
make clean
```
