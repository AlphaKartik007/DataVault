# DataVault

**DataVault** is a lightweight command-line database engine built from scratch using C++. It focuses on understanding database fundamentals, command parsing, CRUD operations, file persistence, indexing, and structured data formatting.

## Features

- **Multiple Tables:** Create and manage multiple tables independently.
- **INSERT:** Add records using key-value pairs.
- **SELECT ALL:** Display all records in a formatted table.
- **SELECT WHERE:** Retrieve records matching a condition.
- **UPDATE WHERE:** Update fields in matching records.
- **DELETE WHERE:** Delete records matching a condition.
- **Indexing:** Speed up searches using indexes on selected fields.
- **INDEX:** Create an index on a field at runtime.
- **File Persistence:** Automatically load saved tables on startup and save data on exit.
- **Dynamic Table Formatting:** Automatically adjusts column widths.
- **Input Validation:** Handles malformed commands and invalid key-value pairs.
- **HELP:** Display supported commands.
- **Case-insensitive Commands:** Accept uppercase and lowercase commands.

## Technologies Used

- C++17
- STL (Vectors, Maps, Sets, Unordered Maps)
- String Streams
- File Handling (`fstream`)
- GNU Make

## Getting Started

### Prerequisites

- G++ compiler supporting C++17 or later
- GNU Make (for using the Makefile)

### Clone the Repository

```bash
git clone https://github.com/AlphaKartik007/DataVault.git
cd DataVault
```

### Compile

Using the provided Makefile:

```bash
make
```

Alternatively, compile manually using G++:

```bash
g++ -std=c++17 -Wall -Wextra -Isrc -Isrc/database -Isrc/table -Isrc/commands src/main.cpp src/parser.cpp src/formatter.cpp src/database/database.cpp src/table/table.cpp src/commands/commandHandler.cpp src/tests/tests.cpp -o DataVault.exe
```

### Run

**Windows:**

```powershell
.\DataVault.exe
```

Or use:

```bash
make run
```

**Linux/macOS:**

Compile with the appropriate executable name:

```bash
g++ -std=c++17 -Wall -Wextra -Isrc -Isrc/database -Isrc/table -Isrc/commands src/main.cpp src/parser.cpp src/formatter.cpp src/database/database.cpp src/table/table.cpp src/commands/commandHandler.cpp src/tests/tests.cpp -o DataVault
```

Then run:

```bash
./DataVault
```

## Supported Commands

| Command | Description |
|---|---|
| `CREATE TABLE table_name` | Create a new table |
| `USE TABLE table_name` | Select an existing table |
| `INSERT key=value ...` | Insert a new record into the active table |
| `SELECT ALL` | Display all records in the active table |
| `SELECT WHERE key=value` | Retrieve records matching a condition |
| `UPDATE WHERE key=value SET key=value` | Update matching records |
| `DELETE WHERE key=value` | Delete matching records |
| `INDEX field` | Create an index on a field in the active table |
| `HELP` | Display supported commands |
| `QUIT` | Save data and exit the application |

### Example

```text
CREATE TABLE students
USE TABLE students

INSERT name=Rahul age=21 city=Delhi
INSERT name=Aman age=22 city=Noida

SELECT ALL

INDEX name
SELECT WHERE name=Rahul

UPDATE WHERE name=Rahul SET age=22

DELETE WHERE name=Aman

QUIT
```

## Data Persistence

DataVault automatically saves and loads tables using individual `.db` files inside the `data/` directory.

For example, if two tables named `students` and `employees` exist, the directory structure will look like this:

```text
DataVault/
│
├── data/
│   ├── students.db
│   └── employees.db
│
├── src/
├── Makefile
└── README.md
```

### On-Disk Format

Each line in a `.db` file represents one record.

- Fields are separated by semicolons (`;`).
- Each field is stored as a key-value pair.
- Keys and values are separated by an equals sign (`=`).

Example contents of `students.db`:

```text
age=21;city=delhi;name=asha
age=22;city=noida;name=rahul
```

### Persistence Behavior

- Saved tables are automatically loaded when the application starts.
- Each table is saved to its corresponding `.db` file.
- Data is automatically saved when the application exits normally, including through QUIT or end-of-input (EOF).
- The `data/` directory is created automatically when saving data if it does not already exist.

**Current Format Limitations:** Field values cannot contain spaces, semicolons, or equals signs.

## Indexing

DataVault uses indexes to improve search performance.

- The `name` field is indexed by default.
- Additional indexes can be created at runtime using the `INDEX` command.
- Indexed searches use the corresponding index when available.
- If a field has no index, DataVault falls back to linear search.
- Indexes are maintained when records are inserted, updated, or deleted.

## Author

**Kartik Chaudhary**

GitHub: [AlphaKartik007](https://github.com/AlphaKartik007)

---

*Built as a learning project to explore database fundamentals and strengthen C++ programming skills.*