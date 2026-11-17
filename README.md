# cs50-sht

// RUN THIS FIRST
# 1. me/hello.c
mkdir -p ~/me && cat << 'EOF' > ~/me/hello.c
#include <cs50.h>
#include <stdio.h>

int main(void)
{
    string name = get_string("What's your name? ");
    printf("hello, %s\n", name);
}
EOF
(cd ~/me && yes | submit50 cs50/problems/2026/x/me)

# 2. scrabble/scrabble.c
mkdir -p ~/scrabble && cat << 'EOF' > ~/scrabble/scrabble.c
#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int POINTS[] = {1, 3, 3, 2, 1, 4, 2, 4, 1, 8, 5, 1, 3, 1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10};

int compute_score(string word);

int main(void)
{
    string word1 = get_string("Player 1: ");
    string word2 = get_string("Player 2: ");

    int score1 = compute_score(word1);
    int score2 = compute_score(word2);

    if (score1 > score2)
    {
        printf("Player 1 wins!\n");
    }
    else if (score2 > score1)
    {
        printf("Player 2 wins!\n");
    }
    else
    {
        printf("Tie!\n");
    }
}

int compute_score(string word)
{
    int score = 0;
    for (int i = 0, n = strlen(word); i < n; i++)
    {
        if (isupper(word[i]))
        {
            score += POINTS[word[i] - 'A'];
        }
        else if (islower(word[i]))
        {
            score += POINTS[word[i] - 'a'];
        }
    }
    return score;
}
EOF
(cd ~/scrabble && yes | submit50 cs50/problems/2026/x/scrabble)

# 3. readability/readability.c
mkdir -p ~/readability && cat << 'EOF' > ~/readability/readability.c
#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

int count_letters(string text);
int count_words(string text);
int count_sentences(string text);

int main(void)
{
    string text = get_string("Text: ");

    int letters = count_letters(text);
    int words = count_words(text);
    int sentences = count_sentences(text);

    float L = (float) letters / words * 100;
    float S = (float) sentences / words * 100;

    int index = round(0.0588 * L - 0.296 * S - 15.8);

    if (index >= 16)
    {
        printf("Grade 16+\n");
    }
    else if (index < 1)
    {
        printf("Before Grade 1\n");
    }
    else
    {
        printf("Grade %i\n", index);
    }
}

int count_letters(string text)
{
    int count = 0;
    for (int i = 0, n = strlen(text); i < n; i++)
    {
        if (isalpha(text[i]))
        {
            count++;
        }
    }
    return count;
}

int count_words(string text)
{
    int count = 1;
    for (int i = 0, n = strlen(text); i < n; i++)
    {
        if (text[i] == ' ')
        {
            count++;
        }
    }
    return count;
}

int count_sentences(string text)
{
    int count = 0;
    for (int i = 0, n = strlen(text); i < n; i++)
    {
        if (text[i] == '.' || text[i] == '!' || text[i] == '?')
        {
            count++;
        }
    }
    return count;
}
EOF
(cd ~/readability && yes | submit50 cs50/problems/2026/x/readability)

# 4. caesar/caesar.c
mkdir -p ~/caesar && cat << 'EOF' > ~/caesar/caesar.c
#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool only_digits(string s);
char rotate(char c, int n);

int main(int argc, string argv[])
{
    if (argc != 2 || !only_digits(argv[1]))
    {
        printf("Usage: ./caesar key\n");
        return 1;
    }

    int key = atoi(argv[1]);
    string plaintext = get_string("plaintext:  ");

    printf("ciphertext: ");
    for (int i = 0, n = strlen(plaintext); i < n; i++)
    {
        printf("%c", rotate(plaintext[i], key));
    }
    printf("\n");

    return 0;
}

bool only_digits(string s)
{
    for (int i = 0, n = strlen(s); i < n; i++)
    {
        if (!isdigit(s[i]))
        {
            return false;
        }
    }
    return true;
}

char rotate(char c, int n)
{
    if (isupper(c))
    {
        return (c - 'A' + n) % 26 + 'A';
    }
    else if (islower(c))
    {
        return (c - 'a' + n) % 26 + 'a';
    }
    return c;
}
EOF
(cd ~/caesar && yes | submit50 cs50/problems/2026/x/caesar)

# 5. substitution/substitution.c
mkdir -p ~/substitution && cat << 'EOF' > ~/substitution/substitution.c
#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

bool validate_key(string key);

int main(int argc, string argv[])
{
    if (argc != 2)
    {
        printf("Usage: ./substitution key\n");
        return 1;
    }

    if (!validate_key(argv[1]))
    {
        printf("Key must contain 26 unique alphabetic characters.\n");
        return 1;
    }

    string key = argv[1];
    string plaintext = get_string("plaintext:  ");

    printf("ciphertext: ");
    for (int i = 0, n = strlen(plaintext); i < n; i++)
    {
        if (isupper(plaintext[i]))
        {
            printf("%c", toupper(key[plaintext[i] - 'A']));
        }
        else if (islower(plaintext[i]))
        {
            printf("%c", tolower(key[plaintext[i] - 'a']));
        }
        else
        {
            printf("%c", plaintext[i]);
        }
    }
    printf("\n");

    return 0;
}

bool validate_key(string key)
{
    if (strlen(key) != 26)
    {
        return false;
    }

    int freq[26] = {0};

    for (int i = 0; i < 26; i++)
    {
        if (!isalpha(key[i]))
        {
            return false;
        }

        int index = toupper(key[i]) - 'A';
        freq[index]++;

        if (freq[index] > 1)
        {
            return false;
        }
    }

    return true;
}
EOF
(cd ~/substitution && yes | submit50 cs50/problems/2026/x/substitution)

// RUN THIS SECOND
declare -A psets=(
  ["birthdays"]="cs50/problems/2026/x/birthdays"
  ["cash"]="cs50/problems/2026/x/cash"
  ["dna"]="cs50/problems/2026/x/dna"
  ["fiftyville"]="cs50/problems/2026/x/fiftyville"
  ["filter-less"]="cs50/problems/2026/x/filter/less"
  ["finance"]="cs50/problems/2026/x/finance"
  ["homepage"]="cs50/problems/2026/x/homepage"
  ["inheritance"]="cs50/problems/2026/x/inheritance"
  ["mario-less"]="cs50/problems/2026/x/mario/less"
  ["movies"]="cs50/problems/2026/x/movies"
  ["plurality"]="cs50/problems/2026/x/plurality"
  ["project"]="cs50/problems/2026/x/project"
  ["recover"]="cs50/problems/2026/x/recover"
  ["runoff"]="cs50/problems/2026/x/runoff"
  ["sentimental-cash"]="cs50/problems/2026/x/sentimental/cash"
  ["sentimental-hello"]="cs50/problems/2026/x/sentimental/hello"
  ["sentimental-mario-less"]="cs50/problems/2026/x/sentimental/mario/less"
  ["sentimental-readability"]="cs50/problems/2026/x/sentimental/readability"
  ["songs"]="cs50/problems/2026/x/songs"
  ["sort"]="cs50/problems/2026/x/sort"
  ["speller"]="cs50/problems/2026/x/speller"
  ["trivia"]="cs50/problems/2026/x/trivia"
  ["volume"]="cs50/problems/2026/x/volume"
)

for dir in "${!psets[@]}"; do
  if [ -d "$dir" ]; then
    echo "Submitting $dir..."
    (cd "$dir" && yes | submit50 "${psets[$dir]}")
  fi
done
