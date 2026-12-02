# P35 - Warehouse Inter-Branch Stock Transfer Register

A console-based C++ program that moves stock between two warehouse branches (Jaipur and Jodhpur). It validates every transfer, reports errors using exceptions, keeps a log of all attempts and prints transfer statistics.

Built as part of the **Object Oriented Programming Lab (Section B)** project.

## Problem Statement
Two warehouse branches keep their own private stock. Items must be moved from one branch to the other in either direction. A transfer must be rejected if the item code is unknown, the source branch does not have enough stock, or the quantity is above the transfer limit. The program also keeps shared statistics of all transfers.

## OOP Concepts Used
| Concept | Where it is used |
|---|---|
| **Friend functions** | `transferstock()` is a friend of both `BranchA` and `BranchB`, so it can access the private stock of both branches |
| **Static members** | `TransferStats` keeps shared counters (`success`, `failed`, `qty`) and a static function `print()` |
| Function overloading | `transferstock()` and `runTransfer()` each have two versions (A to B and B to A) |
| Classes and objects | `BranchA`, `BranchB`, `TransferStats`, `TransferRecord`, `StockException` |
| Constructors | Branch constructors set the name and start with 0 items; `TransferRecord` has a default and a parameterised constructor |
| Exception handling | `StockException` is thrown by `transferstock()` and caught in `runTransfer()` |
| Array of objects | `Item items[]` inside each branch and `TransferRecord logs[]` for the transfer log |
| Encapsulation | Stock data is private and accessed only through member functions or friend functions |

## Features
- View the stock of each branch
- Transfer stock from Jaipur to Jodhpur and from Jodhpur to Jaipur
- If the destination branch does not have the item, it is created automatically
- Transfer limit of 100 units per transfer
- Errors handled with exceptions:
  - quantity must be greater than zero
  - transfer limit exceeded
  - item code not found in source branch
  - not enough stock in source branch
  - destination branch is full
- Transfer log showing success or failure with the reason
- Statistics: successful transfers, failed transfers and total units moved
- Input validation: letters typed instead of numbers are rejected without crashing

## Project Structure
```
.
├── main.cpp      # complete source code
└── README.md     # project description
```

## Classes
| Class / Structure | Purpose |
|---|---|
| `Item` (struct) | One stock line: code, name, qty |
| `BranchA`, `BranchB` | Private stock array, `addItem()`, `display()`, `getName()` |
| `StockException` | Stores the error message that is thrown |
| `TransferStats` | Static counters and static `print()` function |
| `TransferRecord` | One line of the transfer log |

## Functions
| Function | Purpose |
|---|---|
| `transferstock()` | Friend function that validates and moves the stock (two overloaded versions) |
| `runTransfer()` | Calls `transferstock()` inside `try/catch` and writes the log |
| `addLog()` / `showLog()` | Save and display transfer records |
| `readInt()` | Reads a number safely from the user |

## How to Compile and Run
Requires a C++ compiler such as `g++`.

```
g++ main.cpp -o p35
./p35
```

On Windows PowerShell, run it with `.\p35.exe`.

## Menu
```
===== WAREHOUSE STOCK TRANSFER REGISTER =====
1. Show stock of Jaipur
2. Show stock of Jodhpur
3. Transfer Jaipur -> Jodhpur
4. Transfer Jodhpur -> Jaipur
5. Show transfer log
6. Show statistics
0. Exit
```

## Starting Stock
| Branch | Code | Item | Qty |
|---|---|---|---|
| Jaipur | 101 | Steel Rods | 500 |
| Jaipur | 102 | Cement Bags | 300 |
| Jaipur | 103 | Paint Buckets | 80 |
| Jodhpur | 101 | Steel Rods | 120 |
| Jodhpur | 104 | Floor Tiles | 400 |

## Sample Run
Transfers entered: 101 x 50 (A to B), 104 x 100 (B to A), 102 x 150 (A to B), 999 x 10 (A to B).

```
Stock transferred successfully
Stock transferred successfully
Error: Transfer limit exceeded (max 100 per transfer)
Error: Item code not found in source branch

--- Transfer Log ---
1. Jaipur -> Jodhpur  item 101  qty 50  SUCCESS  (Transfer completed)
2. Jodhpur -> Jaipur  item 104  qty 100  SUCCESS  (Transfer completed)
3. Jaipur -> Jodhpur  item 102  qty 150  FAILED  (Transfer limit exceeded (max 100 per transfer))
4. Jaipur -> Jodhpur  item 999  qty 10  FAILED  (Item code not found in source branch)

--- Transfer Statistics ---
Successful : 2
Failed     : 2
Units moved: 150
```

## How a Transfer Works
1. Check that the quantity is above zero and not above the transfer limit.
2. Find the item code in the source branch (error if not found).
3. Check that the source has enough stock (error if not).
4. Find the item in the destination branch. If it is missing, create it with quantity 0.
5. Subtract the quantity from the source and add it to the destination.
6. Update the statistics and write the log.

## Possible Improvements
- Save the stock and the transfer log to a file
- Merge the two similar `transferstock()` functions into one shared helper
- Add more than two branches

## Author
Himanshu Rawal
OOP Lab - Section B, Project P35
