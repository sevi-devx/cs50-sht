#include <cs50.h>
#include <stdio.h>

int main(void)
{
    // Prompt the user for change owed (in cents) until a non-negative integer is provided
    int cents;
    do
    {
        cents = get_int("Change owed: ");
    }
    while (cents < 0);

    int coins = 0;

    // Calculate quarters (25 cents)
    coins += cents / 25;
    cents %= 25;

    // Calculate dimes (10 cents)
    coins += cents / 10;
    cents %= 10;

    // Calculate nickels (5 cents)
    coins += cents / 5;
    cents %= 5;

    // Calculate pennies (1 cent)
    coins += cents;

    // Print the minimum total number of coins needed
    printf("%i\n", coins);
}
