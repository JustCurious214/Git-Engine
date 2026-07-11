# MiniGit - A Lightweight Git Version Control System

MiniGit is a simplified implementation of Git built from scratch in **C++** to understand the core concepts of version control systems. It recreates essential Git functionalities such as object storage, commits, branching, and repository management without relying on the Git source code or libraries.

## Features

- Initialize a new repository
- Content-addressable object storage using hashing
- Blob objects for file storage
- Tree objects for directory snapshots
- Commit creation with commit history
- Branch creation and switching
- Object retrieval (`cat-file`)
- Working tree snapshot generation (`write-tree`)
- Persistent object database

## Project Structure

```
MiniGit/
│── main.cpp
│── CLI.cpp / CLI.hpp
│── Repository.cpp / Repository.hpp
│── Storage.cpp / Storage.hpp
│── Object.hpp
│── ObjectDatabase.cpp / ObjectDatabase.hpp
│── Blob.cpp / Blob.hpp
│── Tree.cpp / Tree.hpp
│── Commit.cpp / Commit.hpp
│── Hasher.cpp / Hasher.hpp
```

## System Design

The project follows a modular architecture:

- **CLI** – Parses and executes user commands.
- **Repository** – Manages repository initialization and metadata.
- **Storage** – Handles file system operations.
- **Hasher** – Generates unique hashes for Git objects.
- **ObjectDatabase** – Stores and retrieves serialized objects.
- **Blob** – Represents file contents.
- **Tree** – Represents directory structures.
- **Commit** – Stores commit metadata and parent relationships.

## Implemented Commands

```bash
./minigit init
```

Initializes a new MiniGit repository.

```bash
./minigit hash-object <file>
```

Creates a blob object and stores it in the object database.

```bash
./minigit write-tree
```

Creates a tree object representing the current working directory.

```bash
./minigit cat-file <hash>
```

Displays the contents of an object.

```bash
./minigit commit "<message>"
```

Creates a new commit.

```bash
./minigit branch <branch-name>
```

Creates a new branch.

```bash
./minigit checkout <branch-name>
```

Switches to another branch.

## Build

Compile using any C++20 compatible compiler.

```bash
g++ -std=c++20 *.cpp -o minigit
```

Run

```bash
./minigit init
```

## Concepts Explored

- Version Control Systems
- Content Addressable Storage
- Hashing
- Object Serialization
- File System Manipulation
- Tree Data Structures
- Commit Graphs
- Branch Management
- Modular Software Design

## Future Improvements

- Merge support
- Diff generation
- Staging area
- Log command
- Restore/Reset
- Remote repositories
- Pack files
- SHA-1/SHA-256 compatible hashing
- Garbage collection

## Technologies Used

- C++20
- Object-Oriented Programming
- STL
- std::filesystem
- File Streams

## Motivation

This project was developed as a learning exercise to understand the internal architecture of Git by implementing its core mechanisms from scratch. The focus was on clean software design, modularity, and gaining hands-on experience with content-addressable storage and version control concepts.
