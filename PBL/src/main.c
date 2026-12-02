#include <stdio.h>
#include <string.h>
#include "log.h"

/* ============================================================
   CYBERSHIELD COMMAND-LINE INTERFACE
   The raylib dashboard is in gui.c. This CLI remains useful for
   testing and explaining each algorithm independently.
   ============================================================ */

static void clear_remaining_input(void)
{
    int character;

    while ((character = getchar()) != '\n' && character != EOF)
    {
        /* Discard invalid input until the end of the line. */
    }
}

int main(void)
{
    LogEntry logs[MAX_LOGS];

    int log_count =
        load_logs("data/sample_logs.csv", logs, MAX_LOGS);

    if (log_count < 0)
    {
        return 1;
    }

    printf("CyberShield - Cybersecurity Log Threat Detection Engine\n");
    printf("Loaded %d sample cybersecurity records.\n", log_count);

    int choice;
    int event_id;
    char pattern[128];

    do
    {
        puts("\n========== CYBERSHIELD MENU ==========");
        puts("1. Display cybersecurity logs");
        puts("2. Detect repeated failed events");
        puts("3. Merge Sort logs by Event ID");
        puts("4. Compare Linear Search vs Binary Search");
        puts("5. Compare Naive, KMP and Rabin-Karp pattern matching");
        puts("6. Compare Merge Sort vs Quick Sort");
        puts("7. Run Dijkstra security-network demonstration");
        puts("0. Exit");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1)
        {
            puts("Invalid menu input.");
            return 1;
        }

        switch (choice)
        {
            case 1:
                display_logs(logs, log_count);
                break;

            case 2:
                detect_suspicious(logs, log_count, 3);
                break;

            case 3:
            {
                LogEntry sorted_copy[MAX_LOGS];

                memcpy(sorted_copy,
                       logs,
                       (size_t)log_count * sizeof(LogEntry));

                if (log_count > 0)
                {
                    merge_sort_logs(sorted_copy, 0, log_count - 1);
                }

                puts("Merge-sorted copy by Event ID:");
                display_logs(sorted_copy, log_count);
                break;
            }

            case 4:
                printf("Enter Event ID to search: ");

                if (scanf("%d", &event_id) == 1)
                {
                    compare_search(logs, log_count, event_id);
                }
                else
                {
                    puts("Invalid Event ID.");
                    clear_remaining_input();
                }
                break;

            case 5:
                printf("Enter a case-sensitive security pattern ");
                printf("(example: FAILED or 192.168.1.8): ");

                if (scanf("%127s", pattern) == 1)
                {
                    pattern_compare_logs(logs, log_count, pattern);
                }
                break;

            case 6:
                compare_sorts(logs, log_count);
                break;

            case 7:
                dijkstra_demo();
                break;

            case 0:
                puts("Exiting CyberShield.");
                break;

            default:
                puts("Invalid choice. Please select a listed option.");
        }
    }
    while (choice != 0);

    return 0;
}
