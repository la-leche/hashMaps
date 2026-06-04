#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 10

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
    unsigned long int value = 5381;
    int i = 0;
    while (key[i] != '\0')
    {
        value = ((value << 5) + value) + key[i]; // value * 33 + key[i]
        i++;
    }
    return value % TABLE_SIZE;
}

Node *create_node(const char *key, int value)
{
    Node *new_node = malloc(sizeof(Node)); // reserve place
    new_node->key = strdup(key);           // copy string
    new_node->value = value;
    new_node->next = NULL;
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
    printf("\n--- Hash Map State ---\n");
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        printf("Bucket [%d]: ", i);
        Node *current = map->buckets[i];
        while (current != NULL)
        {
            printf("(%s -> %d) -> ", current->key, current->value);
            current = current->next;
        }
        printf("NULL\n");
    }
}

int main()
{
    HashMap *map = create_map();

    srand(42);

    for (int i = 0; i < 100; i++)
    {
        insert(map, bundeslaender[rand() % 16], rand() % 1000);
    }

    print_map(map);
}

// int main()
// {
//     testSpeedHashmap();
// }