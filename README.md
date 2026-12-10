# DataVault

**DataVault** is a lightweight command-line database engine built from scratch using C++. It focuses on understanding database fundamentals, command parsing, CRUD operations, file persistence, and structured data formatting.

## Features

- **INSERT:** Add records using key-value pairs.
- **SELECT ALL:** Display all records in a formatted table.
- **SELECT WHERE:** Retrieve records matching a condition.
- **UPDATE WHERE:** Update fields in matching records.
- **DELETE WHERE:** Delete records matching a condition.
- **File Persistence:** Automatically load data on startup and save it on exit.
- **Dynamic Table Formatting:** Automatically adjusts column widths.
- **Input Validation:** Handles malformed commands and invalid key-value pairs.
- **HELP:** Display supported commands.
- **Case-insensitive Commands:** Accept uppercase and lowercase commands.

## Technologies Used

- C++
- STL (Vectors, Maps, Sets)
- String Streams
- File Handling (`fstream`)

## Getting Started

### Prerequisites
- G++ compiler
- C++17 or later

### Clone the Repository

```bash
git clone https://github.com/AlphaKartik007/DataVault.git
cd DataVault
```

### Compile

Run from the project root:

```bash
g++ -std=c++17 src/main.cpp src/parser.cpp src/database.cpp src/formatter.cpp src/commands/commandHandler.cpp -o DataVault.exe
```

### Run

**Windows:**
```powershell
.\DataVault.exe
```

**Linux/macOS:**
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
| `HELP` | Show available commands |
| `QUIT` | Save data and exit |

### Example

```text
INSERT name=Rahul age=21 city=Delhi
Record inserted successfully.

SELECT ALL

UPDATE WHERE name=Rahul SET age=22

DELETE WHERE name=Rahul

QUIT
```

## Data Persistence

DataVault stores records in `data/datavault.db`.

Each line represents one record, with fields separated by semicolons and key-value pairs separated by equals signs.

Example:

```text
name=asha;age=21;city=delhi
name=rahul;age=22;city=noida
```

- Existing records are automatically loaded when the application starts.
- Updated data is automatically saved when the application exits.
- Field values currently cannot contain spaces, semicolons, or equals signs.

## Author

**Kartik Chaudhary**

GitHub: [AlphaKartik007](https://github.com/AlphaKartik007)

---

*Built as a learning project to explore database fundamentals and strengthen C++ programming skills.*