/**
* Assignment 5: Page replacement algorithms
 * @file lifo_replacement.h
 * @author Elias Estacion and Meliton Rojas
 * @brief A class implementing the LIFO page replacement algorithms
 * @version 0.1
 */
//You must complete the all parts marked as "TODO". Delete "TODO" after you are done.
// Remember to add sufficient and clear comments to your code

#pragma once

// Remember to add comments to your code

#include "replacement.h"
#include <stack>

/**
 * @brief A class to simulate LIFO (last in first out) page replacement algorithm.
 * @details
 * LIFO (Last-In-First-Out) is a simple page replacement strategy where the page that
 * was brought into memory most recently is the first one to be evicted when a new page
 * must be loaded and no free frames are available.
 *
 * This class derives from the Replacement base class and overrides the following
 * virtual functions to implement LIFO behavior:
 * - load_page(): Used when a page fault occurs and at least one free frame remains.
 * - replace_page(): Used when a page fault occurs and no free frames are left;
 *                   selects a victim page according to the LIFO policy.
 *
 * The class maintains an internal stack of page numbers:
 * - When a page is loaded into a physical frame, its logical page number is pushed
 *   onto the stack.
 * - When a replacement is required, the page at the top of the stack is chosen as the victim.
 */
class LIFOReplacement : public Replacement {
private:
    /**
     * @brief Stack used to track the order in which pages were loaded.
     * @details
     * Each time a new page is loaded into a frame (in load_page),
     * its logical page number is pushed onto this stack.
     * When a replacement is needed (in replace_page), the page at the top of the
     * stack (the most recent page) is popped and selected as the victim.
     */
    std::stack<int> lifo_stack;

public:
    /**
     * @brief Construct a new LIFOReplacement object.
     * @param num_pages Total number of available free frames.
     * @param num_frames Total number of free frames.
     * @details
     * This constructor forwards num_pages and num_frames to the Replacement
     * base class constructor to initialize the page table and the frame counters.
     * The LIFO-specific stack (lifo_stack) is initially empty because there are
     * no pages loaded at the start of the simulation.
     */
    LIFOReplacement(int num_pages, int num_frames);

    /**
    * @brief Destructor for the LIFOReplacement class.
    * @details
    * No custom cleanup is required because all dynamically managed resources
    * (such as the std::stack container) are automatically released when the
    * object goes out of scope.
    */
    virtual ~LIFOReplacement();

    /**
     * @brief Access an invalid page, but free frames are available.
     * Assign the page to an available  frame, not replacement needed
     * @param page_num The logical page number.
     * This function is called by Replacement::access_page when a page fault occurs
     * and there is at least one free frame left in physical memory (free_frames > 0).
     *
     * The typical responsibilities of this function are:
     * - Assign the page to the next available physical frame (using next_free_frame).
     * - Update the corresponding PageEntry in the page table to mark the page as valid
     *   and record the assigned frame number.
     * - Push page_num onto lifo_stack so it becomes a candidate for replacement later.
     *
     * No victim page is evicted in this function because a free frame is used.
     */
    virtual void load_page(int page_num);

    /**
     * @brief Access an invalid page, and there is no free frame.
     * Replace the page with the page that has been in memory the longest.
     * @param page_num The logical page number.
     * @return Selected victim page #
     * @details
     * This function is called by Replacement::access_page when a page fault occurs
     * and there are no free frames left (free_frames == 0).
     *
     * The LIFO replacement policy chooses the page that was loaded most recently
     * as the victim:
     * - Pop the top page number from lifo_stack to obtain victim_page.
     * - Use the victim_page’s PageEntry in the page table to find its physical frame.
     * - Mark the victim_page entry as invalid.
     * - Assign that frame to page_num, update the PageEntry for page_num as valid,
     *   and then push page_num onto lifo_stack as the new most recently loaded page.
     */
    virtual int replace_page(int page_num);

};
