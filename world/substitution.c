#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

// Function prototype to validate key
bool is_valid_key(string key);

int main(int argc, string argv[])
{
    // 1. Verify command-line arguments
    if (argc != 2)
    {
        printf("Usage: ./substitution key\n");
        return 1;
    }

    // 2. Validate key length, letters, and uniqueness
    if (!is_valid_key(argv[1]))
    {
        printf("Key must contain 26 unique alphabetic characters.\n");
        return 1;
    }

    // 3. Get user input
    string plaintext = get_string("plaintext: ");

    // 4. Output ciphertext prefix
    printf("ciphertext: ");

    // 5. Substitute characters
    for (int i = 0, n = strlen(plaintext); i < n; i++)
    {
        if (isupper(plaintext[i]))
        {
            int index = plaintext[i] - 'A';
            printf("%c", toupper(argv[1][index]));
        }
        else if (islower(plaintext[i]))
        {
            int index = plaintext[i] - 'a';
            printf("%c", tolower(argv[1][index]));
        }
        else
        {
            printf("%c", plaintext[i]);
        }
    }

    printf("\n");
    return 0;
}

bool is_valid_key(string key)
{
    if (strlen(key) != 26)
    {
        return false;
    }

    bool seen[26] = {false};

    for (int i = 0; i < 26; i++)
    {
        if (!isalpha(key[i]))
        {
            return false;
        }

        int index = toupper(key[i]) - 'A';
        if (seen[index])
        {
            return false;
        }
        seen[index] = true;
    }

    return true;
}
