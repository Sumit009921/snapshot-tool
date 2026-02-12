# Lightweight File Change Detection System in C

A minimal, journal-safe Linux user-space C program that tracks file system changes through snapshot comparison. Detects **ADDED**, **DELETED**, and **MODIFIED** files efficiently using POSIX system calls.

## Overview

This project demonstrates core systems programming concepts:
- **Directory traversal**: `opendir()` / `readdir()` recursion
- **File metadata extraction**: `stat()` system call
- **Snapshot-based change detection**: Efficient file difference computation
- **Minimal resource footprint**: No external dependencies

**Use Cases:**
- Integrity monitoring for configuration files
- Detecting unauthorized file modifications
- Audit logging for sensitive directories
- Educational reference for systems programming

## Features

- **Recursive directory scanning** with POSIX system calls
- **Snapshot format**: `path|size|mtime` (plaintext, machine-readable)
- **Change detection**: Identifies new, deleted, and modified files
- **Zero external dependencies**: Pure C using only POSIX APIs
- **Minimal overhead**: Suitable for embedded and resource-constrained systems

## Architecture

### Core Components
