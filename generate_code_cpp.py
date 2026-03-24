#!/usr/bin/env python3
import os

def generate_code_cpp():
    # Read the header file
    with open('src/include/int2048.h', 'r') as f:
        header_content = f.read()

    # Remove #pragma once from header
    header_content = header_content.replace('#pragma once\n', '')

    # Read the implementation file
    with open('src/int2048.cpp', 'r') as f:
        impl_content = f.read()

    # Remove the #include "int2048.h" line from implementation
    lines = impl_content.split('\n')
    filtered_lines = []
    for line in lines:
        if '#include "int2048.h"' not in line:
            filtered_lines.append(line)

    impl_content = '\n'.join(filtered_lines)

    # Combine header and implementation
    combined = header_content + '\n' + impl_content

    # Write to code.cpp
    with open('code.cpp', 'w') as f:
        f.write(combined)

    print("Generated code.cpp successfully")

if __name__ == "__main__":
    generate_code_cpp()