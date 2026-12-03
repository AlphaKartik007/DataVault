# Data Vault

**Data Vault** is a lightweight command-line database built from scratch using C++. The project focuses on understanding the fundamentals of database operations, command parsing, data storage, and structured output formatting.

## Features

- **INSERT:** Add records using key-value pairs.
- **SELECT ALL:** Display all stored records in a formatted table.
- **Dynamic Table Formatting:** Automatically adjusts column widths based on the stored data.
- **Input Validation:** Handles malformed commands, invalid key-value pairs, and duplicate keys.
- **HELP:** Display supported commands.
- **QUIT:** Exit the application.
- **Case-insensitive Commands:** Commands can be entered in uppercase or lowercase.

## Technologies Used

- C++
- STL (Standard Template Library)
- Vectors, Maps, Sets
- String Streams

## Getting Started

### Prerequisites

- A C++ compiler (G++ recommended).
- C++11 or later.

### Compilation

Clone the repository:

```bash
git clone https://github.com/AlphaKartik007/DataVault.git
cd DataVault
```

Compile the source code:

```bash
g++ main.cpp -o datavault
```

### Running the Application

On Windows:

```bash
.\datavault.exe
```

On Linux/macOS:

```bash
./datavault
```

## Supported Commands

| Command | Description |
|---|---|
| `INSERT key=value` | Insert a new record |
| `SELECT ALL` | Display all records |
| `HELP` | Show available commands |
| `QUIT` | Exit the application |

### Example

```text
INSERT name=Rahul age=21
Record inserted successfully.

INSERT name=Kartik age=22
Record inserted successfully.

SELECT ALL

+---------+-----+
| name    | age |
+---------+-----+
| Rahul   | 21  |
| Kartik  | 22  |
+---------+-----+
2 records
```

## Current Limitations

- Data is stored in memory and is lost when the application exits.
- Field values currently cannot contain spaces.
- Only the currently implemented commands are supported.

## Future Improvements

- UPDATE records
- DELETE records
- Data persistence using file storage
- More advanced query operations

## Author

**Kartik Deshwal**

GitHub: [AlphaKartik007](https://github.com/AlphaKartik007)

---

*Built as a learning project to explore database fundamentals and strengthen C++ programming skills.*