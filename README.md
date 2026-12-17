# MiniDatabase

A lightweight relational database engine built from scratch in **C++20** to understand how database systems work internally.

MiniDatabase is an educational database engine focused on implementing core database concepts from the ground up instead of relying on an existing database engine.

---

## 🎯 Goal

The goal of MiniDatabase is to understand and implement the internal components of a relational database system step by step.

The project follows an industry-style development workflow:

```text
Requirement
    ↓
Architecture
    ↓
Implementation
    ↓
Testing
    ↓
Integration
    ↓
Optimization
```

---

## 🚀 Current Status

🚧 **Under Active Development**

The project has progressed from an in-memory relational model to a page-based storage architecture with buffer management and a functional B+ Tree indexing layer.

### Implemented

- ✅ Project architecture and CMake setup
- ✅ Core relational data model
- ✅ Data types and values
- ✅ Columns and schemas
- ✅ Rows and tables
- ✅ Database/catalog management
- ✅ SQL lexer
- ✅ SQL parser
- ✅ Abstract Syntax Tree (AST)
- ✅ Basic query execution
- ✅ CREATE TABLE
- ✅ INSERT
- ✅ SELECT
- ✅ Disk manager
- ✅ Page-based storage
- ✅ Record abstraction
- ✅ Buffer manager
- ✅ Buffer frame management
- ✅ Page caching
- ✅ Dirty-page handling
- ✅ Page eviction
- ✅ B+ Tree index
- ✅ B+ Tree leaf nodes
- ✅ B+ Tree internal nodes
- ✅ Leaf splitting
- ✅ Internal node splitting
- ✅ Parent propagation
- ✅ B+ Tree page serialization
- ✅ B+ Tree storage integration with BufferManager
- ✅ Automated B+ Tree tests
- ✅ Storage integration tests

---

## 🏗️ Architecture

The current architecture is designed in layers:

```text
                         MiniDatabase
                              │
                              ▼
                        SQL Layer
                    ┌─────────┴─────────┐
                    │                   │
                 Lexer                Parser
                    │                   │
                    └─────────┬─────────┘
                              ▼
                             AST
                              │
                              ▼
                       Query Executor
                              │
                 ┌────────────┴────────────┐
                 │                         │
              Catalog                 Storage Engine
                 │                         │
          ┌──────┴──────┐          ┌───────┴────────┐
          │             │          │                │
       Database       Table      Buffer          Index
       /Schema        /Row      Manager         Manager
                                  │                │
                                  ▼                ▼
                                Pages          B+ Tree
                                  │                │
                                  └───────┬────────┘
                                          ▼
                                     Page Storage
                                          │
                                          ▼
                                     Disk Manager
                                          │
                                          ▼
                                  Local Database File
```

---

## 💾 Storage Architecture

MiniDatabase uses a page-based storage architecture.

```text
B+ Tree Node
     ↓
Serialization
     ↓
4096-byte Page
     ↓
Buffer Manager
     ↓
Page Manager
     ↓
Disk Manager
     ↓
Local Database File
```

The current page size is:

```text
4096 bytes
```

The buffer manager provides an in-memory cache for database pages and handles:

- Page fetching
- Page caching
- Pinning
- Unpinning
- Dirty pages
- Page flushing
- Page eviction

---

## 🌳 B+ Tree Index

MiniDatabase currently contains a functional in-memory B+ Tree implementation with storage integration.

Implemented functionality includes:

- Integer index keys
- Record ID mapping
- Leaf nodes
- Internal nodes
- Sorted insertion
- Duplicate-key detection
- Leaf splitting
- Internal node splitting
- Parent propagation
- Leaf sibling links
- Page serialization
- Page deserialization
- BufferManager integration
- Persistent page storage

Conceptually:

```text
             Root
              │
        ┌─────┴─────┐
        ▼           ▼
    Internal     Internal
      │              │
   ┌──┴──┐        ┌──┴──┐
   ▼     ▼        ▼     ▼
  Leaf  Leaf     Leaf  Leaf
   │     │        │     │
   ▼     ▼        ▼     ▼
 Records Records Records Records
```

The B+ Tree storage layer converts nodes into database pages before passing them to the buffer manager.

---

## 🧱 Core Components

### Data Model

The relational model currently contains:

```text
Database
   ↓
Table
   ↓
Schema
   ↓
Column
   ↓
Row
   ↓
Value
```

Supported data types currently include:

- `INT`
- `STRING`

---

### SQL Layer

The SQL layer currently supports lexical analysis and parsing for:

```sql
CREATE TABLE
INSERT INTO
SELECT
```

Example:

```sql
CREATE TABLE users (
    id INT,
    name STRING,
    age INT
);
```

```sql
INSERT INTO users VALUES (1, 'Rishabh', 21);
```

```sql
SELECT id, name, age FROM users;
```

---

### Disk Manager

Responsible for low-level database file operations.

Responsibilities include:

- Creating database files
- Reading bytes
- Writing bytes
- Random-access file operations
- File-size management

---

### Page Manager

Provides page-level access over the disk manager.

Current page size:

```text
4096 bytes
```

---

### Buffer Manager

Provides an in-memory page cache.

Responsibilities include:

- Fetching pages
- Caching pages
- Pin/unpin operations
- Dirty-page tracking
- Page flushing
- Page eviction
- Buffer pool management

---

### B+ Tree Storage

B+ Tree nodes are serialized into database pages.

```text
BPlusTreeNode
      ↓
BPlusTreePage
      ↓
Page
      ↓
BufferManager
      ↓
PageManager
      ↓
DiskManager
```

This separation keeps the indexing logic independent from low-level disk management.

---

## 🧪 Testing

MiniDatabase follows a test-driven development approach for individual components.

Current tests cover areas such as:

- Data model
- SQL lexer
- SQL parser
- Query execution
- Disk storage
- Page management
- Buffer manager
- B+ Tree insertion
- B+ Tree searching
- B+ Tree splitting
- Internal node propagation
- B+ Tree serialization
- B+ Tree storage integration

Tests are implemented as C++ executables and are built through CMake.

Example:

```bash
cmake -S . -B build
cmake --build build
./build/b_plus_tree_tests
```

---

## 📁 Project Structure

```text
minidatabase/
│
├── CMakeLists.txt
├── README.md
├── .gitignore
│
├── data/
│   └── local database files
│
├── include/
│   └── minidatabase/
│       ├── catalog/
│       ├── common/
│       ├── execution/
│       ├── index/
│       ├── parser/
│       └── storage/
│
├── src/
│   ├── catalog/
│   ├── common/
│   ├── execution/
│   ├── index/
│   ├── parser/
│   ├── storage/
│   └── main.cpp
│
└── tests/
```

---

## 🛠️ Technology

- **C++20**
- **CMake**
- **Git**
- **STL**
- **Local file storage**

---

## 🔬 Engineering Principles

MiniDatabase is being developed with the following principles:

- **Modular architecture**
- **Clear separation of responsibilities**
- **RAII-based resource management**
- **STL-based implementation**
- **C++20**
- **Unit testing**
- **Incremental development**
- **Disk-backed storage**
- **Explicit error handling**
- **Reproducible builds**
- **Performance-aware design**

The project intentionally avoids implementing everything at once. Each database subsystem is built, tested, integrated, and committed independently.

---

## ⚠️ Project Scope

MiniDatabase is primarily an **educational database engine** designed to understand database internals.

It is not intended to replace production databases such as PostgreSQL, MySQL, SQLite, or other mature database systems.

The project prioritizes understanding:

```text
How databases work internally
        over
Building a production replacement
```

---

## 👨‍💻 Author

**Rishabh Dwivedi**

B.Tech Computer Science & Engineering

Interested in:

- Backend Engineering
- AI Engineering
- Systems Programming
- Database Internals
- Distributed Systems
- Software Engineering

GitHub: `codewithrishabh09`

LinkedIn: `rishabh-dwivedi-855857374`

---

## 📌 Project Status

🚧 **Under Active Development**

MiniDatabase is being built incrementally from the ground up, with each subsystem implemented, tested, integrated, and documented before moving to the next stage.