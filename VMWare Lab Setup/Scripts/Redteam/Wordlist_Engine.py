#!/usr/bin/env python3
"""

# ====================================================================================================
# Description   : Rule-Based Password Generator Python Script - Cybersecurity Lab
# Developer     : Sorathiya Viral (Sileosec)
# Version       : v1.0
# Date          : 10-Dec-2025
# ====================================================================================================

# Instructions

    1. Password Length
    2. Character Sets per Position (optional)

        Enter character set for position 1: ab
        Enter character set for position 2: 12  
        Enter character set for position 3: 
        Enter character set for position 4: @#

        - Leave empty = no restriction for that position
        - Example: `abc123` = ['a','b','c','1','2','3']

    3. Fixed Positions (optional)

        Enter position and fixed character (e.g., 2:a): 2:x
        Enter position and fixed character (e.g., 2:a): 

        - Format: `position:character` (1-based indexing)
        - Example: `3:A` forces position 3 to 'A'
        - Press Enter to finish

    4. Output File


# Example Scenarios

    1. PIN Generator (4 digits)

        Length: 4
        Pos1-4: 0123456789
        Fixed: none
        Output: 0000, 0001, ..., 9999 (10,000 passwords)

    2. Admin Password (8 chars)

        Length: 8
        Pos1: qwerty
        Pos2-3: 12
        Pos4-5: AB
        Pos6-8: !@#
        Fixed: 1:P
        Output: P1A!@#, P1A!@@, ..., y2B##! (varies)


## Safety Features

    + Warns for >10,000 passwords
    + Confirms for >100,000 passwords (prevents disk overflow)
    + Validates all inputs (integers, positions, formats)
    + Handles Ctrl+C gracefully


## Troubleshooting

Error: "Invalid position" → Use 1-based positions (1,2,3...)
Error: "No valid character set" → Ensure free positions have char sets
File too big? → Reduce length or char sets per position

"""

import itertools
import os
import sys

def generate_passwords(length, char_sets, fixed_positions, output_file):
    """Generate all valid passwords and save to home directory."""
    template = [''] * length
    
    # Set fixed characters
    for pos, char in fixed_positions.items():
        if 0 <= pos < length:
            template[pos] = char
        else:
            print(f"Warning: Invalid fixed position {pos+1}, skipping.")
    
    # Find positions to fill
    positions_to_fill = [i for i in range(length) if template[i] == '']
    
    # Build options and calculate total
    options = []
    total_combinations = 1
    for pos in positions_to_fill:
        if pos in char_sets and char_sets[pos]:
            options.append(char_sets[pos])
            total_combinations *= len(char_sets[pos])
        else:
            print(f"Warning: No valid character set for position {pos+1}, skipping generation.")
            return
    
    # Safety warnings
    if total_combinations > 100000:
        confirm = input(f"Warning: {total_combinations:,} passwords. Continue? (y/N): ")
        if confirm.lower() != 'y':
            print("Cancelled.")
            return
    elif total_combinations > 10000:
        print(f"Note: Generating {total_combinations:,} passwords...")
    
    # Generate and save
    home_dir = os.path.expanduser("~")
    output_path = os.path.join(home_dir, output_file)
    
    try:
        with open(output_path, 'w', encoding='utf-8') as file:
            for combo in itertools.product(*options):
                for idx, val in zip(positions_to_fill, combo):
                    template[idx] = val
                file.write(''.join(template) + '\n')
        print(f"Success: {total_combinations:,} passwords saved to {output_path}")
    except Exception as e:
        print(f"❌ File error: {e}")

def get_user_input():
    """Get validated user input."""
    # Length
    while True:
        try:
            length = int(input("Enter the length of the password: "))
            if length > 0:
                break
            print("Length must be positive.")
        except ValueError:
            print("Please enter a valid positive integer.")
    
    # Character sets
    char_sets = {}
    print("\nEnter character sets for each position (e.g., abc, 123, @#)")
    for i in range(length):
        char_set = input(f"Position {i+1} (leave empty for no restriction): ").strip()
        if char_set:
            char_sets[i] = list(char_set)
    
    # Fixed positions
    fixed_positions = {}
    print("\nEnter fixed characters (e.g., 2:a, 5:1)")
    while True:
        fixed_input = input("Position:character (Enter to finish): ").strip()
        if not fixed_input:
            break
        try:
            pos, char = fixed_input.split(":", 1)
            pos = int(pos.strip()) - 1
            if 0 <= pos < length and char.strip():
                fixed_positions[pos] = char.strip()
            else:
                print("Invalid position or empty character.")
        except ValueError:
            print("Format: position:character (e.g., 2:a)")
    
    # Output file
    while True:
        output_file = input("\nOutput filename (e.g., passwords.txt): ").strip()
        if output_file:
            break
        print("Filename cannot be empty.")
    
    return length, char_sets, fixed_positions, output_file

def main():
    """Main execution."""
    print("")
    print("Rule-Based Password Generator")
    print("═" * 50)
    print("(Press Ctrl+C to exit anytime)\n")
    
    try:
        length, char_sets, fixed_positions, output_file = get_user_input()
        generate_passwords(length, char_sets, fixed_positions, output_file)
    except KeyboardInterrupt:
        print("\n\nCancelled by user.")
    except Exception as e:
        print(f"Unexpected error: {e}")

if __name__ == "__main__":
    main()