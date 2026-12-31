Inventory Management System (C)

Description
A console-based inventory management system written in C.
This program allows users to:
- Add items
- View items
- Search items
- Update items
- Delete items
- Calculate total value
- Save and load data from file


Concepts Used

- Structures
- Dynamic Memory (malloc, realloc)
- File Handling
- Functions
- Arrays and Strings


How to Run
Compile:
gcc Inventory_Management_System.c -o app

Run:
./app


File Storage
- Data is stored in "data.txt"

Tests

Run the test script:

    ./run_tests.sh

It needs only bash and gcc. It compiles Inventory_Management_System.c with -Wall -Wextra -std=c11, then tests add, view, update, delete, save, reload after restart, end of input and invalid menu input. It prints one PASS or FAIL line and exits non-zero if a test fails. The tests run in a temporary folder, so data.txt in the repo is not changed.
