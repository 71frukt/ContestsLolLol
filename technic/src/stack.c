#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define FUNC_OK    0
#define FUNC_FAIL  1


#define FUNC_VERIFY(CallFunc_)                                          \
    do {                                                                \
        int err_code = CallFunc_;                                       \
        if (err_code != FUNC_OK)                                        \
            fprintf(stderr, "Func call error, code = %d", err_code);    \
    } while(0)


typedef struct stack
{
    void *data;
    size_t elem_size;

    size_t capa;
    size_t size;
} StackT;

StackT *stack_new   (size_t  elem_size);
StackT *stack_delete(StackT *stack_ptr);

int stack_push  (StackT       *stack_ptr, const void *elem_ptr);
int stack_pop   (StackT       *stack_ptr,       void *elem_ptr);
int stack_top   (StackT       *stack_ptr,       void *elem_ptr);
int stack_empty (StackT const *stack_ptr); 

void stack_print(StackT const *stack_ptr, void (*print_func)(void const *elem_ptr));

//-----------------detail--------------------------------------
int stack_resize_if_need(StackT *stack_ptr);
//-------------------------------------------------------------


const size_t STACK_START_CAPA = 4;

StackT *stack_new (size_t elem_size)
{
    assert(elem_size != 0);

    StackT* stack = (StackT*)calloc(1, sizeof(StackT));

    if (!stack) return NULL;

    stack->elem_size = elem_size;
    stack->capa      = STACK_START_CAPA;
    stack->size      = 0;

    stack->data = calloc(stack->capa, stack->elem_size);

    if (!stack->data)
        return NULL;

    return stack;
}

StackT *stack_delete(StackT *stack_ptr)
{
    assert(stack_ptr);

    free(stack_ptr->data);
    free(stack_ptr);

    return NULL;
}


int stack_push (StackT *stack_ptr, const void *elem_ptr)
{
    assert(stack_ptr);
    assert(elem_ptr);

    FUNC_VERIFY(stack_resize_if_need(stack_ptr));

    if (!memcpy((char*)stack_ptr->data + stack_ptr->size * stack_ptr->elem_size, elem_ptr, stack_ptr->elem_size))
        return FUNC_FAIL;

    ++stack_ptr->size;

    return FUNC_OK;
}

int stack_pop (StackT *stack_ptr, void *elem_ptr)
{
    assert(stack_ptr);
    assert(elem_ptr);

    if (stack_empty(stack_ptr))
        return FUNC_FAIL;

    if (!memcpy((char*)stack_ptr->data + stack_ptr->size * stack_ptr->elem_size, elem_ptr, stack_ptr->elem_size))
        return FUNC_FAIL;

    FUNC_VERIFY(stack_top(stack_ptr, elem_ptr));
    --stack_ptr->size;

    FUNC_VERIFY(stack_resize_if_need(stack_ptr));

    return FUNC_OK;
}

int stack_empty (StackT const *stack_ptr)
{
    assert(stack_ptr);

    return stack_ptr->size == 0;
}

int stack_top (StackT *stack_ptr, void *elem_ptr)
{
    assert(stack_ptr);
    assert(elem_ptr);

    if (stack_empty(stack_ptr))
        return FUNC_FAIL;

    if (!memcpy(elem_ptr, (char*)stack_ptr->data + (stack_ptr->size - 1) * stack_ptr->elem_size, stack_ptr->elem_size))
        return FUNC_FAIL;

    return FUNC_OK;
}

void stack_print(StackT const *stack_ptr, void (*print_func)(void const *elem_ptr))
{
    assert(stack_ptr);
    assert(print_func);

    printf("[");

    size_t num = 0;
    for (; num + 1 < stack_ptr->size; ++num)
    {
        print_func((char*)stack_ptr->data + num * stack_ptr->elem_size);
        printf(", ");
    }

    if (stack_ptr->size > 0)
        print_func((char*)stack_ptr->data + num * stack_ptr->elem_size);

    printf("]\n");
}


int stack_resize_if_need (StackT *stack_ptr)
{
    assert(stack_ptr);

    if (stack_ptr->size >= stack_ptr->capa)
    {
        stack_ptr->capa *= 2;
        stack_ptr->data = realloc(stack_ptr->data, stack_ptr->capa * stack_ptr->elem_size);

        if (!stack_ptr->data)
            return FUNC_FAIL;
    }

    if (stack_ptr->size * 2 < stack_ptr->capa && stack_ptr->capa > 2)
    {
        stack_ptr->capa /= 2;
        stack_ptr->data = realloc(stack_ptr->data, stack_ptr->capa * stack_ptr->elem_size);

        if (!stack_ptr->data)
            return FUNC_FAIL;
    }

    return FUNC_OK;
}


// static void print_double(void const *st) {
//    printf("%lf", *(double *)st);
// }

// int main() {
//     struct stack *st = stack_new(sizeof (double));
//     for (int i = 0; i < 10; i++) {
//         double tmp = i * i;
//         stack_push(st, &tmp);
//     }
//     stack_print(st, print_double);
//     st = stack_delete(st);
// }