#include <stdio.h>
#include <stdlib.h>
#include "log.h"

/* ============================================================
   CYBERSHIELD SEARCHING ALGORITHMS
   Search cybersecurity records using their Event ID.
   ============================================================ */

/* Linear Search: works even when the logs are not sorted. */
int linear_search_id(const LogEntry logs[], int count, int target_id, int *checks)
{
    *checks = 0;

    for (int index = 0; index < count; index++)
    {
        (*checks)++;

        if (logs[index].id == target_id)
        {
            return index;
        }
    }

    return -1;
}

/* Binary Search: requires logs sorted by Event ID. */
int binary_search_id(const LogEntry logs[], int count, int target_id, int *checks)
{
    int left = 0;
    int right = count - 1;

    *checks = 0;

    while (left <= right)
    {
        int middle = left + (right - left) / 2;
        (*checks)++;

        if (logs[middle].id == target_id)
        {
            return middle;
        }

        if (logs[middle].id < target_id)
        {
            left = middle + 1;
        }
        else
        {
            right = middle - 1;
        }
    }

    return -1;
}

/* Run both searches on the same Event ID and report comparison counts. */
void compare_search(const LogEntry logs[], int count, int target_id)
{
    int linear_checks = 0;
    int binary_checks = 0;

    int linear_position =
        linear_search_id(logs, count, target_id, &linear_checks);

    LogEntry *sorted_logs = malloc((size_t)count * sizeof(LogEntry));

    if (sorted_logs == NULL)
    {
        puts("Memory allocation failed during search comparison.");
        return;
    }

    for (int i = 0; i < count; i++)
    {
        sorted_logs[i] = logs[i];
    }

    /* Binary Search needs sorted input, so sort a copy first. */
    if (count > 0)
    {
        merge_sort_logs(sorted_logs, 0, count - 1);
    }

    int binary_position =
        binary_search_id(sorted_logs, count, target_id, &binary_checks);

    printf("Linear Search: %s, checks = %d\n",
           linear_position >= 0 ? "FOUND" : "NOT FOUND",
           linear_checks);

    printf("Binary Search: %s, checks = %d\n",
           binary_position >= 0 ? "FOUND" : "NOT FOUND",
           binary_checks);

    puts("Note: Binary Search requires sorted data. The Merge Sort preprocessing cost is not included in these search-check counts.");

    free(sorted_logs);
}
