#include <endian.h>
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#define FUNC_OK    0
#define FUNC_FAIL  1

#define FUNC_VERIFY(CallFunc_)                                          \
    do {                                                                 \
        int err_code = CallFunc_;                                         \
        if (err_code != FUNC_OK)                                           \
        {                                                                   \
            fprintf(stderr, "Func call error, code = %d", err_code);         \
            return FUNC_FAIL;                                                 \
        }                                                                      \
    } while(0)


typedef struct queue
{
    void*   data;
    size_t  elem_size;

    size_t  head;
    size_t  tail;
    
    size_t  size;
    size_t  capacity;
} QueueT;


// QueueT *queue_new(size_t elem_size);
// QueueT *queue_delete(QueueT *queue_ptr);

// int queue_push (QueueT *queue_ptr, const void *elem_ptr);
// int queue_pop  (QueueT *queue_ptr,       void *elem_ptr);

// int queue_empty(QueueT const *queue_ptr);

// void queue_print(QueueT const *queue_ptr, void (*print_func)(void const *elem_ptr));

//-----------------detail--------------------------------------
int queue_realloc_(QueueT* queue_ptr, size_t new_capacity);
//-------------------------------------------------------------


const size_t QUEUE_START_MIN_CAPA = 10;

QueueT* queue_new (size_t elem_size)
{
    if (!elem_size)
        return NULL;

    QueueT* queue_ptr = (QueueT*)calloc(1, sizeof(QueueT));

    if (!queue_ptr)
        return NULL;

    queue_ptr->elem_size = elem_size;

    queue_ptr->head      = 0;
    queue_ptr->tail      = 0;
    
    queue_ptr->size      = 0;
    queue_ptr->capacity  = QUEUE_START_MIN_CAPA;

    queue_ptr->data = calloc(queue_ptr->capacity, queue_ptr->elem_size);

    if (!queue_ptr->data)
    {
        free(queue_ptr);
        return NULL;
    }

    return queue_ptr;
}

QueueT* queue_delete(QueueT* queue_ptr)
{
    if (!queue_ptr) {
        return NULL;
    }

    free(queue_ptr->data);
    free(queue_ptr);

    return NULL;
}


int queue_push(QueueT* queue_ptr, const void* elem_ptr)
{
    if (!queue_ptr || !elem_ptr)
        return FUNC_FAIL;

    if (queue_ptr->size >= queue_ptr->capacity)
        FUNC_VERIFY(queue_realloc_(queue_ptr, 2 * queue_ptr->capacity));

    memcpy((char*)queue_ptr->data + queue_ptr->tail * queue_ptr->elem_size, elem_ptr, queue_ptr->elem_size);

    queue_ptr->tail = (queue_ptr->tail + 1) % queue_ptr->capacity;
    queue_ptr->size++;

    return FUNC_OK;
}

int queue_pop(QueueT* queue_ptr, void* elem_ptr)
{
    if (!queue_ptr || !elem_ptr)
        return FUNC_FAIL;

    if (queue_ptr->size == 0)
        return FUNC_FAIL;

    memcpy(elem_ptr, (char*)queue_ptr->data + queue_ptr->head * queue_ptr->elem_size, queue_ptr->elem_size);

    queue_ptr->head = (queue_ptr->head + 1) % queue_ptr->capacity;
    queue_ptr->size--;

    return FUNC_OK;
}

int queue_empty(const QueueT* queue_ptr)
{
    return queue_ptr->size == 0;
}



void queue_print(const QueueT* queue_ptr, void (*print_func)(const void* data))
{
    if (!queue_ptr || !print_func)
    {
        printf("[]\n");
        return;
    }

    printf("[");

    for (size_t i = 0; i < queue_ptr->size; i++)
    {
        size_t index = (queue_ptr->tail - 1 - i + queue_ptr->capacity) % queue_ptr->capacity;

        char* elem_ptr = (char*)queue_ptr->data + index * queue_ptr->elem_size;
        print_func(elem_ptr);
        
        if (i < queue_ptr->size - 1)
        {
            printf(", ");
        }
    }
    
    printf("]\n");
}


int queue_realloc_(QueueT* queue_ptr, size_t new_capacity)
{
    if (!queue_ptr)
        return FUNC_FAIL;

    void* new_data = calloc(new_capacity, queue_ptr->elem_size);

    if (!new_data)
        return FUNC_FAIL;

    for (size_t i = 0; i < queue_ptr->size; i++)
    {
        size_t src_index = (queue_ptr->head + i) % queue_ptr->capacity;
        char* dst = (char*)new_data + i * queue_ptr->elem_size;
        char* src = (char*)queue_ptr->data + src_index * queue_ptr->elem_size;
        memcpy(dst, src, queue_ptr->elem_size);
    }

    free(queue_ptr->data);

    queue_ptr->data     = new_data;
    queue_ptr->capacity = new_capacity;
    
    queue_ptr->head     = 0;
    queue_ptr->tail     = queue_ptr->size;

    return FUNC_OK;
}

// static void print_double(void const *data) {
//    printf("%lg", *(const double *)data);
// }
// int main() {
//     QueueT *queue_ptr = queue_new(sizeof(double));
//     for (int i = 0; i < 10; i++) {
//         double tmp = i * i;
//         queue_push(queue_ptr, &tmp);
//     }
//     queue_print(queue_ptr, print_double);
//     while (!queue_empty(queue_ptr)) {
//         double tmp;
//         queue_pop(queue_ptr, &tmp);
//         printf("%lg\n", tmp);
//     }                                                                                                                                                                                        
//     queue_ptr = queue_delete(queue_ptr);
// }