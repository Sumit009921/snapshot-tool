#!/bin/bash

echo "[1/3] Compiling..."
gcc main.c -o snapshot_tool || exit 1

echo "[2/3] Running snapshot..."
./snapshot_tool || exit 1

echo "[3/3] Snapshot saved to snapshot.txt"

