#include <stdlib.h>
#include <stdio.h>
#include "../new_stack/sh_stack.hpp"

enum list_error_t
{
    LIST_PREF_AFTER_RLC_NULL_ERR,
    LIST_DATA_AFTER_RLC_NULL_ERR,
    LIST_NEXT_AFTER_RLC_NULL_ERR,
    LIST_STK_DLT_ELM_AFTER_RLC_NULL_ERR,
    NOT_ERROR_LIST
};
// ошибочки надо написать

template <typename elem_list_T>
struct list_t
{
    size_t*                  pref;
    elem_list_T*             data;
    size_t*                  next;
    size_t                   size;
    size_t                   capacity;
    size_t                   first;
    shablon_stack_t<size_t>* stack_of_delete_elem;
};

#define EMPTY_STACK_MARKER ((size_t) - 1)
//указывает на несуществующий индекс 
//чтобы понять что стек свободных значений пуст


template <typename elem_list_T>
list_t<elem_list_T>* list_new(size_t capacity)
{
    list_t<elem_list_T>* list  = (list_t<elem_list_T>*)calloc(1,        sizeof(list_t<elem_list_T>));
    if(list == NULL)
    {
        perror("LIST AFTER CREATE IS NULL");
        return NULL;
    }

    list->pref                 = (size_t*)             calloc(capacity, sizeof(size_t));
    if(list->pref == NULL)
    {
        perror("LIST->PREF AFTER CREATE IS NULL");
        return NULL;
    }  

    list->data                 = (elem_list_T*)        calloc(capacity, sizeof(elem_list_T));
    if(list->data == NULL)
    {
        perror("LIST->DATA AFTER CREATE IS NULL");
        return NULL;
    } 

    list->next                 = (size_t*)             calloc(capacity, sizeof(size_t));
    if(list->next == NULL)
    {
        perror("LIST->NEXT AFTER CREATE IS NULL");
        return NULL;
    }

    list->size     =        0;
    list->capacity = capacity;

    list->stack_of_delete_elem = SH_STACK_INIT(size_t, capacity);

    SH_STACK_PUSH(EMPTY_STACK_MARKER, list->stack_of_delete_elem);

    return list;
}

template <typename elem_list_T>
list_error_t list_free(list_t<elem_list_T>* list)
{
    printf("here\n");
    SH_STACK_FREE(list->stack_of_delete_elem);

    list->size     = 0;
    list->capacity = 0;

    free(list->next);
    free(list->data);
    free(list->pref);
    free(list);

    return NOT_ERROR_LIST;
}


template <typename elem_list_T>
list_error_t list_push_to_the_beginning(list_t<elem_list_T>* list, elem_list_T new_data)
{
    size_t push_index       = SH_STACK_POP(list->stack_of_delete_elem);
    
    if(push_index == EMPTY_STACK_MARKER)
    {
        push_index = list->size;
        if(list->size + 1 >= list->capacity)
        {
            list_realloc(list, list->capacity * 2);
        }
        SH_STACK_PUSH(EMPTY_STACK_MARKER, list->stack_of_delete_elem);
    }

    size_t index_pref       = list->pref[list->first];

    list->data[push_index]  = new_data;
    list->next[push_index]  = list->first;
    list->pref[push_index]  = index_pref;

    list->pref[list->first] = push_index;
    list->next[index_pref]  = push_index;

    list->first = push_index;
    list->size += 1;

    return NOT_ERROR_LIST;
}

template <typename elem_list_T>
list_error_t list_push_to_the_ending(list_t<elem_list_T>* list, elem_list_T new_data)
{
    size_t push_index       = SH_STACK_POP(list->stack_of_delete_elem);

    if(push_index == EMPTY_STACK_MARKER)
    {
        push_index = list->size;
        if(list->size + 1 >= list->capacity)
        {
            list_realloc(list, list->capacity * 2);
        }
        SH_STACK_PUSH(EMPTY_STACK_MARKER, list->stack_of_delete_elem);
    }

    size_t index_pref       = list->pref[list->first];

    list->data[push_index]  = new_data;
    list->next[push_index]  = list->first;
    list->pref[push_index]  = index_pref;

    list->pref[list->first] = push_index;
    list->next[index_pref]  = push_index;

    list->size += 1;

    return NOT_ERROR_LIST;   
}

template <typename elem_list_T>
list_error_t list_push_after_selected_index(list_t<elem_list_T>*list, elem_list_T new_data, size_t selected_index)
{
    size_t push_index       = SH_STACK_POP(list->stack_of_delete_elem);

    if(push_index == EMPTY_STACK_MARKER)
    {
        push_index = list->size;
        if(list->size + 1 >= list->capacity)
        {
            list_realloc(list, list->capacity * 2);
        }
        SH_STACK_PUSH(EMPTY_STACK_MARKER, list->stack_of_delete_elem);
    }
    
    size_t index_pref          = list->pref[selected_index];
    
    list->data[push_index]     = new_data;
    list->next[push_index]     = selected_index;
    list->pref[push_index]     = index_pref;
    
    list->next[index_pref]     = push_index;
    list->pref[selected_index] = push_index;

    list->size += 1;

    return NOT_ERROR_LIST;
}

template <typename elem_list_T>
list_error_t list_delete_elem(list_t<elem_list_T>* list, size_t index_of_delete_elem)
{
    SH_STACK_PUSH(index_of_delete_elem, list->stack_of_delete_elem);

    
    size_t temp_index_pref           = list->pref[index_of_delete_elem];
    size_t temp_index_next           = list->next[index_of_delete_elem];
    
    list->next[temp_index_pref]      = temp_index_next;
    list->pref[temp_index_next]      = temp_index_pref;
    
    list->next[index_of_delete_elem] = 0;
    list->pref[index_of_delete_elem] = 0;
    
    list->data[index_of_delete_elem] = elem_list_T();
    list->size -= 1;
    
    if(list->first == index_of_delete_elem)
    {
        list->first = temp_index_next;
    }

    return NOT_ERROR_LIST;
}

template <typename elem_list_T>
list_error_t list_realloc(list_t<elem_list_T>* list, size_t new_capacity)
{
    list->capacity = new_capacity;

    list->pref = (size_t*)     realloc(list->pref, new_capacity * sizeof(size_t));
    if(list->pref == NULL)
    {
        perror("LIST_PREF AFTER REALLOC IS NULL\n");
        return LIST_PREF_AFTER_RLC_NULL_ERR;
    }

    list->next = (size_t*)     realloc(list->next, new_capacity * sizeof(size_t));
    if(list->next == NULL)
    {
        perror("LIST_NEXT AFTER REALLOC IS NULL\n");
        return LIST_NEXT_AFTER_RLC_NULL_ERR;
    }

    list->data = (elem_list_T*)realloc(list->data, new_capacity * sizeof(elem_list_T));
    if(list->pref == NULL)
    {
        perror("LIST_DATA AFTER REALLOC IS NULL\n");
        return LIST_DATA_AFTER_RLC_NULL_ERR;
    }

    // printf("here realloc\n");
    list->stack_of_delete_elem = SH_STACK_REALLOC(list->stack_of_delete_elem, new_capacity);
    if(list->stack_of_delete_elem == NULL)
    {
        perror("LIST_STACK_DLT_ELM AFTER REALLOC IS NULL\n");
        return LIST_STK_DLT_ELM_AFTER_RLC_NULL_ERR;
    }
    return NOT_ERROR_LIST;
}

int main()
{
    list_t<int>* list = list_new<int>(1);
    list_push_to_the_ending(list, 20);
    list_realloc(list, list->capacity * 2);
    list_push_to_the_ending(list, 21);
    list_push_to_the_ending(list, 22);
    list_delete_elem(list, 1);
    list_push_to_the_ending(list, 23);
    printf("here_main first = %lu\n", list->first);
    printf("first in list pref -> %lu\n", list->pref[list->first + 1]);
    printf("first in list next -> %lu\n", list->next[list->first + 1]);
    printf("first in list data -> %d\n" , list->data[list->first + 1]);
    list_free(list);
    return 0;
}