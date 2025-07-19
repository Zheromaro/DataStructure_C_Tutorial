#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "Trie.h"

#define NUM_CHARS 256

struct TrieNode
{
    struct TrieNode *children[NUM_CHARS];
    bool terminal;
};

TrieNode *NewTrieNode();
TrieNode *TrieDeleteNodeRec(TrieNode *node, unsigned char *text, bool *deleted);
void PrintTrieRec(TrieNode *node, unsigned char *prefix, int length);
bool NodeHasChildren(TrieNode *node);


void TriePrint(TrieNode *root)
{
    if (root == NULL)
    {
        printf("Trie empty\n");
    }
    PrintTrieRec(root, NULL, 0);
    printf("--- done ---\n");
}
bool TrieInsertNode(TrieNode **root, char *signedtext)
{
    if (*root == NULL)
    {
        *root = NewTrieNode();
    }

    unsigned char *text = (unsigned char *)signedtext;
    TrieNode *tmp = *root;
    int lenght = strlen(signedtext);

    for (int i = 0; i < lenght; i++)
    {
        if (tmp->children[text[i]] == NULL)
        {
            // creat new node
            tmp->children[text[i]]= NewTrieNode();
        }
        tmp = tmp->children[text[i]];
    }
    if (tmp->terminal)
    {
        return false;
    }
    else
    {
        tmp->terminal = true;
        return true;
    }
    
}
bool TrieDeleteNode(TrieNode **root, char *signedtext)
{
    if (*root == NULL) return false;

    unsigned char *text = (unsigned char *)signedtext; 
    bool result = false;
    

    *root = TrieDeleteNodeRec(*root, text, &result);
    return result;
}
bool TrieHasNode(TrieNode *root, char *signedtext)
{
    unsigned char *text = (unsigned char *)signedtext;
    TrieNode *tmp = root;
    int lenght = strlen(signedtext);

    for (int i = 0; i < lenght; i++)
    {
        if (tmp->children[text[i]] == NULL)
        {
            return false;
        }
        tmp = tmp->children[text[i]];
    }
    return tmp->terminal;
}

// private
TrieNode *NewTrieNode()
{
    TrieNode *result = malloc(sizeof(TrieNode));
    if (result == NULL) exit(EXIT_FAILURE);
    
    for (int i = 0; i < NUM_CHARS; i++)
    {
        result->children[i] = NULL;
    }
    result->terminal = false;
    return result;
}
void PrintTrieRec(TrieNode *node, unsigned char *prefix, int length)
{
    if(node == NULL) return;

    unsigned char newPrifex[length+2];
    memcpy(newPrifex, prefix, length);
    newPrifex[length+1] = 0;

    if (node->terminal)
    {
        printf("WORD: %s\n", prefix);
    }
    
    for (int i = 0; i < NUM_CHARS; i++)
    {
        if (node->children[i] != NULL)
        {
            newPrifex[length] = i;
            PrintTrieRec(node->children[i], newPrifex, length+1);
        }
        
    }
    
}
TrieNode *TrieDeleteNodeRec(TrieNode *node, unsigned char *text, bool *deleted)
{
    if (node == NULL) return node;
    
    if (*text == '\0')
    {
        if (node->terminal)
        {
            node->terminal = false;
            *deleted = true;

            if (NodeHasChildren(node) == false)
            {
                free(node);
                node = NULL;
            }
        }
        return node;
    }

    node->children[text[0]] = TrieDeleteNodeRec(node->children[text[0]], text+1, deleted);
    if (*deleted && 
        NodeHasChildren(node) == false &&
        node->terminal == false)
    {
        free(node);
        node = NULL;
    }
    return node;
    
}
bool NodeHasChildren(TrieNode *node)
{
    if (node == NULL) return false;
    
    for (int i = 0; i < NUM_CHARS; i++)
    {
        if (node->children[i] != NULL)
        {
            // there's at least one child
            return true;
        }
    }

    return false;
}
