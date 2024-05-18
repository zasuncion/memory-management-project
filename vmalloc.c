#include "vm.h"
#include "vmlib.h"

void *vmalloc(size_t size)
{
    if (size <= 0) {
            return NULL;
    }
    // Calculate allocation size
    int blockSize = size + 8 + 16 - ((size + 8) % 16);
    // Block pointer to traverse the heap to find best-fitting block
    struct block_header *bp = heapstart;
    // Optimal available space
    struct block_header *opt_space = NULL;
    // Initialize with max possible size
    size_t 
}
