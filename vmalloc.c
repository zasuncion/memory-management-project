#include "vm.h"
#include "vmlib.h"

void *vmalloc(size_t size)
{
    if (size <= 0) {
            return NULL;
    }
    // Calculate allocation size
    int blockSize = size + 8 + 16 - (size + 8 % 16);
    // Block pointer to traverse the heap to find best-fitting block
    struct block_header *bp = heapstart;
    // Optimal available space
    struct block_header *best_fit = NULL;
    // Initialize with max possible size
    size_t min_diff = SIZE_MAX;
    
    // Traversing the heap
    while (bp->size_status != VM_ENDMARK) {
            if (!(bp->size_status & VM_BUSY)) {
                    // Get size of current block
                    size_t block_size = BLKSZ(bp);
                    // Calculate difference between block size and requested block size
                    size_t diff = block_size - blockSize;
                    // If block is valid and closest to requested size, update best_fit
                    if (diff >= 0 && diff < min_diff) {
                            best_fit = bp;
                            min_diff = diff;
                    }
            }
            // Move to the next block
            bp = (struct block_header *)((char *)bp + BLKSZ(bp));
    }
    if (best_fit) {
            best_fit->size_status |= VM_BUSY;

            return (void *)(best_fit + 1);
    }


    return NULL;
}
