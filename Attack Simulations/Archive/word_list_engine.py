import itertools

def generate_passwords(length, char_sets, fixed_positions, output_file):
    """
    Generate all valid passwords based on the user input and save them to a file.

    :param length: Length of the password.
    :param char_sets: Dictionary with the character sets for each position.
    :param fixed_positions: List of fixed positions with characters.
    :param output_file: File to save the generated passwords.
    """
    # Initialize the password template with placeholders
    template = [''] * length

    # Set fixed characters in their specified positions
    for pos, char in fixed_positions.items():
        template[pos] = char

    # Generate all possible combinations for the positions without fixed characters
    positions_to_fill = [i for i in range(length) if template[i] == '']

    # Generate all combinations of characters for the free positions
    options = []
    for pos in positions_to_fill:
        if pos in char_sets:
            options.append(char_sets[pos])
        else:
            options.append([''])  # If no set specified, no options

    # Generate all combinations based on options
    all_combinations = itertools.product(*options)

    # Fill in the template with the generated combinations and write to file
    with open(output_file, 'w') as file:
        for combo in all_combinations:
            for idx, val in zip(positions_to_fill, combo):
                template[idx] = val
            file.write(''.join(template) + '\n')

def get_user_input():
    """
    Get user input for generating passwords.
    """
    length = int(input("Enter the length of the password: "))

    # Initialize empty dictionary to hold character sets
    char_sets = {}
    fixed_positions = {}

    print("Enter character sets for each position (e.g., 1: 'abc', 2: '123', 4: '@#', etc.)")
    for i in range(length):
        char_set = input(f"Enter character set for position {i+1} (leave empty for no restriction): ")
        if char_set:
            char_sets[i] = list(char_set)

    print("\nEnter fixed characters for specific positions (e.g., 2: 'a', 5: '1', etc.)")
    while True:
        fixed_input = input("Enter position and fixed character (e.g., 2: 'a', or press Enter to finish): ")
        if not fixed_input:
            break
        pos, char = fixed_input.split(":")
        fixed_positions[int(pos)-1] = char.strip()

    output_file = input("Enter the name of the output file (e.g., passwords.txt): ")
    return length, char_sets, fixed_positions, output_file

if __name__ == "__main__":
    # Get user input
    length, char_sets, fixed_positions, output_file = get_user_input()

    # Generate and save all possible passwords based on user input
    generate_passwords(length, char_sets, fixed_positions, output_file)

