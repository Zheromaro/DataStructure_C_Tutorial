#ifndef TRIE
#define TRIE


typedef struct TrieNode TrieNode;

bool TrieInsertNode(TrieNode **root, char *signedtext);
bool TrieDeleteNode(TrieNode **root, char *signedtext);
bool TrieHasNode(TrieNode *root, char *signedtext);
void TriePrint(TrieNode *root);

#endif 