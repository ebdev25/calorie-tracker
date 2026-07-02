#!/usr/bin/env bash

outfile="cmake_tree_dump.txt"

echo "# CMake Project Dump" > "$outfile"
echo "# Generated: $(date)" >> "$outfile"
echo >> "$outfile"

find . -type f -name "CMakeLists.txt" \
    -not -path "./build/*" \
    -not -path "./.git/*" \
    | sort | while read -r file; do

    echo "----------------------------------------" >> "$outfile"
    echo "FILE: $file" >> "$outfile"
    echo "----------------------------------------" >> "$outfile"
    echo '```cmake' >> "$outfile"
    cat "$file" >> "$outfile"
    echo '```' >> "$outfile"
    echo >> "$outfile"

done

echo "Saved to $outfile"
