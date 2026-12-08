#ifndef DICT_H
#define DICT_H
#include <stdbool.h>

#ifdef BUILD_DLL
    #ifdef _WIN32
        #define _DLL_EXPORT __declspec(dllexport) //chiave valore
    #else
        #define _DLL_EXPORT    
    #endif //_WIN32
#else 
    #define _DLL_EXPORT
#endif //BUILD_DLL

typedef struct aiv_dictionary {
    void** hashmap;
    size_t hashmap_size;
} aiv_dictionary_t;

typedef struct aiv_dictionary_node {
    void* key;
    size_t key_size;    
    void* value;
    struct aiv_dictionary_node* next;
} aiv_dictionary_node_t;

_DLL_EXPORT void aiv_dictionary_init(aiv_dictionary_t* dict);
_DLL_EXPORT void aiv_dictionary_put(aiv_dictionary_t* dict, void* key, size_t key_size, void* data);

_DLL_EXPORT void aiv_dictionary_destroy(aiv_dictionary_t* dict);
_DLL_EXPORT bool aiv_dictionary_contains_key(aiv_dictionary_t* dict, void* key, size_t key_size);

#endif // DICT_H