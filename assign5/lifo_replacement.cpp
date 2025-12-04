/**
* Assignment 5: Page replacement algorithms
 * @file lifo_replacement.cpp
 * @author Elias Estacion and Meliton Rojas
 * @brief A class implementing the Last in First Out (LIFO) page replacement algorithms
 * @version 0.1
 */
//You must complete the all parts marked as "TODO". Delete "TODO" after you are done.
// Remember to add sufficient and clear comments to your code

#include "lifo_replacement.h"

/**
 * @brief Construct a new LIFOReplacement object.
 * @param num_pages  Total number of logical pages in the virtual address space.
 * @param num_frames Total number of physical frames available in memory.
 * @details
 * This constructor simply forwards the num_pages and num_frames arguments
 * to the base class Replacement constructor, which:
 * - Initializes the PageTable with num_pages entries.
 * - Initializes the frame management variables (num_frames, free_frames, next_free_frame).
 *
 * The LIFO-specific data structure (lifo_stack) is default-initialized as empty,
 * because no pages are loaded at the start of the simulation.
 */
LIFOReplacement::LIFOReplacement(int num_pages, int num_frames)
: Replacement(num_pages, num_frames)
{
    // No additional initialization required for lifo_stack
}

/**
 * @brief Destructor for the LIFOReplacement class.
 * @details
 * Since this class does not allocate any dynamic memory manually,
 * the default behavior is sufficient. The std::stack<int> member (lifo_stack)
 * automatically cleans up its internal storage.
 */
LIFOReplacement::~LIFOReplacement() {
    // No explicit cleanup required
}

/**
 * @brief Handle a page fault when free frames are still available.
 * @param page_num The logical page number that caused the page fault.
 * @details
 * This function is called when the requested page is not in physical memory, 
 * but at least one free frame remains.
 *
 * LIFO behavior on a pure load:
 * - The next_free_frame index, maintained by the Replacement base class,
 *   indicates which physical frame to use.
 * - The page_table entry for page_num is updated:
 *      - frame_num is set to next_free_frame.
 *      - valid is set to true to indicate the page is now in memory.
 * - The logical page number is pushed onto lifo_stack so that it becomes
 *   the most recent page in memory and a candidate for future replacement.
 * No pages are evicted in this function since a free frame is used.
 */
void LIFOReplacement::load_page(int page_num) {
    int frame_number = next_free_frame; // physical frame index to use

    // Update the page table entry to reflect that this page is now in memory.
    page_table[page_num].frame_num = frame_number;
    page_table[page_num].valid = true;
    // The dirty bit is left as-is here; writes are tracked through is_write.

    // Push the logical page number onto the stack to reflect LIFO order.
    lifo_stack.push(page_num);
    
}

/**
 * @brief Handle a page fault when no free frames are available.
 * @param page_num The logical page number that caused the page fault.
 * @return The logical page number of the victim page that was replaced.
 * @details
 * This function is called when a page fault occurs and all physical frames
 * are already in use (free_frames == 0). Under the LIFO policy:
 *
 * - The victim page is the one most recently loaded into memory, which
 *   corresponds to the page at the top of lifo_stack.
 * - The victim_page is popped from lifo_stack.
 * - The corresponding PageEntry in the page table is inspected to obtain
 *   the victim's physical frame number.
 * - The victim's PageEntry is marked invalid to indicate it is no longer in memory.
 * - The new page (page_num) is then assigned the freed frame:
 *      - page_table[page_num].frame_num is set to the victim_frame.
 *      - page_table[page_num].valid is set to true.
 * - Finally, page_num is pushed onto lifo_stack to mark it as the
 *   most recently loaded page, consistent with LIFO behavior.
 */
int LIFOReplacement::replace_page(int page_num) {
    // Select the most recently loaded page as the victim.
    int victim_page = lifo_stack.top();
    lifo_stack.pop();

    // Retrieve the physical frame currently occupied by the victim page.
    int frame_number = page_table[victim_page].frame_num;

    // Update the page table entries to reflect the replacement.
    page_table[victim_page].valid = false;
    page_table[page_num].frame_num = frame_number;
    page_table[page_num].valid = true;
    
    // The new page is now the most recently loaded page.
    lifo_stack.push(page_num);
    return 0;
}