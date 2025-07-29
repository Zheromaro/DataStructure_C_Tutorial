#include <gtest/gtest.h>


extern "C" {
#include "HashTabel.h"
#include "LinkedList.h"
#include "sharedStruct/LLStructImp.h"
}

#pragma region private definitions
typedef struct HTNode
{
    char *key;
    void *value;
} HTNode;
typedef struct HTEntry
{
    LinkedList *list;
} HTEntry;
typedef struct HashTabel
{
    unsigned int size;
    CallbackObj_HT callObj;
    HTEntry **elements;
} HashTabel;

void freeIntHT(void *value)
{

}
void printIntHT(void *value)
{
    printf("%s, %d", ((char*)((HTNode*)value)->key), *((int*)((HTNode*)value)->value));
}
unsigned int Hash(const char* str, int size)
{
    return 0;
}

CallbackObj_HT callObjHT = {nullptr, printIntHT, nullptr};
CallbackObj_HT callObjHT2 = {freeIntHT, printIntHT, Hash};
#pragma endregion

class HashTabelF : public ::testing::Test
{
public:
    // is available in all TEST_F
    HashTabel *table = nullptr;
    int size = 10; 
    
    // called before every TEST_F
    void SetUp() override {
        table = NewHT(size, callObjHT);
    }
    
    // called after every TEST_F
    void TearDown() override {
        FreeHT(&table);
    }
};

TEST(HashTabel, NewHT) {
    // arrange
    HashTabel *table = nullptr;
    int size = 5;

    // act
    table = NewHT(size, callObjHT2);

    // expect
    ASSERT_NE(table, nullptr);
    EXPECT_EQ(table->callObj.callbackFree, freeIntHT);
    EXPECT_EQ(table->callObj.callbackPrint, printIntHT);
    EXPECT_EQ(table->callObj.callbackHash, Hash);
    EXPECT_NE(table->elements, nullptr);
    EXPECT_NE(table->elements[4], nullptr);
    EXPECT_NE(table->elements[4]->list, nullptr);

    for (int i = 0; i < size; i++)
    {
        EXPECT_NE(table->elements[i]->list, nullptr);
    }
}

TEST(HashTabel, FreeHT) {
    // arrange
    HashTabel *table = nullptr;
    int size = 5;
    table = NewHT(size, callObjHT);

    // act
    FreeHT(&table);

    // expect
    EXPECT_EQ(table, nullptr);
}

TEST_F(HashTabelF, HTInsert)
{
    // arrange
    char key1[] = "Zahrawi";
    char key2[] = "Zahro";
    char key3[] = "Zahradin";
    int values[] = {2, 5, 46};

    // act
    HTInsert(table, key1, values);
    HTInsert(table, key2, values+1);
    HTInsert(table, key3, values+2);

    // expect
    for (int i = 0; i < size; i++)
    {
        if (LLHas(table->elements[i]->list, key1) ||
            LLHas(table->elements[i]->list, key2) ||
            LLHas(table->elements[i]->list, key3)) 
        {
            EXPECT_NE(table->elements[i]->list->head, nullptr);
        }
        else
        {
            EXPECT_EQ(table->elements[i]->list->head, nullptr);
        }
    }
}

TEST_F(HashTabelF, HTDelete)
{
    // arrange
    char key1[] = "Zahrawi";
    char key2[] = "Zahro";
    char key3[] = "Zahradin";
    int values[] = {2, 5, 46};
    HTInsert(table, key1, values);
    HTInsert(table, key2, values+1);
    HTInsert(table, key3, values+2);

    // act
    HTDelete(table, key2);

    // expect
    for (int i = 0; i < size; i++)
    {
        EXPECT_FALSE(LLHas(table->elements[i]->list, key2));
    }
}

TEST_F(HashTabelF, HTHas)
{
    // arrange
    bool have1 = false;
    bool have2 = false;
    char key1[] = "Zahrawi";
    char key2[] = "Zahro";
    char key3[] = "Zahradin";
    char key4[] = "Botato";
    char key5[] = "Batata";
    char key6[] = "Basal";
    char key7[] = "Batal";
    char key8[] = "Onion";
    int values[] = {2, 5, 46, 99, 12, 8, 348, 0};
    HTInsert(table, key1, values);
    HTInsert(table, key2, values+1);
    HTInsert(table, key3, values+2);
    HTInsert(table, key4, values+3);
    HTInsert(table, key5, values+4);
    HTInsert(table, key6, values+5);
    HTInsert(table, key7, values+6);

    // act
    have1 = HTHas(table, key2);
    have2 = HTHas(table, key8);

    // expect
    EXPECT_TRUE(have1);
    EXPECT_FALSE(have2);
}

TEST_F(HashTabelF, ExternalLink) {
    // arrange
    char key1[] = "Zahrawi";
    char key2[] = "Zahro";
    char key3[] = "Zahradin";
    char key4[] = "Botato";
    char key5[] = "Batata";
    char key6[] = "Basal";
    char key7[] = "Batal";
    char key8[] = "Onion";
    int values[] = {2, 5, 46, 99, 12, 8, 348, 0};

    // act
    HTInsert(table, key1, values);
    HTInsert(table, key2, values+1);
    HTInsert(table, key3, values+2);
    HTInsert(table, key4, values+3);
    HTInsert(table, key5, values+4);
    HTInsert(table, key6, values+5);
    HTInsert(table, key7, values+6);
    HTInsert(table, key8, values+7);
    // expect
    bool hasExternalLink = false;
    for (int i = 0; i < size; i++)
    {
        if (table->elements[i]->list->head->next != nullptr)
        {
            hasExternalLink = true;
            break;
        }
    }

    EXPECT_TRUE(hasExternalLink);
}
