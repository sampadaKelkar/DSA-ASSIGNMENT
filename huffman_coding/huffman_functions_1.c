/* Author : Sampada Kelkar
   Roll No : 2540
   Date    : 10/3/25
   ----Huffman Coding - Function Implementations----
*/

#include "huffman_adt_1.h"

/* ============================================================
   HELPER : Create a new Huffman node
   ============================================================ */
static HuffmanNode *newNode(treeElementType ch, int freq)
{
    HuffmanNode *node = (HuffmanNode *)malloc(sizeof(HuffmanNode));
    if (!node) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    node->ch    = ch;
    node->freq  = freq;
    node->left  = NULL;
    node->right = NULL;
    return node;
}

/* ============================================================
   HELPER : MinHeap operations
   ============================================================ */
static MinHeapType *createMinHeap(int capacity)
{
    MinHeapType *heap = (MinHeapType *)malloc(sizeof(MinHeapType));
    if (!heap) { fprintf(stderr, "Memory allocation failed\n"); exit(EXIT_FAILURE); }
    heap->size     = 0;
    heap->capacity = capacity;
    heap->array    = (HuffmanNode **)malloc(capacity * sizeof(HuffmanNode *));
    if (!heap->array) { fprintf(stderr, "Memory allocation failed\n"); exit(EXIT_FAILURE); }
    return heap;
}

static void swapNodes(HuffmanNode **a, HuffmanNode **b)
{
    HuffmanNode *tmp = *a;
    *a = *b;
    *b = tmp;
}

static void minHeapify(MinHeapType *heap, int idx)
{
    int smallest = idx;
    int left     = 2 * idx + 1;
    int right    = 2 * idx + 2;

    if (left  < heap->size && heap->array[left]->freq  < heap->array[smallest]->freq)
        smallest = left;
    if (right < heap->size && heap->array[right]->freq < heap->array[smallest]->freq)
        smallest = right;

    if (smallest != idx) {
        swapNodes(&heap->array[idx], &heap->array[smallest]);
        minHeapify(heap, smallest);
    }
}

static HuffmanNode *extractMin(MinHeapType *heap)
{
    if (heap->size == 0) return NULL;
    HuffmanNode *root = heap->array[0];
    heap->array[0]    = heap->array[--heap->size];
    minHeapify(heap, 0);
    return root;
}

static void insertMinHeap(MinHeapType *heap, HuffmanNode *node)
{
    int i = heap->size++;
    heap->array[i] = node;
    /* Bubble up */
    while (i > 0 && heap->array[i]->freq < heap->array[(i - 1) / 2]->freq) {
        swapNodes(&heap->array[i], &heap->array[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

static MinHeapType *buildMinHeap(char data[], int freq[], int size)
{
    MinHeapType *heap = createMinHeap(size);
    for (int i = 0; i < size; i++)
        heap->array[heap->size++] = newNode(data[i], freq[i]);

    /* Build min-heap (heapify from last non-leaf) */
    for (int i = (heap->size - 2) / 2; i >= 0; i--)
        minHeapify(heap, i);

    return heap;
}

static void freeMinHeap(MinHeapType *heap)
{
    if (heap) {
        free(heap->array);
        free(heap);
    }
}

/* ============================================================
   HELPER : isLeaf
   ============================================================ */
static int isLeaf(HuffmanNode *node)
{
    return (node->left == NULL && node->right == NULL);
}

/* ============================================================
   1. createTree
   ============================================================ */
HuffmanTreeType createTree(void)
{
    return NULL;
}

/* ============================================================
   2. destroyTree  (recursive post-order free)
   ============================================================ */
HuffmanTreeType destroyTree(HuffmanTreeType tree)
{
    if (tree == NULL) return NULL;
    destroyTree(tree->left);
    destroyTree(tree->right);
    free(tree);
    return NULL;
}

/* ============================================================
   3. buildHuffmanTree
   ============================================================ */
HuffmanTreeType buildHuffmanTree(char data[], int freq[], int size)
{
    if (size <= 0) {
        fprintf(stderr, "buildHuffmanTree: size must be > 0\n");
        return NULL;
    }

    MinHeapType *heap = buildMinHeap(data, freq, size);

    while (heap->size > 1) {
        HuffmanNode *left  = extractMin(heap);
        HuffmanNode *right = extractMin(heap);

        /* Create internal node with combined frequency */
        HuffmanNode *merged = newNode('\0', left->freq + right->freq);
        merged->left  = left;
        merged->right = right;

        insertMinHeap(heap, merged);
    }

    HuffmanNode *root = extractMin(heap);
    freeMinHeap(heap);
    return root;
}

/* ============================================================
   HELPER : Recursive code generation
   ============================================================ */
static void generateCodesHelper(HuffmanNode *node,
                                 char currentCode[], int depth,
                                 HuffmanCode codesTable[], int *totalCodes)
{
    if (node == NULL) return;

    if (isLeaf(node)) {
        currentCode[depth] = '\0';
        codesTable[*totalCodes].ch      = node->ch;
        codesTable[*totalCodes].codeLen = depth;
        /* Handle single-character edge case */
        if (depth == 0) {
            strcpy(codesTable[*totalCodes].code, "0");
            codesTable[*totalCodes].codeLen = 1;
        } else {
            strcpy(codesTable[*totalCodes].code, currentCode);
        }
        (*totalCodes)++;
        return;
    }

    /* Go left -> '0' */
    currentCode[depth] = '0';
    generateCodesHelper(node->left,  currentCode, depth + 1, codesTable, totalCodes);

    /* Go right -> '1' */
    currentCode[depth] = '1';
    generateCodesHelper(node->right, currentCode, depth + 1, codesTable, totalCodes);
}

/* ============================================================
   4. generateCodes
   ============================================================ */
void generateCodes(HuffmanTreeType tree, HuffmanCode codesTable[], int *totalCodes)
{
    if (tree == NULL) {
        fprintf(stderr, "generateCodes: tree is empty\n");
        *totalCodes = 0;
        return;
    }
    char buf[MAX_CODE_LEN];
    *totalCodes = 0;
    generateCodesHelper(tree, buf, 0, codesTable, totalCodes);
}

/* ============================================================
   5. displayCodes
   ============================================================ */
void displayCodes(HuffmanCode codesTable[], int totalCodes)
{
    if (totalCodes == 0) {
        printf("No codes to display.\n");
        return;
    }
    printf("\n%-10s %-10s %-10s\n", "Character", "Frequency", "Code");
    printf("----------------------------------\n");
    for (int i = 0; i < totalCodes; i++) {
        if (codesTable[i].ch == '\n')
            printf("%-10s %-10d %-10s\n", "\\n", 0, codesTable[i].code);
        else
            printf("%-10c %-10d %-10s\n", codesTable[i].ch, 0, codesTable[i].code);
    }
}

/* ============================================================
   HELPER : displayCodes with frequency (uses freq array)
   ============================================================ */
void displayCodesWithFreq(HuffmanCode codesTable[], int totalCodes,
                           char data[], int freq[], int size)
{
    if (totalCodes == 0) { printf("No codes to display.\n"); return; }

    printf("\n%-12s %-12s %-12s %-12s\n", "Character", "Frequency", "Huffman Code", "Code Len");
    printf("--------------------------------------------------------\n");
    for (int i = 0; i < totalCodes; i++) {
        /* Find frequency for this character */
        int f = 0;
        for (int j = 0; j < size; j++) {
            if (data[j] == codesTable[i].ch) { f = freq[j]; break; }
        }
        if (codesTable[i].ch == '\n')
            printf("%-12s %-12d %-12s %-12d\n", "\\n", f, codesTable[i].code, codesTable[i].codeLen);
        else
            printf("%-12c %-12d %-12s %-12d\n", codesTable[i].ch, f, codesTable[i].code, codesTable[i].codeLen);
    }
    printf("--------------------------------------------------------\n");
}

/* ============================================================
   HELPER : Inorder traversal display
   ============================================================ */
static void inorder(HuffmanNode *node)
{
    if (node == NULL) return;
    inorder(node->left);
    if (isLeaf(node))
        printf("[Leaf: '%c', freq: %d]  ", node->ch, node->freq);
    else
        printf("[Internal: freq: %d]  ", node->freq);
    inorder(node->right);
}

/* ============================================================
   6. traverseTree  (inorder)
   ============================================================ */
void traverseTree(HuffmanTreeType tree)
{
    if (tree == NULL) {
        printf("Tree is empty.\n");
        return;
    }
    printf("Inorder Traversal: ");
    inorder(tree);
    printf("\n");
}

/* ============================================================
   7. encodeString
   ============================================================ */
void encodeString(HuffmanCode codesTable[], int totalCodes,
                  char *input, char *encodedOutput)
{
    encodedOutput[0] = '\0';
    for (int i = 0; input[i] != '\0'; i++) {
        int found = 0;
        for (int j = 0; j < totalCodes; j++) {
            if (codesTable[j].ch == input[i]) {
                strcat(encodedOutput, codesTable[j].code);
                found = 1;
                break;
            }
        }
        if (!found) {
            fprintf(stderr, "encodeString: character '%c' not in code table\n", input[i]);
        }
    }
}

/* ============================================================
   8. decodeString
   ============================================================ */
void decodeString(HuffmanTreeType tree, char *encodedInput, char *decodedOutput)
{
    if (tree == NULL) {
        fprintf(stderr, "decodeString: tree is empty\n");
        decodedOutput[0] = '\0';
        return;
    }

    int outIdx = 0;
    HuffmanNode *curr = tree;

    /* Edge case: single character tree */
    if (isLeaf(tree)) {
        for (int i = 0; encodedInput[i] != '\0'; i++)
            decodedOutput[outIdx++] = tree->ch;
        decodedOutput[outIdx] = '\0';
        return;
    }

    for (int i = 0; encodedInput[i] != '\0'; i++) {
        if (encodedInput[i] == '0')
            curr = curr->left;
        else
            curr = curr->right;

        if (isLeaf(curr)) {
            decodedOutput[outIdx++] = curr->ch;
            curr = tree;
        }
    }
    decodedOutput[outIdx] = '\0';
}

/* ============================================================
   9. calculateCompressionRatio
   ============================================================ */
int calculateCompressionRatio(char data[], int freq[], int size,
                               HuffmanCode codesTable[], int totalCodes)
{
    int totalChars    = 0;
    int fixedBits     = 0;
    int huffmanBits   = 0;
    int fixedBitWidth = 8; /* Standard ASCII = 8 bits */

    for (int i = 0; i < size; i++)
        totalChars += freq[i];

    fixedBits = totalChars * fixedBitWidth;

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < totalCodes; j++) {
            if (codesTable[j].ch == data[i]) {
                huffmanBits += freq[i] * codesTable[j].codeLen;
                break;
            }
        }
    }

    int bitsSaved = fixedBits - huffmanBits;
    float ratio   = (fixedBits > 0)
                    ? ((float)huffmanBits / fixedBits) * 100.0f
                    : 0.0f;

    printf("\n===== Compression Statistics =====\n");
    printf("Total Characters      : %d\n",  totalChars);
    printf("Fixed-Width Bits (8b) : %d\n",  fixedBits);
    printf("Huffman Encoded Bits  : %d\n",  huffmanBits);
    printf("Bits Saved            : %d\n",  bitsSaved);
    printf("Compression Ratio     : %.2f%%\n", ratio);
    printf("==================================\n");

    return bitsSaved;
}
