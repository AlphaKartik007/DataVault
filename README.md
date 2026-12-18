# DataVault

**DataVault** is a lightweight command-line database engine built from scratch using C++. It focuses on understanding database fundamentals, command parsing, CRUD operations, file persistence, indexing, and structured data formatting.

## Features

- **INSERT:** Add records using key-value pairs.
- **SELECT ALL:** Display all records in a formatted table.
- **SELECT WHERE:** Retrieve records matching a condition.
- **UPDATE WHERE:** Update fields in matching records.
- **DELETE WHERE:** Delete records matching a condition.
- **Indexing:** Speed up searches using indexes on selected fields.
- **INDEX:** Create an index on a field at runtime.
- **File Persistence:** Automatically load data on startup and save it on exit.
- **Dynamic Table Formatting:** Automatically adjusts column widths.
- **Input Validation:** Handles malformed commands and invalid key-value pairs.
- **HELP:** Display supported commands.
- **Case-insensitive Commands:** Accept uppercase and lowercase commands.

## Technologies Used

- C++
- STL (Vectors, Maps, Sets, Unordered Maps)
- String Streams
- File Handling (`fstream`)
- Chrono (Performance Testing)

## Getting Started

### Prerequisites

- G++ compiler
- C++17 or later
- GNU Make (optional, for using the Makefile)

### Clone the Repository

```bash
git clone https://github.com/AlphaKartik007/DataVault.git
cd DataVault
```

### Compile

Using G++:

```bash
g++ -std=c++17 src/main.cpp src/parser.cpp src/database.cpp src/formatter.cpp src/commands/commandHandler.cpp -o DataVault.exe
```

Alternatively, if GNU Make is installed:

```bash
make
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

**Linux/macOS:** (compile using the appropriate executable name)

```bash
./DataVault
```

## Supported Commands

| Command | Description |
|---|---|
| `INSERT key=value ...` | Insert a new record |
| `SELECT ALL` | Display all records |
| `SELECT WHERE key=value` | Retrieve matching records |
| `UPDATE WHERE key=value SET key=value` | Update matching records |
| `DELETE WHERE key=value` | Delete matching records |
| `INDEX field` | Create an index on a field |
| `HELP` | Show available commands |
| `QUIT` | Save data and exit |

### Example

```text
INSERT name=Rahul age=21 city=Delhi

SELECT ALL

INDEX name
SELECT WHERE name=Rahul

UPDATE WHERE name=Rahul SET age=22

DELETE WHERE name=Rahul

QUIT
```

## Data Persistence

DataVault stores records in `data/dataVault.db`.

Each line represents one record, with fields separated by semicolons and key-value pairs separated by equals signs.

Example:

```text
name=asha;age=21;city=delhi
name=rahul;age=22;city=noida
```

- Existing records are automatically loaded when the application starts.
- Updated data is automatically saved when the application exits.
- Field values currently cannot contain spaces, semicolons, or equals signs.

## Indexing and Performance

DataVault uses indexes to make searches faster. Instead of checking every record, it can directly find records using the selected field's index. If a field has no index, it uses a normal search.

Indexes are maintained when records are inserted, updated, or deleted.

### Benchmark Results

Tested with 50,000 records and 100 search repetitions.

| Search Method | Execution Time |
|---|---:|
| Linear Search | 2970.33 ms |
| Indexed Search | 0.1212 ms |

**Measured speedup: 24,507.7x**

The benchmark compares the time taken by both search methods on the same dataset.

## Author

**Kartik Chaudhary**

GitHub: [AlphaKartik007](https://github.com/AlphaKartik007)

---

*Built as a learning project to explore database fundamentals and strengthen C++ programming skills.*