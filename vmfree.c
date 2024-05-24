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
    struct block_header *block =
        (struct block_header *)((char *)ptr - sizeof(struct block_header));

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
    size_t curr_size = block->size_status & VM_BLKSZMASK;

    // Check to see if the next block is free
    struct block_header *next_block =
        (struct block_header *)((char *)ptr - sizeof(struct block_header) +
                                curr_size);
    if ((next_block->size_status & VM_BUSY) != VM_BUSY) {
        if (free_flag == 0) {
            free_flag = 2;
        } else if (free_flag == 1) {
            free_flag = 3;
        }
    }

    // CASE 0: Both the previous block and the next block (of the block to free)
    // are busy (No coalesce)
    if (free_flag == 0) {
        // Create a block footer
        struct block_footer *footer =
            (struct block_footer *)((char *)ptr - sizeof(struct block_header) +
                                    curr_size - sizeof(struct block_footer));
        //  Unset the next block's previous bit
        next_block->size_status = next_block->size_status ^ VM_PREVBUSY;
        // Set the size in footer
        footer->size = curr_size;
        return;
    }
    // CASE 1: Only the previous block was free (Coalesce left)
    if (free_flag == 1 || free_flag == 3) {
        // Get size of previous block
        struct block_footer *prev_footer =
            (struct block_footer *)((char *)block -
                                    sizeof(struct block_footer));
        size_t prev_size = prev_footer->size;

        // Create the previous block header
        struct block_header *prev_header =
            (struct block_header *)((char *)block - prev_size);

        // Set the size in the header of the new enlarged block
        size_t new_prev_size = curr_size + prev_size;
        prev_header->size_status = new_prev_size;

        // Create a footer for the new enlarged block
        struct block_footer *new_footer =
            (struct block_footer *)((char *)prev_header +
                                    prev_header->size_status -
                                    sizeof(struct block_footer));

        // Set the size in the footer of the new enlarged block
        new_footer->size = prev_header->size_status;

        // CASE 3: Both the previous block and the next block were free (We
        // coalesced left, now coalesce right)
        if (free_flag == 3) {
            // Get size of the right side block
            struct block_header *right_header =
                (struct block_header *)((char *)new_footer +
                                        sizeof(struct block_footer));
            size_t right_size = right_header->size_status;

            // Set the new size of the super enlarged block
            prev_header->size_status = new_prev_size + right_size;

            // Create a footer for the new super enlarged block
            struct block_footer *new_right_footer =
                (struct block_footer *)((char *)right_header +
                                        right_header->size_status -
                                        sizeof(struct block_footer));

            // Set the size in the footer of the new super enlarged block
            new_right_footer->size = right_header->size_status;
        }
    }
    // CASE 2: Only the next block was free (Coalesce right)
    if (free_flag == 2) {
        // Get size of the next block
        struct block_header *next_header =
            (struct block_header *)((char *)block + curr_size);
        size_t next_size = next_header->size_status;

        // Set the new size of the enlarged block
        block->size_status = curr_size + next_size;

        // Create a footer for the new enlarged block
        struct block_footer *next_footer =
            (struct block_footer *)((char *)block + block->size_status -
                                    sizeof(struct block_footer));

        // Set the size in the footer of the new enlarged block
        next_footer->size = block->size_status;
    }
    return;
}
