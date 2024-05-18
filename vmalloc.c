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
    size_t min_diff = SIZE_MAX;

    while (bp->size_status != VM_ENDMARK) {
              // Get the size of the current block
              size_t sz = BLKSZ(bp);
              //Check whether or not the current block is allocated
              int busy = bp->size_status & VM_BUSY ? 1 : 0;
              if (busy) {
                      // Increment pointer to point to next header
                       bp = (struct block_header *)((char *)bp + sz);
                       continue;
              }
              // Finding the perfect fit >:)
              if ((size_t)blockSize == sz) {
                      bp->size_status = bp->size_status | VM_BUSY;
                      // Create a pointer to next block header (if any)
                      struct block_header *nextBlock = (struct block_header *)((char *)bp + sz);
                      if (nextBlock->size_status != VM_ENDMARK) {
                              // Make the next block's previous size status to busy
                              nextBlock->size_status = nextBlock->size_status | VM_PREVBUSY;
                      }
                      // Return pointer to start of payload (+8)
                      return (void *)((char *)bp + 8); 
              }
              // Finding the next best-fit
              else if (sz < min_diff && sz > blockSize) {
                      min_diff = sz;
                      // Keep track of the address of the best-fit
                      opt_space = bp;
              }
              bp = (struct block_header *)((char *)bp + sz);
    } 
    if (opt_space == NULL) {
            return NULL;
    }
    // Do splitting here


    return (void *)((char *)opt_space + 8);


}
