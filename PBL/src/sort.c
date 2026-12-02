#include <stdio.h>
#include <stdlib.h>
#include "log.h"

/* ============================================================
   CYBERSHIELD SORTING ALGORITHMS
   Logs are sorted in ascending order of Event ID.
   ============================================================ */

/* Merge two sorted sections: [left..middle] and [middle+1..right]. */
static void merge_log_sections(LogEntry logs[], int left, int middle, int right)
{
    int left_count = middle - left + 1;
    int right_count = right - middle;

    LogEntry *left_logs = malloc((size_t)left_count * sizeof(LogEntry));
    LogEntry *right_logs = malloc((size_t)right_count * sizeof(LogEntry));

    if (left_logs == NULL || right_logs == NULL)
    {
        free(left_logs);
        free(right_logs);
        return;
    }

    for (int i = 0; i < left_count; i++)
    {
        left_logs[i] = logs[left + i];
    }

    for (int j = 0; j < right_count; j++)
    {
        right_logs[j] = logs[middle + 1 + j];
    }

    int left_index = 0;
    int right_index = 0;
    int output_index = left;

    /* Select the smaller Event ID from the two temporary arrays. */
    while (left_index < left_count && right_index < right_count)
    {
        if (left_logs[left_index].id <= right_logs[right_index].id)
        {
            logs[output_index] = left_logs[left_index];
            left_index++;
        }
        else
        {
            logs[output_index] = right_logs[right_index];
            right_index++;
        }

        output_index++;
    }

    /* Copy any records that remain in the left section. */
    while (left_index < left_count)
    {
        logs[output_index] = left_logs[left_index];
        left_index++;
        output_index++;
    }

    /* Copy any records that remain in the right section. */
    while (right_index < right_count)
    {
        logs[output_index] = right_logs[right_index];
        right_index++;
        output_index++;
    }

    free(left_logs);
    free(right_logs);
}

/*
   Merge Sort - Divide and Conquer
   Best/Average/Worst time: O(n log n)
   Auxiliary space: O(n)
*/
void merge_sort_logs(LogEntry logs[], int left, int right)
{
    if (left >= right)
    {
        return; /* One record is already sorted. */
    }

    int middle = left + (right - left) / 2;

    merge_sort_logs(logs, left, middle);
    merge_sort_logs(logs, middle + 1, right);
    merge_log_sections(logs, left, middle, right);
}

/* Swap two complete cybersecurity log records. */
static void swap_log_entries(LogEntry *first, LogEntry *second)
{
    LogEntry temporary = *first;
    *first = *second;
    *second = temporary;
}

/*
   Partition used by Quick Sort.
   The final Event ID is used as the pivot.
*/
static int partition_logs(LogEntry logs[], int low, int high)
{
    int pivot_id = logs[high].id;
    int smaller_index = low - 1;

    for (int current = low; current < high; current++)
    {
        if (logs[current].id < pivot_id)
        {
            smaller_index++;
            swap_log_entries(&logs[smaller_index], &logs[current]);
        }
    }

    swap_log_entries(&logs[smaller_index + 1], &logs[high]);
    return smaller_index + 1;
}

/*
   Quick Sort - Divide and Conquer
   Average time: O(n log n)
   Worst time: O(n^2), depending on pivot/input order.
*/
void quick_sort_logs(LogEntry logs[], int low, int high)
{
    if (low >= high)
    {
        return;
    }

    int pivot_position = partition_logs(logs, low, high);

    quick_sort_logs(logs, low, pivot_position - 1);
    quick_sort_logs(logs, pivot_position + 1, high);
}

/* Compare both sorting algorithms on identical copies of the same logs. */
void compare_sorts(const LogEntry logs[], int count)
{
    if (count <= 0)
    {
        puts("No logs available for sorting comparison.");
        return;
    }

    LogEntry *merge_data = malloc((size_t)count * sizeof(LogEntry));
    LogEntry *quick_data = malloc((size_t)count * sizeof(LogEntry));

    if (merge_data == NULL || quick_data == NULL)
    {
        free(merge_data);
        free(quick_data);
        puts("Memory allocation failed.");
        return;
    }

    for (int i = 0; i < count; i++)
    {
        merge_data[i] = logs[i];
        quick_data[i] = logs[i];
    }

    merge_sort_logs(merge_data, 0, count - 1);
    quick_sort_logs(quick_data, 0, count - 1);

    int results_match = 1;

    for (int i = 0; i < count; i++)
    {
        if (merge_data[i].id != quick_data[i].id)
        {
            results_match = 0;
            break;
        }
    }

    printf("Merge Sort and Quick Sort: %s\n",
           results_match ? "both produced matching sorted Event IDs"
                         : "results differ");

    puts("Merge Sort: O(n log n) time in best, average and worst cases; O(n) auxiliary space.");
    puts("Quick Sort: average O(n log n), worst O(n^2); average recursion stack O(log n).");
    puts("The sample dataset demonstrates correctness; larger datasets are better for timing benchmarks.");

    display_logs(quick_data, count);

    free(merge_data);
    free(quick_data);
}
