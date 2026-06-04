// TODO: Dynamic assignment of buckets (new first char => new cluster)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 26 // alphabet count

const char *bundeslaender[] = {
    "Baden-Württemberg",
    "Bayern",
    "Berlin",
    "Brandenburg",
    "Bremen",
    "Hamburg",
    "Hessen",
    "Mecklenburg-Vorpommern",
    "Niedersachsen",
    "Nordrhein-Westfalen",
    "Rheinland-Pfalz",
    "Saarland",
    "Sachsen",
    "Sachsen-Anhalt",
    "Schleswig-Holstein",
    "Thüringen"};

typedef struct Node
{
    char *key;
    int value;
    struct Node *next;
} Node;

typedef struct
{
    Node *buckets[TABLE_SIZE]; // Array of pointers to Nodes
} HashMap;

unsigned int hash(const char *key)
{
    // Fallback if an empty string is passed
    if (key == NULL || key[0] == '\0')
    {
        return 0;
    }

    char first_char = key[0];

    // Convert lowercase to uppercase manually or use <ctype.h> toupper()
    if (first_char >= 'a' && first_char <= 'z')
    {
        first_char = first_char - 32;
    }

    // Map 'A' -> 0, 'B' -> 1, ..., 'Z' -> 25
    if (first_char >= 'A' && first_char <= 'Z')
    {
        return first_char - 'A';
    }

    return 0; // Fallback bucket for non-alphabetic keys
}

Node *create_node(const char *key, int value)
{
    Node *new_node = malloc(sizeof(Node)); // reserve place
    new_node->key = strdup(key);           // copy string
    new_node->value = value;
    new_node->next = NULL;
    return new_node;
}

HashMap *create_map()
{
    HashMap *map = malloc(sizeof(HashMap));
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        map->buckets[i] = NULL;
    }
    return map;
}

// Search for a key in bucket. Returns 1 if found (updates value pointer), 0 otherwise
int search(HashMap *map, const char *key, int *value_out)
{
    unsigned int index = hash(key);
    Node *current = map->buckets[index];

    while (current != NULL)
    {
        if (strcmp(current->key, key) == 0) // if same
        {
            *value_out = current->value;
            return 1; // Found
        }
        current = current->next;
    }
    return 0; // Not found
}

// Insert or update a key-value pair
void insert(HashMap *map, const char *key, int value)
{
    unsigned int index = hash(key);
    Node *current = map->buckets[index];

    // Check if key already exists in the linked list -> Update it
    while (current != NULL)
    {
        if (strcmp(current->key, key) == 0)
        {
            current->value = value;
            return;
        }
        current = current->next;
    }

    // Key doesn't exist -> Insert new node at the head of the list
    Node *new_node = create_node(key, value);
    new_node->next = map->buckets[index];
    map->buckets[index] = new_node;
}

void print_map(HashMap *map)
{
    printf("\n--- Dictionary Clustered Hash Map ---\n");
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        // Only print buckets that actually have items to keep stdout clean
        // if (map->buckets[i] != NULL)
        // {
        printf("Bucket [%c]: ", 'A' + i);
        Node *current = map->buckets[i];
        while (current != NULL)
        {
            printf("(%s -> %d) -> ", current->key, current->value);
            current = current->next;
        }
        printf("NULL\n");
        // }
    }
}

int main()
{
    HashMap *map = create_map();

    for (int i = 0; i < 100; i++)
    {
        insert(map, bundeslaender[rand() % 16], i + 1);
    }

    print_map(map);
}
