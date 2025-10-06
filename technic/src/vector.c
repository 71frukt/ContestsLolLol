#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>

#define FUNC_OK    0
#define FUNC_FAIL  1


#define FUNC_VERIFY(CallFunc_)                                          \
    do {                                                                \
        int err_code = CallFunc_;                                       \
        if (err_code != FUNC_OK)                                        \
            fprintf(stderr, "Func call error, code = %d", err_code);    \
    } while(0)

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct vector
{
    void* data;
    size_t elem_size;

    size_t capacity;
    size_t size;
} VectorT;


VectorT *vector_new    (size_t elems, size_t elem_size);
VectorT *vector_delete (VectorT *vector_ptr);

int vector_push  (VectorT *vector_ptr, void const *elem_ptr);
int vector_pop   (VectorT *vector_ptr, void *elem_ptr);
int vector_set   (VectorT *vector_ptr, size_t index, void const *elem_ptr);
int vector_get   (VectorT const *vector_ptr, size_t index, void *elem_ptr);
int vector_empty (VectorT const *vector_ptr);

int    vector_resize(VectorT *vector_ptr, size_t new_size);
size_t vector_size  (VectorT const *vector_ptr);

void vector_print(VectorT const *vector_ptr, void (*print_func)(void const *elem_ptr));

//-----------------detail--------------------------------------
int vector_realloc_(VectorT *vector_ptr, size_t new_capacity);
//-------------------------------------------------------------


const size_t VECTOR_START_MIN_START_CAPA = 20;


VectorT* vector_new(size_t elems, size_t elem_size)
{
    if (!elem_size)
        return NULL;

    VectorT* vector_ptr = (VectorT*)calloc(1, sizeof(VectorT));

    if (!vector_ptr)
        return NULL;

    const size_t capacity = MAX(elems, VECTOR_START_MIN_START_CAPA);

    vector_ptr->elem_size    = elem_size;
    vector_ptr->capacity     = capacity; 
    vector_ptr->size         = elems;
    vector_ptr->data         = calloc(vector_ptr->capacity, vector_ptr->elem_size);

    if (!vector_ptr->data)
        return NULL;

    return vector_ptr;
}


VectorT* vector_delete(VectorT* vector_ptr)
{
    if (!vector_ptr)
        return NULL;

    free(vector_ptr->data);
    free(vector_ptr);

    return NULL;
}


int vector_push(VectorT* vector_ptr, const void* elem)
{
    if (!vector_ptr || !elem)
        return FUNC_FAIL;

    if (vector_ptr->size + 1 > vector_ptr->capacity)
        FUNC_VERIFY(vector_realloc_(vector_ptr, 2 * vector_ptr->capacity));

    memcpy((char*)vector_ptr->data + vector_ptr->size * vector_ptr->elem_size, elem, vector_ptr->elem_size);

    ++vector_ptr->size;

    return FUNC_OK;
}

int vector_pop(VectorT* vector_ptr, void* elem)
{
    if (!vector_ptr || !elem)
        return FUNC_FAIL;

    if (vector_empty(vector_ptr))
        return FUNC_FAIL;

    memcpy(elem, (char*)vector_ptr->data + (vector_ptr->size - 1) * vector_ptr->elem_size, vector_ptr->elem_size);

    --vector_ptr->size;

    return FUNC_OK;
}

int vector_set(VectorT* vector_ptr, size_t index, const void* elem)
{
    if (!vector_ptr || !elem)
        return FUNC_FAIL;

    if (index >= vector_ptr->size)
        return FUNC_FAIL;

    memcpy((char*)vector_ptr->data + index * vector_ptr->elem_size, elem, vector_ptr->elem_size);

    return FUNC_OK;
}

int vector_get(const VectorT* vector_ptr, size_t index, void* elem)
{
    if (!vector_ptr || !elem)
        return FUNC_FAIL;

    if (index >= vector_ptr->size)
        return FUNC_FAIL;

    memcpy(elem, (char*)vector_ptr->data + index * vector_ptr->elem_size, vector_ptr->elem_size);

    return FUNC_OK;
}

int vector_empty(const VectorT* vector_ptr)
{
    return vector_ptr->size == 0;
}

int vector_resize(VectorT* vector_ptr, size_t new_size)
{
    if (!vector_ptr)
        return FUNC_FAIL;

    if (new_size > vector_ptr->capacity)
        FUNC_VERIFY(vector_realloc_(vector_ptr, new_size));

    vector_ptr->size = new_size;

    return FUNC_OK;
}

int vector_realloc_(VectorT* vector_ptr, size_t new_capacity)
{
    if (!vector_ptr)
        return FUNC_FAIL;

    void* new_data = realloc(vector_ptr->data, new_capacity * vector_ptr->elem_size);

    if (!new_data)
        return FUNC_FAIL;

    vector_ptr->data = new_data;
    vector_ptr->capacity = new_capacity;

    return FUNC_OK;
}



void vector_print(const VectorT* vector_ptr, void (*pf)(const void* st))
{
    if (!vector_ptr || !pf)
        return;

    printf("[");

    size_t num = 0;
    for (; num + 1 < vector_ptr->size; ++num)
    {
        pf((char*)vector_ptr->data + num * vector_ptr->elem_size);
        printf(", ");
    }

    if (vector_ptr->size > 0)
        pf((char*)vector_ptr->data + num * vector_ptr->elem_size);

    printf("]\n");
}

size_t vector_size(const VectorT* vector_ptr)
{
    if (!vector_ptr)
        return 0;

    return vector_ptr->size;
}


// static void print_int(const void *data)
// {
//     printf("%d", *(const int *)data);
// }

// int main()
// {
//     VectorT *vector_ptr = vector_new(10, sizeof(int));

//     for (size_t i = 0; i < 10; i++)
//         vector_set(vector_ptr, i, &i);

//     vector_print(vector_ptr, print_int);
//     vector_ptr = vector_delete(vector_ptr);
// }