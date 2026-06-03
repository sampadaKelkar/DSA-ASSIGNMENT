/* Author : Sampada Kelkar
   Roll No : 2540
   Date    : 10/3/25
   ----Huffman Coding - Main Driver----

   Compile:
       gcc huffman_functions.c main.c -o huffman
   Run:
       ./huffman
*/

#include <stdio.h>
#include <string.h>
#include "huffman_adt_1.h"

/* ---- Forward declaration of helper defined in functions.c ---- */
void displayCodesWithFreq(HuffmanCode codesTable[], int totalCodes,
                           char data[], int freq[], int size);

/* ============================================================
   Utility : Count character frequencies from a string
   ============================================================ */
static int buildFreqTable(char *input, char data[], int freq[])
{
    int count[MAX_CHARS] = {0};

    for (int i = 0; input[i] != '\0'; i++)
        count[(unsigned char)input[i]]++;

    int size = 0;
    for (int i = 0; i < MAX_CHARS; i++) {
        if (count[i] > 0) {
            data[size] = (char)i;
            freq[size] = count[i];
            size++;
        }
    }
    return size;
}

/* ============================================================
   Utility : Print horizontal separator
   ============================================================ */
static void printSep(void)
{
    printf("----------------------------------------\n");
}

/* ============================================================
   Menu display
   ============================================================ */
static void displayMenu(void)
{
    printf("\n========== Huffman Coding Menu ==========\n");
    printf("  1. Build Huffman Tree from custom input\n");
    printf("  2. Display Huffman Codes\n");
    printf("  3. Encode a string\n");
    printf("  4. Decode a binary string\n");
    printf("  5. Traverse tree (Inorder)\n");
    printf("  6. Calculate Compression Ratio\n");
    printf("  7. Run predefined demo\n");
    printf("  8. Destroy tree and reset\n");
    printf("  0. Exit\n");
    printf("=========================================\n");
    printf("Enter choice: ");
}

/* ============================================================
   Demo : Uses a fixed example
   ============================================================ */
static void runDemo(void)
{
    printSep();
    printf("DEMO: Huffman coding for string \"ABRACADABRA\"\n");
    printSep();

    char  inputStr[] = "ABRACADABRA";
    char  data[MAX_CHARS];
    int   freq[MAX_CHARS];
    int   size = buildFreqTable(inputStr, data, freq);

    HuffmanTreeType tree = buildHuffmanTree(data, freq, size);
    if (!tree) { printf("Failed to build tree.\n"); return; }

    HuffmanCode codesTable[MAX_CHARS];
    int         totalCodes = 0;
    generateCodes(tree, codesTable, &totalCodes);

    printf("Input string : %s\n", inputStr);
    displayCodesWithFreq(codesTable, totalCodes, data, freq, size);

    char encoded[MAX_ENCODED_LEN];
    encodeString(codesTable, totalCodes, inputStr, encoded);
    printf("Encoded      : %s\n", encoded);

    char decoded[MAX_ENCODED_LEN];
    decodeString(tree, encoded, decoded);
    printf("Decoded      : %s\n", decoded);

    printf("Match        : %s\n",
           (strcmp(inputStr, decoded) == 0) ? "YES - Lossless!" : "NO - Error!");

    calculateCompressionRatio(data, freq, size, codesTable, totalCodes);

    traverseTree(tree);
    destroyTree(tree);
}

/* ============================================================
   Main
   ============================================================ */
int main(void)
{
    HuffmanTreeType tree       = createTree();
    HuffmanCode     codesTable[MAX_CHARS];
    int             totalCodes = 0;

    char data[MAX_CHARS];
    int  freq[MAX_CHARS];
    int  size = 0;

    char savedInput[MAX_ENCODED_LEN] = "";  /* keep for compression ratio */

    int choice;

    printf("Welcome to Huffman Coding ADT\n");
    printf("Author : Sampada Kelkar | Roll No : 2540\n");

    do {
        displayMenu();
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            while (getchar() != '\n');  /* flush */
            continue;
        }
        getchar();  /* consume newline */

        switch (choice) {

        /* ---- 1. Build tree ---- */
        case 1: {
            printf("Enter string to build Huffman tree: ");
            char input[MAX_ENCODED_LEN];
            fgets(input, sizeof(input), stdin);
            /* Remove trailing newline */
            input[strcspn(input, "\n")] = '\0';

            if (strlen(input) == 0) {
                printf("Empty string. Skipping.\n");
                break;
            }

            /* Destroy previous tree if any */
            if (tree != NULL) {
                tree = destroyTree(tree);
                printf("Previous tree destroyed.\n");
            }

            size = buildFreqTable(input, data, freq);
            tree = buildHuffmanTree(data, freq, size);

            if (tree) {
                totalCodes = 0;
                generateCodes(tree, codesTable, &totalCodes);
                strcpy(savedInput, input);
                printf("Huffman tree built successfully for \"%s\".\n", input);
                printf("Distinct characters: %d\n", size);
            } else {
                printf("Failed to build tree.\n");
            }
            break;
        }

        /* ---- 2. Display codes ---- */
        case 2:
            if (tree == NULL) {
                printf("No tree built. Please use option 1 first.\n");
            } else {
                displayCodesWithFreq(codesTable, totalCodes, data, freq, size);
            }
            break;

        /* ---- 3. Encode ---- */
        case 3:
            if (tree == NULL) {
                printf("No tree built. Please use option 1 first.\n");
                break;
            }
            {
                printf("Enter string to encode (use same characters as tree): ");
                char toEncode[MAX_ENCODED_LEN];
                fgets(toEncode, sizeof(toEncode), stdin);
                toEncode[strcspn(toEncode, "\n")] = '\0';

                char encoded[MAX_ENCODED_LEN];
                encodeString(codesTable, totalCodes, toEncode, encoded);
                printf("Encoded: %s\n", encoded);
            }
            break;

        /* ---- 4. Decode ---- */
        case 4:
            if (tree == NULL) {
                printf("No tree built. Please use option 1 first.\n");
                break;
            }
            {
                printf("Enter binary string to decode: ");
                char binStr[MAX_ENCODED_LEN];
                fgets(binStr, sizeof(binStr), stdin);
                binStr[strcspn(binStr, "\n")] = '\0';

                char decoded[MAX_ENCODED_LEN];
                decodeString(tree, binStr, decoded);
                printf("Decoded: %s\n", decoded);
            }
            break;

        /* ---- 5. Traverse ---- */
        case 5:
            if (tree == NULL)
                printf("No tree built. Please use option 1 first.\n");
            else
                traverseTree(tree);
            break;

        /* ---- 6. Compression ratio ---- */
        case 6:
            if (tree == NULL) {
                printf("No tree built. Please use option 1 first.\n");
            } else {
                calculateCompressionRatio(data, freq, size, codesTable, totalCodes);
            }
            break;

        /* ---- 7. Demo ---- */
        case 7:
            runDemo();
            break;

        /* ---- 8. Destroy tree ---- */
        case 8:
            if (tree == NULL) {
                printf("Tree is already empty.\n");
            } else {
                tree = destroyTree(tree);
                totalCodes = 0;
                size       = 0;
                savedInput[0] = '\0';
                printf("Tree destroyed successfully.\n");
            }
            break;

        /* ---- 0. Exit ---- */
        case 0:
            if (tree != NULL)
                tree = destroyTree(tree);
            printf("Exiting Huffman Coding program. Goodbye!\n");
            break;

        default:
            printf("Invalid choice. Please try again.\n");
        }

    } while (choice != 0);

    return 0;
}
