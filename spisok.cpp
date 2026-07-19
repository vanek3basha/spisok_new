#include "spisok.hpp"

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