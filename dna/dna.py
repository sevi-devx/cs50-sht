import csv
import sys


def main():

    # Check for command-line usage
    if len(sys.argv) != 3:
        print("Usage: python dna.py FILENAME.csv FILENAME.txt")
        sys.exit(1)

    # Read database file into a list of dictionaries
    database = []
    with open(sys.argv[1], "r") as file:
        reader = csv.DictReader(file)
        # Store column names (STRs) excluding the first column ('name')
        strs = reader.fieldnames[1:]
        for row in reader:
            database.append(row)

    # Read DNA sequence file into a string
    with open(sys.argv[2], "r") as file:
        dna_sequence = file.read()

    # Find longest match of each STR in DNA sequence
    results = {}
    for str_name in strs:
        results[str_name] = longest_match(dna_sequence, str_name)

    # Check database for matching profiles
    for person in database:
        match = True
        for str_name in strs:
            if int(person[str_name]) != results[str_name]:
                match = False
                break

        if match:
            print(person["name"])
            return

    print("No match")


def longest_match(sequence, subsequence):
    """Returns length of longest run of subsequence in sequence."""

    # Initialize variables
    longest_run = 0
    subsequence_length = len(subsequence)
    sequence_length = len(sequence)

    # Check each character in sequence for most consecutive runs of subsequence
    for i in range(sequence_length):

        # Initialize count of consecutive runs
        count = 0

        # Check for a subsequence match in a "substring window" (starting at i)
        # If so, move window to next possible match in sequence
        # Continue moving window and incrementing count until no match
        while True:

            # Adjust substring start and end
            start = i + count * subsequence_length
            end = start + subsequence_length

            # If there is a match in the substring
            if sequence[start:end] == subsequence:
                count += 1
            else:
                break

        # Update most consecutive matches found
        longest_run = max(longest_run, count)

    # After checking for runs at each character in seq, return longest run found
    return longest_run


if __name__ == "__main__":
    main()
