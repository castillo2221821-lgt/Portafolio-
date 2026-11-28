
#include "HashQ.h"

int fn_hashQ(HashQTable hashtable, int key)
{
    if (key < 0)
        key = -key;

    return key % hashtable.len;
}

int fn_rehashQ(HashQTable hashtable, int index, int k)
{
    return (index + k * k) % hashtable.len;
}

int fn_insertKey(HashQTable *hashtable, void *data)
{
    int index, n_index, k, key;
    int borrado = -1;

    if (!hashtable || !data || hashtable->len == 0)
        return 0;

    key = hashtable->folding(data);
    index = fn_hashQ(*hashtable, key);

    for (k = 0; k < (int)hashtable->len; k++)
    {
        n_index = fn_rehashQ(*hashtable, index, k);

        if (hashtable->table[n_index] == hashtable)
        {
            if (borrado == -1)
                borrado = n_index;
        }
        else if (hashtable->table[n_index] == NULL)
        {
            if (borrado != -1)
                n_index = borrado;

            hashtable->table[n_index] = data;
            hashtable->cant++;

            if (hashtable->verbose)
                printf("\n K: %d", k);

            return 1;
        }
        else if (hashtable->comparar(
                     hashtable->table[n_index], data) == 0)
        {
            return 0;
        }
    }

    if (borrado != -1)
    {
        hashtable->table[borrado] = data;
        hashtable->cant++;
        return 1;
    }

    return 0;
}

void* fn_searchKey(HashQTable *hashtable, void *data)
{
    int index, n_index, k, key;
    void *actual;

    if (!hashtable || !data || hashtable->len == 0)
        return NULL;

    key = hashtable->folding(data);
    index = fn_hashQ(*hashtable, key);

    for (k = 0; k < (int)hashtable->len; k++)
    {
        n_index = fn_rehashQ(*hashtable, index, k);
        actual = hashtable->table[n_index];

        if (actual == NULL)
            return NULL;

        if (actual != hashtable &&
            hashtable->comparar(actual, data) == 0)
        {
            if (hashtable->verbose)
                printf("\n K: %d", k);

            return actual;
        }
    }

    return NULL;
}

void* fn_deleteKey(HashQTable *hashtable, void *data)
{
    int index, n_index, k, key;
    void *actual;

    if (!hashtable || !data || hashtable->len == 0)
        return NULL;

    key = hashtable->folding(data);
    index = fn_hashQ(*hashtable, key);

    for (k = 0; k < (int)hashtable->len; k++)
    {
        n_index = fn_rehashQ(*hashtable, index, k);
        actual = hashtable->table[n_index];

        if (actual == NULL)
            return NULL;

        if (actual != hashtable &&
            hashtable->comparar(actual, data) == 0)
        {
            hashtable->table[n_index] = hashtable;
            hashtable->cant--;

            return actual;
        }
    }

    return NULL;
}

void remap(HashQTable *hashtable)
{
    float factor;
    unsigned int i, nuevaLen, oldLen;
    void **oldTable;
    unsigned int objetivo;

    if (!hashtable || hashtable->len == 0)
        return;

    factor = (float)hashtable->cant * 100.0f /
             hashtable->len;

    if (factor > hashtable->max ||
        factor < hashtable->min)
    {
        oldTable = hashtable->table;
        oldLen = hashtable->len;

        objetivo = hashtable->cant * 100 /
                   hashtable->fixed + 1;

        if (objetivo < 11)
            objetivo = 11;

        if (objetivo <= hashtable->cant * 2)
            objetivo = hashtable->cant * 2 + 1;

        nuevaLen = objetivo;

        while (1)
        {
            int primo = 1;
            unsigned int j;

            for (j = 2; j * j <= nuevaLen; j++)
            {
                if (nuevaLen % j == 0)
                {
                    primo = 0;
                    break;
                }
            }

            if (primo)
                break;

            nuevaLen++;
        }

        hashtable->len = nuevaLen;
        hashtable->cant = 0;

        hashtable->table = calloc(
            hashtable->len, sizeof(void *)
        );

        if (!hashtable->table)
        {
            hashtable->table = oldTable;
            hashtable->len = oldLen;
            return;
        }

        for (i = 0; i < oldLen; i++)
        {
            if (oldTable[i] != NULL &&
                oldTable[i] != hashtable)
            {
                fn_insertKey(hashtable, oldTable[i]);
            }
        }

        free(oldTable);
    }
}
