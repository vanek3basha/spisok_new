#ifndef __SPISOK__H_
#define __SPISOK__H_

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
list_t<elem_list_T>* list_new (size_t capacity);

template <typename elem_list_T>
list_error_t         list_free(list_t<elem_list_T>* list);

template <typename elem_list_T>
list_error_t list_push_to_the_beginning(list_t<elem_list_T>* list, elem_list_T new_data);

template <typename elem_list_T>
list_error_t list_push_to_the_ending(list_t<elem_list_T>* list, elem_list_T new_data);

template <typename elem_list_T>
list_error_t list_push_before_selected_index(list_t<elem_list_T>*list, elem_list_T new_data, size_t selected_index);

template <typename elem_list_T>
list_error_t list_delete_elem(list_t<elem_list_T>* list, size_t index_of_delete_elem);

template <typename elem_list_T>
list_error_t list_realloc(list_t<elem_list_T>* list, size_t new_capacity);

#include "hpp/spisok_baza.hpp"

#endif