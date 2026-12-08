#ifndef AIV_VECTOR_H
#define AIV_VECTOR_H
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

typedef struct aiv_vector {
    void* items;
    size_t count;
    size_t capacity;
    size_t item_size;
} aiv_vector_t;

/// @brief Create a new vector (prefer `aiv_vector_init`)
/// @return aiv_vector_t 
_DLL_EXPORT aiv_vector_t aiv_vector_new();

/// @brief Initialize a vector struct
/// @param v the vector struct to initialize
/// @param item_size size of an element collected in the vector
_DLL_EXPORT void aiv_vector_init(aiv_vector_t* v, size_t item_size);

/// @brief Append an item to a vector
/// @param vec 
/// @param item 
_DLL_EXPORT void aiv_vector_add(aiv_vector_t* vec, void* item);


_DLL_EXPORT void* aiv_vector_at(aiv_vector_t* vec, size_t index);

/// @brief Destroy the vector and free memory
/// @param vec 
_DLL_EXPORT void aiv_vector_destroy(aiv_vector_t* vec);

_DLL_EXPORT void aiv_vector_sort_bubble(aiv_vector_t* vec,  int (*comparator)(void*, void*));

_DLL_EXPORT size_t aiv_vector_size(aiv_vector_t* vec);
_DLL_EXPORT bool aiv_vector_is_empty(aiv_vector_t* vec);
_DLL_EXPORT void aiv_vector_insert(aiv_vector_t* vec, size_t index, void* item);
_DLL_EXPORT bool aiv_vector_remove(aiv_vector_t* vec, void* item);
_DLL_EXPORT bool aiv_vector_remove_at(aiv_vector_t* vec, size_t index);

#endif // AIV_VECTOR_H