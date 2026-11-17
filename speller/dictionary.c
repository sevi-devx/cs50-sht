// Implements a dictionary's functionality

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "dictionary.h"

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// Choose number of buckets (26^3 = 17576 for reasonable distribution)
const unsigned int N = 17576;

// Hash table
node *table[N];

// Track total words loaded into dictionary
unsigned int word_count = 0;

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    // Hash word to obtain bucket index
    unsigned int index = hash(word);

    // Search linked list at hash index
    node *cursor = table[index];

    while (cursor != NULL)
    {
        if (strcasecmp(cursor->word, word) == 0)
        {
            return true;
        }
        cursor = cursor->next;
    }

    return false;
}

// Hashes word to a number (Case-insensitive)
unsigned int hash(const char *word)
{
    // Polynomial rolling hash over first few characters
    unsigned int hash_val = 0;

    for (int i = 0; word[i] != '\0'; i++)
    {
        hash_val = (hash_val * 31 + tolower(word[i])) % N;
    }

    return hash_val;
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    // Open dictionary file
    FILE *source = fopen(dictionary, "r");
    if (source == NULL)
    {
        return false;
    }

    // Buffer to read word into
    char buffer[LENGTH + 1];

    // Read words from file one by one
    while (fscanf(source, "%45s", buffer) != EOF)
    {
        // Allocate memory for a new node
        node *new_node = malloc(sizeof(node));
        if (new_node == NULL)
        {
            fclose(source);
            return false;
        }

        // Copy word into new node
        strcpy(new_node->word, buffer);
        new_node->next = NULL;

        // Hash word to get index
        unsigned int index = hash(buffer);

        // Insert node into hash table at index
        new_node->next = table[index];
        table[index] = new_node;

        word_count++;
    }

    // Close dictionary file
    fclose(source);
    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    return word_count;
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    for (int i = 0; i < N; i++)
    {
        node *cursor = table[i];

        while (cursor != NULL)
        {
            node *tmp = cursor;
            cursor = cursor->next;
            free(tmp);
        }
    }

    return true;
}
