#ifndef LIST_H
#define LIST_H
#include <stdbool.h>
#include <stdint.h>

#ifdef BUILD_DLL
    #ifdef _WIN32
        #define _DLL_EXPORT __declspec(dllexport) //chiave valore
    #else
        #define _DLL_EXPORT    
    #endif //_WIN32
#else 
    #define _DLL_EXPORT
#endif //BUILD_DLL

typedef struct aiv_list_node {
    void* data;
    struct aiv_list_node* next;
} aiv_list_node_t;

typedef struct aiv_list {
    aiv_list_node_t* head;
    aiv_list_node_t* tail;
    size_t count;
} aiv_list_t;

/// @brief Initialize a list with a NULL head
/// @param list 
_DLL_EXPORT void aiv_list_init(aiv_list_t* list);

/// @brief Add an item to the list
/// @param list 
/// @param item 
_DLL_EXPORT void aiv_list_add(aiv_list_t* list, void* item);

/// @brief Check if a list is empty
/// @param list 
_DLL_EXPORT bool aiv_list_is_empty(aiv_list_t* list);

_DLL_EXPORT void aiv_list_destroy(aiv_list_t* list);

_DLL_EXPORT size_t aiv_list_size(aiv_list_t* list);
_DLL_EXPORT void* aiv_list_item_at(aiv_list_t* list, uint32_t index);
_DLL_EXPORT bool aiv_list_contains(aiv_list_t* list, void* data);
_DLL_EXPORT void* aiv_list_pop_front(aiv_list_t* list);
#endif // LIST_H