#include "vm.h"
#include "vmlib.h"

/**
 * The vmfree() function frees the memory space pointed to by ptr,
 * which must have been returned by a previous call to vmmalloc().
 * Otherwise, or if free(ptr) has already been called before,
 * undefined behavior occurs.
 * If ptr is NULL, no operation is performed.
 */
void vmfree(void *ptr)
{
    // TODO
    // Check to see if the ptr was returned by a previous call to vmalloc()
    if (ptr == NULL) {
            return;
    }

    // Dereference ptr to access block header
    // We subtract 8 because ptr was initially pointing to 
    // the start of the payload
    struct block_header *block = (struct block_header *)((char *)ptr - sizeof(struct block_header));

    // Check to see if the block header already says the block is free
    if ((block->size_status & VM_BUSY) != VM_BUSY) {
            return;
    }

    // Unset the status bit to 0
    block->size_status = block->size_status ^ VM_BUSY;

    // Flag to keep track of freedom!!
    int free_flag = 0;
    
    // Check to see if the previous block is free
    if ((block->size_status & VM_PREVBUSY) != VM_PREVBUSY) {
            free_flag = 1;
    }

    // Size of the current block
    size_t curr_size = block->size_status;

    // Check to see if the next block is free
    struct block_header *next_block = (struct block_header *)((char *)ptr - sizeof(struct block_header) + curr_size);
    if ((next_block->size_status & VM_BUSY) != VM_BUSY) {
            if (free_flag == 0) {
                    free_flag = 2;
            }
            else if(free_flag == 1) {
                    free_flag = 3;
            }
    }
    
    // CASE 0: Both the previous block and the next block (of the block to free) are busy (No coalesce)
    if (free_flag == 0) {
            // Create a block footer
            struct block_footer *footer = (struct block_footer *)((char *)ptr + curr_size - sizeof(struct block_header) - sizeof(struct block_header));
            //  Unset the next block's previous bit
            next_block->size_status = next_block->size_status ^ VM_PREVBUSY;
            // Set the size in footer
            footer->size = curr_size;
            return;
    }
    // CASE 1: Only the previous block is free (Coalesce left)
    if (free_flag == 1) {
            struct block_header *prev_header = (struct block_header *)((char *)block - sizeof(struct block_header) - curr_size

    }
}
