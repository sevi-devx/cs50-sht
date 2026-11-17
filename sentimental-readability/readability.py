from cs50 import get_string


def main():
    # Prompt user for text input
    text = get_string("Text: ")

    letters = 0
    words = 0
    sentences = 0

    # Count letters, words, and sentences
    for char in text:
        if char.isalpha():
            letters += 1
        elif char.isspace():
            words += 1
        elif char in ['.', '!', '?']:
            sentences += 1

    # Account for the last word (since words are separated by spaces)
    words += 1

    # Calculate L and S
    L = (letters / words) * 100
    S = (sentences / words) * 100

    # Coleman-Liau index
    index = round(0.0588 * L - 0.296 * S - 15.8)

    # Output corresponding grade level
    if index >= 16:
        print("Grade 16+")
    elif index < 1:
        print("Before Grade 1")
    else:
        print(f"Grade {index}")


if __name__ == "__main__":
    main()
