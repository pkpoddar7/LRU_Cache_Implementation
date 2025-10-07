/*
Project: LRU implementation using LinkedList data structure.

Description:
LRU stands for Least Recently Used.
It's a cache replacement algorithm that remove the least recently accessed item
when the cache reaches its capacity. The idea is based on the principle that
things used recently are more likely to be used again soon.

How it works in Operating System:
- The system maintains a list (or queue) of cached items ordered by their usage.
- When a new item needs to be added:
  - If the cache is full, the least recently used item (at the end of the list) is removed.
  - The new item is added to the front (most recently used).
- When an item is accessed:
  - It is moved to the front of the list to mark it as recently used.
*/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef unsigned int uint;

// Struct to create a node for page entry
struct page
{
    int pageNum;       // store page number
    struct page *next; // store address of next page in cache
};

// CHECK IF PAGE EXISTS IN CACHE //
bool isPagePresentInCache(struct page *headNode, int pageNum)
{
    // Iterate all page node to check if page number exist.
    while (headNode != NULL)
    {
        // Return true in case of match
        if (headNode->pageNum == pageNum)
            return true;
        headNode = headNode->next;
    }
    return false; // if page not found in the cache
}

// PRINT ALL PAGES IN CACHE (HEAD TO TAIL) //
void printPageInCache(struct page *headNode)
{
    uint pageNodeIndex = 0;
    if (headNode == NULL)
    {
        printf("Cache is empty!\n");
        return;
    }

    printf("\nCurrent Pages in Cache (from least recent to most recent):\n");
    while (headNode != NULL)
    {
        printf("Page at Index: %u  is Page Number: %u\n", pageNodeIndex, headNode->pageNum);
        headNode = headNode->next;
        pageNodeIndex++;
    }
}

// ADD MISSED PAGE TO CACHE (AT END OF LIST) //
void addMissedPageToCache(struct page **leastRecentPage, struct page **mostRecentPage, int pageNum)
{
    // create new page node
    struct page *newPage = (struct page *)malloc(sizeof(struct page));
    newPage->pageNum = pageNum;
    newPage->next = NULL;

    // if cache is empty, new Page node will become mostRecentPage and leastRecentPage Page.
    if (*leastRecentPage == NULL)
    {
        *leastRecentPage = newPage;
        *mostRecentPage = newPage;
    }
    // if there is alread a page in cache, add new page in last and make it mostRecentPage.
    else
    {
        (*mostRecentPage)->next = newPage;
        *mostRecentPage = newPage;
    }
}

// REMOVE LEAST RECENT PAGE FROM CACHE (FIRST NODE) //
void removeLeastRecentPage(struct page **leastRecentPage, struct page **mostRecentPage)
{
    // This can be error case and case when cache is empty.
    if (leastRecentPage == NULL)
    {
        printf("Error: leastRecentPage pointer is NULL\n or cache is empty!");
        return;
    }
    if (mostRecentPage == NULL)
    {
        printf("Error: mostRecentPage pointer is NULL\n or cache is empty!");
        return;
    }

    // if cache is not empty
    struct page *currentPage = *leastRecentPage;

    // if only one page in cache, assign NULL to mostRecentPage and leastRecentPage.
    if (*leastRecentPage == *mostRecentPage)
    {
        *mostRecentPage = NULL;
        *leastRecentPage = NULL;
    }
    // Otherwise make next node as leastRecentPage
    else
    {
        *leastRecentPage = (*leastRecentPage)->next;
    }
    // Delete the least Recent page and free the memory
    free(currentPage);
}

// MOVE EXISTING PAGE TO END (MOST RECENTLY USED) //

void movePageToRecent(struct page **leastRecentPage, struct page **mostRecentPage, int pageNum)
{
    // This can be error case and case when cache is empty.
    if (leastRecentPage == NULL)
    {
        printf("Error: leastRecentPage pointer is NULL\n or cache is empty!");
        return;
    }
    if (mostRecentPage == NULL)
    {
        printf("Error: mostRecentPage pointer is NULL\n or cache is empty!");
        return;
    }
    // if only one page, nothing to move
    if (*leastRecentPage == *mostRecentPage)
        return;

    // if first page is the page to move
    if ((*leastRecentPage)->pageNum == pageNum)
    {
        removeLeastRecentPage(leastRecentPage, mostRecentPage);         // remove it from head
        addMissedPageToCache(leastRecentPage, mostRecentPage, pageNum); // add at end
        return;
    }

    struct page *currentPage = *leastRecentPage;
    struct page *prevPage = currentPage;

    // find the page in the list
    while (currentPage != NULL && currentPage->pageNum != pageNum)
    {
        prevPage = currentPage;
        currentPage = currentPage->next;
    }

    // remove page from its current position
    prevPage->next = currentPage->next;

    // if it was last page, update  mostRecentPage
    if (currentPage == *mostRecentPage)
        *mostRecentPage = prevPage;

    free(currentPage);                                              // free old memory
    addMissedPageToCache(leastRecentPage, mostRecentPage, pageNum); // add at end
}

// INSERT NEW PAGE INTO CACHE (ALSO CALCULATE HIT OR MISS RATIO) //
void addNewPageInCache(struct page **leastRecentPage, struct page **mostRecentPage, int pageNum, const uint maxCacheSize,
                       uint *hitCount, uint *missCount, uint *currentPageCount)
{
    // Check if page already exists in cache
    if (isPagePresentInCache(*leastRecentPage, pageNum))
    {
        printf("Page %d is already in cache -> HIT\n", pageNum);
        (*hitCount)++;
        movePageToRecent(leastRecentPage, mostRecentPage, pageNum);
    }
    // If Page doesn`t exist in cache.
    else
    {
        printf("Page %u not in cache -> MISS\n", pageNum);
        (*missCount)++;

        // if cache not full, just add page at end
        if (*currentPageCount < maxCacheSize)
        {
            addMissedPageToCache(leastRecentPage, mostRecentPage, pageNum);
            // Increase the currentPageCount
            (*currentPageCount)++;
        }
        else
        { // cache full, remove first page then add new page
            removeLeastRecentPage(leastRecentPage, mostRecentPage);
            addMissedPageToCache(leastRecentPage, mostRecentPage, pageNum);
        }
    }
}

// MAIN FUNCTION //
int main()
{
    int maxPageCountInCache = 0;
    uint currentPageCount = 0, hitCount = 0, missCount = 0, totalPageAdded = 0;

    printf("Please enter maximum number of page can be possible in cache: ");
    scanf("%d", &maxPageCountInCache);

    if (maxPageCountInCache <= 0)
    {
        printf("Error: Wrong input %d, size should be in positive.\n", maxPageCountInCache);
        return 0;
    }
    // remove extra input from buffer
    while (getchar() != '\n')
        ;

    struct page *leastRecentPage = NULL, *mostRecentPage = NULL;
    int choice = 0, pageNum = 0;
    bool isExit = false;

    while (!isExit)
    {
        printf("\n====== LRU CACHE FUNCTIONALITY MENU ======\n");
        printf("1: Add a Page into Cache\n");
        printf("2: Print all Pages in Cache\n");
        printf("3: Show Hit and Miss Percentage\n");
        printf("4: Exit Program\n");
        printf("Enter your choice: ");

        scanf("%d", &choice);
        // clear buffer(if any extra input typed by the user by mistake)
        while (getchar() != '\n')
            ;

        switch (choice)
        {
        case 1:
            printf("Please enter Page Number to add in cache: ");
            scanf("%d", &pageNum);
            if (pageNum < 0)
            {
                printf("Error: Wrong input %d, Page number should be non negative. Please enter again.\n", pageNum);
                break;
            }
            addNewPageInCache(&leastRecentPage, &mostRecentPage, pageNum, maxPageCountInCache, &hitCount, &missCount, &currentPageCount);
            totalPageAdded++;
            break;

        case 2:
            printPageInCache(leastRecentPage);
            break;

        case 3:
            if (totalPageAdded == 0)
            {
                printf("No pages have been added yet!\n");
            }
            else
            {
                printf("Page Miss Percentage: %.2f%%\n", ((float)missCount / totalPageAdded) * 100);
                printf("Page Hit Percentage: %.2f%%\n", ((float)hitCount / totalPageAdded) * 100);
            }
            break;

        case 4:
            isExit = true;
            break;
        default:
            printf("Error: Wrong input %d, it should be in range of 1-4. Please enter again.\n", choice);
            break;
        }
    }
    // loop end here

    // free all pages in cache memory at the end of the program
    struct page *temp = NULL;
    while (leastRecentPage != NULL)
    {
        temp = leastRecentPage;
        leastRecentPage = leastRecentPage->next;
        free(temp);
    }

    printf("\nProgram exited. Memory cleaned.\n");
    return 0;
}
