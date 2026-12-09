#define CLOVE_SUITE_NAME VectorSuite

#include "clove-unit.h"
#include "aiv_vector.h"

CLOVE_TEST(CreateEmpty)
{
    aiv_vector_t vector;

    aiv_vector_init(&vector, sizeof(int));

    CLOVE_NULL(vector.items);
    CLOVE_SIZET_EQ(0, vector.count);
    CLOVE_SIZET_EQ(0, vector.capacity);
    CLOVE_SIZET_EQ(sizeof(int), vector.item_size);

    aiv_vector_destroy(&vector);
}

CLOVE_TEST(AddTwoItems)
{
    aiv_vector_t vector;

    aiv_vector_init(&vector, sizeof(int));

    int first = 10;
    int second = 20;

    aiv_vector_add(&vector, &first);
    aiv_vector_add(&vector, &second);

    CLOVE_SIZET_EQ(2, vector.count);
    CLOVE_INT_EQ(10, *(int*)aiv_vector_at(&vector, 0));
    CLOVE_INT_EQ(20, *(int*)aiv_vector_at(&vector, 1));

    aiv_vector_destroy(&vector);
}

CLOVE_TEST(GrowCapacity)
{
    aiv_vector_t vector;

    aiv_vector_init(&vector, sizeof(int));

    for (int i = 0; i < 20; i++)
    {
        aiv_vector_add(&vector, &i);
    }

    CLOVE_SIZET_EQ(20, vector.count);

    for (int i = 0; i < 20; i++)
    {
        CLOVE_INT_EQ(i, *(int*)aiv_vector_at(&vector, i));
    }

    aiv_vector_destroy(&vector);
}

CLOVE_TEST(DestroyVector)
{
    aiv_vector_t vector;

    aiv_vector_init(&vector, sizeof(int));

    int value = 10;

    aiv_vector_add(&vector, &value);
    aiv_vector_destroy(&vector);

    CLOVE_NULL(vector.items);
    CLOVE_SIZET_EQ(0, vector.count);
}
CLOVE_TEST(NewVector)
{
    aiv_vector_t vector = aiv_vector_new();

    CLOVE_NULL(vector.items);
    CLOVE_SIZET_EQ(0, vector.count);
    CLOVE_SIZET_EQ(0, vector.capacity);
    CLOVE_SIZET_EQ(0, vector.item_size);

    aiv_vector_destroy(&vector);
}

CLOVE_TEST(InvalidIndex)
{
    aiv_vector_t vector;
    aiv_vector_init(&vector, sizeof(int));

    int value = 10;
    aiv_vector_add(&vector, &value);

    CLOVE_NULL(aiv_vector_at(&vector, 1));
    CLOVE_NULL(aiv_vector_at(&vector, 100));

    aiv_vector_destroy(&vector);
}

CLOVE_TEST(DoubleDestroy)
{
    aiv_vector_t vector;
    aiv_vector_init(&vector, sizeof(int));

    int value = 10;
    aiv_vector_add(&vector, &value);

    aiv_vector_destroy(&vector);
    aiv_vector_destroy(&vector);

    CLOVE_NULL(vector.items);
    CLOVE_SIZET_EQ(0, vector.count);
    CLOVE_SIZET_EQ(0, vector.capacity);
    CLOVE_SIZET_EQ(0, vector.item_size);
}