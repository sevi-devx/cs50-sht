from cs50 import get_int


def main():
    # Reprompt until valid height between 1 and 8 inclusive is provided
    while True:
        height = get_int("Height: ")
        if 1 <= height <= 8:
            break

    # Build pyramid row by row
    for i in range(1, height + 1):
        spaces = " " * (height - i)
        hashes = "#" * i
        print(f"{spaces}{hashes}")


if __name__ == "__main__":
    main()
