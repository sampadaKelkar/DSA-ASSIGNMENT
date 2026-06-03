/* Author : Sampada Kelkar
   Roll No : 2540
   Date    : 10/3/25
   ----Huffman Coding----

   Structure :
   Huffman Coding uses a Min-Heap based Binary Tree.
   Each node has :
     1. ch       -> character (leaf nodes store actual char, internal nodes store '\0')
     2. freq     -> frequency (weight) of the character
     3. left     -> pointer to left child
     4. right    -> pointer to right child

   HuffmanTree is of type HuffmanTreeType which stores address of the root node.
   If tree is empty == HuffmanTree is NULL.

   MinHeap is of type MinHeapType used during tree construction:
     1. size     -> current number of elements
     2. capacity -> maximum capacity of heap
     3. array    -> array of pointers to HuffmanNode

   HuffmanCode stores the generated code for each character:
     1. ch       -> character
     2. code     -> binary string code (e.g. "1010")
     3. codeLen  -> length of the code

   ------OPERATIONS---------

   1. HuffmanTreeType createTree();
      Purpose     : Create a new empty Huffman tree
      Precondition: None
      Input       : None
      Output      : HuffmanTree (HuffmanTreeType)
      Postcondition: An empty tree is created (HuffmanTree = NULL)

   2. HuffmanTreeType destroyTree(HuffmanTreeType tree);
      Purpose     : Delete all nodes and free memory
      Precondition: Tree should exist
      Input       : tree of HuffmanTreeType
      Output      : tree (HuffmanTreeType)
      Postcondition: All allocated memory is freed and tree becomes empty (NULL)

   3. HuffmanTreeType buildHuffmanTree(char data[], int freq[], int size);
      Purpose     : Build a Huffman tree from given characters and frequencies
      Precondition: data[] and freq[] must have valid values; size > 0
      Input       : data[] (char array), freq[] (int array), size (int)
      Output      : tree of HuffmanTreeType
      Postcondition: A complete Huffman tree is built based on frequencies

   4. void generateCodes(HuffmanTreeType tree, HuffmanCode codesTable[], int *totalCodes);
      Purpose     : Traverse the tree and generate binary codes for each character
      Precondition: tree should be a valid built Huffman tree
      Input       : tree (HuffmanTreeType), codesTable[] (HuffmanCode array),
                    totalCodes (pointer to int)
      Output      : None (fills codesTable[], sets *totalCodes)
      Postcondition: codesTable[] is filled with character-code pairs

   5. void displayCodes(HuffmanCode codesTable[], int totalCodes);
      Purpose     : Display all characters with their Huffman codes
      Precondition: codesTable[] must be populated using generateCodes()
      Input       : codesTable[] (HuffmanCode array), totalCodes (int)
      Output      : None
      Postcondition: Characters and their binary codes are printed to stdout

   6. void traverseTree(HuffmanTreeType tree);
      Purpose     : Display the Huffman tree structure (inorder traversal)
      Precondition: tree should exist
      Input       : tree (HuffmanTreeType)
      Output      : None
      Postcondition: All nodes are displayed in inorder sequence

   7. void encodeString(HuffmanCode codesTable[], int totalCodes,
                         char *input, char *encodedOutput);
      Purpose     : Encode a given input string using Huffman codes
      Precondition: codesTable[] must be populated; input must be a valid string
      Input       : codesTable[] (HuffmanCode array), totalCodes (int),
                    input (char*), encodedOutput (char*)
      Output      : None (fills encodedOutput)
      Postcondition: encodedOutput contains the binary encoded string

   8. void decodeString(HuffmanTreeType tree, char *encodedInput, char *decodedOutput);
      Purpose     : Decode a binary encoded string using the Huffman tree
      Precondition: tree should be valid; encodedInput must be a valid binary string
      Input       : tree (HuffmanTreeType), encodedInput (char*), decodedOutput (char*)
      Output      : None (fills decodedOutput)
      Postcondition: decodedOutput contains the decoded original string

   9. int calculateCompressionRatio(char data[], int freq[], int size,
                                     HuffmanCode codesTable[], int totalCodes);
      Purpose     : Calculate and display bits saved using Huffman coding
      Precondition: data[], freq[], codesTable[] must be valid
      Input       : data[], freq[], size, codesTable[], totalCodes
      Output      : int (total bits saved)
      Postcondition: Compression statistics are printed and bits saved is returned
*/

// Code

#ifndef HUFFMAN_ADT_H
#define HUFFMAN_ADT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---- Constants ---- */
#define MAX_CHARS       256
#define MAX_CODE_LEN    256
#define MAX_ENCODED_LEN 4096

/* ---- Element type ---- */
typedef char treeElementType;

/* ---- Huffman Node ---- */
typedef struct huffmanNode {
    treeElementType ch;
    int             freq;
    struct huffmanNode *left;
    struct huffmanNode *right;
} HuffmanNode;

typedef HuffmanNode* HuffmanTreeType;

/* ---- Min-Heap for tree construction ---- */
typedef struct {
    int           size;
    int           capacity;
    HuffmanNode **array;
} MinHeapType;

/* ---- Code Table Entry ---- */
typedef struct {
    treeElementType ch;
    char            code[MAX_CODE_LEN];
    int             codeLen;
} HuffmanCode;

/* ---- Function Prototypes ---- */

HuffmanTreeType createTree(void);

HuffmanTreeType destroyTree(HuffmanTreeType tree);

HuffmanTreeType buildHuffmanTree(char data[], int freq[], int size);

void generateCodes(HuffmanTreeType tree, HuffmanCode codesTable[], int *totalCodes);

void displayCodes(HuffmanCode codesTable[], int totalCodes);

void traverseTree(HuffmanTreeType tree);

void encodeString(HuffmanCode codesTable[], int totalCodes,
                  char *input, char *encodedOutput);

void decodeString(HuffmanTreeType tree, char *encodedInput, char *decodedOutput);

int  calculateCompressionRatio(char data[], int freq[], int size,
                                HuffmanCode codesTable[], int totalCodes);

#endif /* HUFFMAN_ADT_H */
