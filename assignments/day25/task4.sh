#!/usr/bin/env bash

count_lines() {
    file="$1"

    if [ -f "$file" ]; then
        lines=$(awk 'END {print NR}' "$file")
        echo "File: $file has $lines lines"
    else
        echo "File: $file does not exist"
    fi
}

files=("file1.txt" "file2.txt" "file3.txt")

for f in "${files[@]}"; do
    count_lines "$f"
done