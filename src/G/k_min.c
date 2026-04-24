
#include "bst.h"
#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>


int bstKthMin(BST* tree, int k)
{
    if (tree == NULL) {
        errno = ERANGE;
        return 0;
    }

    if (k <= 0) {
        errno = EINVAL;
        return 0;
    }

    if ((size_t)k > bstSize(tree)) {
        errno = ERANGE;
        return 0;
    }

    Iterator* it = iteratorInit(tree);
    if (it == NULL) {
        errno = ENOMEM;
        return 0;
    }

    int value = 0;
    errno = 0;
    for (int i = 0; i < k; i++) {
        value = iteratorNext(it);
        if (errno == ENOMEM || errno == ERANGE) {
            iteratorFree(it);
            return 0;
        }
    }

    iteratorFree(it);
    return value;
}
