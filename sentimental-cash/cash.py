from cs50 import get_float


def main():
    # Prompt user for a non-negative change amount
    while True:
        dollars = get_float("Change owed: ")
        if dollars >= 0:
            break

    # Convert dollars to cents and round to avoid floating-point imprecision
    cents = round(dollars * 100)

    # Calculate total coins using greedy approach
    coins = 0

    # Quarters (25¢)
    coins += cents // 25
    cents %= 25

    # Dimes (10¢)
    coins += cents // 10
    cents %= 10

    # Nickels (5¢)
    coins += cents // 5
    cents %= 5

    # Pennies (1¢)
    coins += cents

    print(coins)


if __name__ == "__main__":
    main()
