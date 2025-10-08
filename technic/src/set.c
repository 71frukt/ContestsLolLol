#include <stdlib.h>
#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <sys/types.h>

#define FUNC_OK    0
#define FUNC_FAIL  1

#define FUNC_VERIFY(CallFunc_)                                          \
    do {                                                                \
        int err_code = CallFunc_;                                       \
        if (err_code != FUNC_OK)                                        \
            fprintf(stderr, "Func call error, code = %d", err_code);    \
    } while(0)

#define CEIL(a, b) (((a) + (b) - 1) / (b))

typedef struct set {
    uint8_t* data;
    size_t   capacity;

    size_t   elems;
    size_t   data_size;
} SetT;




SetT *set_new(size_t capacity);
SetT *set_delete(SetT *set_ptr); 

int set_insert (SetT       *set_ptr, size_t elem);
int set_erase  (SetT       *set_ptr, size_t elem); 
int set_find   (SetT const *set_ptr, size_t elem);
int set_empty  (SetT const *set_ptr);

ssize_t set_findfirst (SetT const *set_ptr, size_t start); 
size_t  set_size      (SetT const *set_ptr);

void set_print(SetT const *set_ptr);

//-----------------detail--------------------------------------
ssize_t first_byte_in_bit_(uint8_t byte, size_t byte_ind, size_t start_bit_ind);
//-------------------------------------------------------------



SetT *set_new(size_t capacity)
{
    SetT* set = (SetT*)calloc(1, sizeof(SetT));

    if (!set)
        return NULL;

    set->elems = 0;
    set->capacity = capacity;
    set->data_size = CEIL(capacity, 8);

    set->data = (uint8_t*)calloc(set->data_size, sizeof(uint8_t));
    if (!set->data)
        return NULL;

    return set;
}


SetT *set_delete(SetT *set_ptr)
{
    if (!set_ptr)
        return NULL;

    free(set_ptr->data);
    free(set_ptr);

    return NULL;
}

int set_insert(SetT *set_ptr, size_t elem)
{
    if (!set_ptr || elem >= set_ptr->capacity)
        return FUNC_FAIL;

    const size_t  byte_ind = elem / 8;
    const size_t  bit_ind  = elem % 8;
    const uint8_t shifted_bit = (1u << bit_ind);

    set_ptr->elems += !(set_ptr->data[byte_ind] &  shifted_bit);
    set_ptr->data[byte_ind] |= shifted_bit;
    
    return FUNC_OK;
}

int set_erase(SetT *set_ptr, size_t elem)
{
    if (!set_ptr || elem >= set_ptr->capacity)
        return FUNC_FAIL;

    const size_t  byte_ind    = elem / 8;
    const size_t  bit_ind     = elem % 8;
    const uint8_t shifted_bit = (1u << bit_ind);

    set_ptr->elems -= !!(set_ptr->data[byte_ind] &   shifted_bit);
    set_ptr->data[byte_ind] &= ~shifted_bit;

    return FUNC_OK;
}

int set_find(SetT const *set_ptr, size_t elem)
{
    if (!set_ptr || elem >= set_ptr->capacity)
        return 0;

    const size_t  byte_ind    = elem / 8;
    const size_t  bit_ind     = elem % 8;
    const uint8_t shifted_bit = (1u << bit_ind);

    return !!(set_ptr->data[byte_ind] & shifted_bit);
}


int set_empty(SetT const *set_ptr)
{
    if (!set_ptr)
        return 0;

    return set_ptr->elems != 0;
}

ssize_t set_findfirst(SetT const *set_ptr, size_t start)
{
    if (!set_ptr || start >= set_ptr->capacity)
        return -1;

    const size_t start_byte_ind = start / 8;
    const size_t start_bit_ind  = start % 8;

    const uint8_t start_byte_mask = (0xFFu << start_bit_ind);

    if (set_ptr->data[start_byte_ind] & start_byte_mask)
        return first_byte_in_bit_(set_ptr->data[start_byte_ind], start_byte_ind, start_bit_ind);

    for (size_t byte_ind = start_byte_ind + 1; byte_ind < set_ptr->data_size; ++byte_ind)
    {
        if (set_ptr->data[byte_ind])
            return first_byte_in_bit_(set_ptr->data[byte_ind], byte_ind, 0);
    }

    return -1;
}

ssize_t first_byte_in_bit_(uint8_t byte, size_t byte_ind, size_t start_bit_ind)
{
    for (size_t i = start_bit_ind; i < 8; ++i)
    {
        if (byte & (1u << i))
            return (ssize_t)(byte_ind * 8 + i);
    }

    return -1;
}

size_t set_size(SetT const *set_ptr)
{
    if (!set_ptr)
        return 0;

    return set_ptr->elems;
}

void set_print(SetT const *set_ptr)
{
    if (!set_ptr)
        return;

    printf("[");

    bool first = true;
    for (size_t num = 0; num < set_ptr->capacity; ++num) {
        if (set_find(set_ptr, num))
        {
            if (!first)
                printf(", ");

            printf("%zu", num);
            first = false;
        }
    }

    printf("]\n");
}


int main() {
    struct set *s = set_new(10);
    assert(set_insert(s, 1) == 0);
    assert(set_insert(s, 2) == 0);
    assert(set_insert(s, 100) != 0);
    assert(set_size(s) == 2);
    set_print(s);
    assert(set_find(s,1) != 0);
    assert(set_find(s,100) == 0);
    assert(set_insert(s, 5) == 0);
    assert(set_erase(s,2) != 0);
    assert(set_findfirst(s, 2) == 5);
    assert(set_findfirst(s, 10) == -1);
    assert(set_delete(s) == NULL);
}