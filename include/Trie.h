#ifndef TRIE_H
#define TRIE_H


typedef struct TrieNode TrieNode;

bool TrieInsertNode(TrieNode **root, char *signedtext);
bool TrieDeleteNode(TrieNode **root, char *signedtext);
bool TrieHasNode(TrieNode *root, char *signedtext);
void TriePrint(TrieNode *root);

#endif 