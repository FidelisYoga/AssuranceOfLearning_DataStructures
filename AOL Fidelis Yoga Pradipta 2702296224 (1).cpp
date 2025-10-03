#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Structure definition for Trie node
struct node {
    struct node *branches[26]; // Array to store child nodes for each character
    int end; // Flag to indicate end of a word
    char word[100]; // Array to store the word
    char desc[100]; // Array to store the description of the word
};

// Function to create a new node in the Trie
struct node *createnode(char word[], char desc[]) {
    struct node *newnode = (struct node *)malloc(sizeof(struct node)); // Allocate memory for the new node
    strcpy(newnode->word, word); // Copy the word to the new node
    strcpy(newnode->desc, desc); // Copy the description to the new node

    // Initialize branches array of the new node to NULL
    for (int i = 0; i < 26; i++) {
        newnode->branches[i] = NULL;
    }

    newnode->end = 0; // Set end flag to 0 (not end of a word)
    return newnode; // Return the newly created node
}

struct node *root = NULL; // Global variable to store the root of the Trie

// Function to insert a slang word into the Trie
void insert(char word[], char desc[]) {
    struct node *temp = root; // Initialize temporary node pointer to root
    int len = strlen(word); // Get the length of the word
    
    // Traverse through each character of the word
    for (int i = 0; i < len; i++) {
        int j = word[i] - 'a'; // Calculate the index for the current character
        
        // If the current character's branch is NULL, create a new node
        if (temp->branches[j] == NULL) {
            temp->branches[j] = createnode("", ""); // Create new node with empty word and description
        }
        temp = temp->branches[j]; // Move to the child node
    }
    
    // If the end flag is set, update the description
    if (temp->end) {
        strcpy(temp->desc, desc); // Update description
        printf("Successfully updated a slang word.\n");
    } else {
        temp->end = 1; // Set end flag to 1 (end of a word)
        strcpy(temp->word, word); // Copy the word to the node
        strcpy(temp->desc, desc); // Copy the description to the node
        printf("Successfully released new slang word.\n");
    }
}

// Function to search for a slang word in the Trie
struct node *search(char word[]) {
    struct node *temp = root; // Initialize temporary node pointer to root
    int len = strlen(word); // Get the length of the word
    
    // Traverse through each character of the word
    for (int i = 0; i < len; i++) {
        int j = word[i] - 'a'; // Calculate the index for the current character
        
        // If the current character's branch is NULL, the word doesn't exist
        if (temp->branches[j] == NULL) {
            return NULL; // Return NULL to indicate word not found
        }
        temp = temp->branches[j]; // Move to the child node
    }
    return temp; // Return the node if the word is found
}

// Function to recursively print all words with a certain prefix
void prefix(struct node *root, int *count) {
    // If the current node marks the end of a word, print it
    if (root->end) {
        printf("%d. %s\n",(*count)++, root->word);
    }
    // Recursively call prefix function for each non-NULL child node
    for (int i = 0; i < 26; i++) {
        if (root->branches[i] != NULL) {
            prefix(root->branches[i], count);
        }
    }
}

// Function to search for words with a certain prefix
void searchprefix(char word[]) {
    struct node *temp = root; // Initialize temporary node pointer to root
    int len = strlen(word); // Get the length of the prefix
    
    // Traverse through each character of the prefix
    for (int i = 0; i < len; i++) {
        int j = word[i] - 'a'; // Calculate the index for the current character
        
        // If the current character's branch is NULL, the prefix doesn't exist
        if (temp->branches[j] == NULL) {
            printf("There is no prefix \"%s\" in the dictionary.\n", word);
            printf("Press enter to continue...\n");
            return;
        }
        temp = temp->branches[j]; // Move to the child node
    }
    // Print all words with the given prefix
    printf("Words starts with \"%s\":\n", word);
    int count = 1; // Initialize count for printing numbered list of words
    prefix(temp, &count); // Call prefix function to print all words with the prefix
    printf("Press enter to continue...\n");
}

// Function to print all slang words in the Trie
void print(struct node *root, int *count, int *hasWords) {
    if (root != NULL) {
        // If the current node marks the end of a word, print it
        if (root->end) {
            if (*count == 1) {
                printf("List of all slang words in the dictionary:\n");
            }
            printf("%d. %s\n", (*count)++, root->word);
            *hasWords = 1; // Update hasWords flag if there are words
        }
        // Recursively call print function for each non-NULL child node
        for (int i = 0; i < 26; i++) {
            print(root->branches[i], count, hasWords);
        }
    }
}

// Main function
int main() {
    root = createnode("", ""); // Initialize the root node of the Trie

    int menu; // Variable to store user menu choice
    int hasWords=0; // Flag to indicate if there are words in the Trie
    // Main menu loop
    while (1) {
    	// Display the main menu options
        printf("\nMenu: \n");
        printf("1. Release a new slang word\n");
        printf("2. Search a slang word\n");
        printf("3. View all slang words starting with a certain prefix word\n");
        printf("4. View all slang words\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &menu);// Read user menu choice

        // Handle user menu choice
		if (menu == 1) {
            char word[100]; // Variable to store the new slang word
            char desc[100]; // Variable to store the description of the slang word
            // Loop to ensure a valid slang word input
			while (1) {
                printf("Input a new slang word [Must be more than 1 character and contains no space]: ");
                scanf("%s", word); // Read user input
                int len = strlen(word);  // Get the length of the input word
                // Check if the input word is valid
                if (len <= 1 || strchr(word, ' ') != NULL) {
                    while (getchar() != '\n');// Clear input buffer if invalid word
                } else {
                    break; // Break the loop if the word is valid
                }
            }
            // Loop to ensure a valid description input
            while (1) {
                printf("Input a new slang word description [Must be more than 2 words]: ");
                scanf(" %[^\n]", desc); // Read user input for description
                char temp[100];// Temporary variable to store the description
                strcpy(temp, desc);// Copy the description to the temporary variable
                char *token = strtok(temp, " ");// Tokenize the description based on space
                int count = 0;// Variable to count the number of words
                // Count the number of words in the description
                while (token != NULL) {
                    count++;// Increment the word count
                    token = strtok(NULL, " "); // Move to the next word
                }
                // Check if the description contains at least 3 words
                if (count <= 2) {
                    while(getchar()!='\n');// Clear input buffer if invalid description
                } else {
                    insert(word, desc); // Store the word and description in the Trie
                    printf("Press enter to continue...\n");
                    break; // Break the loop if description is valid
                }
            }
        } 
		else if (menu == 2) {
			char searchWord[100];// Variable to store the word to be searched
			// Loop to ensure a valid search word input
			while (1) {
				printf("Input a slang word to be searched [Must be more than 1 character and contains no space]: ");
				scanf("%s", searchWord);// Read user input
				int len = strlen(searchWord);// Get the length of the input word
				 // Check if the input word is valid
				if (len <= 1 || strchr(searchWord, ' ') != NULL) {
					while (getchar() != '\n');// Clear input buffer if invalid word
					} else {
					break;// Break the loop if the word is valid
					}
			}
			struct node *result = search(searchWord);// Search for the word in the Trie
			// Check if the word is found in the Trie
			if (result == NULL) {
				printf("There is no word \"%s\" in the dictionary.\n", searchWord);// Print message if word is not found
				} else {
					printf("Slang word: %s\n", result->word);// Print the found word
					printf("Description: %s\n", result->desc);// Print the description of the found word
				}
				printf("Press enter to continue...\n");
        } else if (menu == 3) {
            char prefixWord[100];// Variable to store the prefix to be searched
            // Prompt the user to input a prefix
			printf("Input a prefix to be searched: ");
            scanf("%s", prefixWord);// Read user input
            searchprefix(prefixWord);// Call the function to search for words with the given prefix
        } else if (menu == 4) {
           int count = 1;// Initialize a counter for printing numbered list of words
            print(root, &count, &hasWords);// Print all slang words in the dictionary
            // Check if there are no words in the dictionary
			if (!hasWords) {
                printf("There is no slang word yet in the dictionary.\n"); // Print message if no words are found
            }
            printf("Press enter to continue...\n");
            while(getchar() != '\n'); // Clear input buffer
        } else if (menu == 5) {
            // Exit the program
            printf("Thank you... Have a nice day :)\n"); // Print farewell message
            break; // Exit the loop and terminate the program
        } else {
            printf("Invalid menu option. Please enter a number from 1 to 5.\n");// Print message for invalid input
        }
    }
    return 0;
}

