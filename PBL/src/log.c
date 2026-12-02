#include <stdio.h>
#include "log.h"

/* ============================================================
   CYBERSHIELD LOG DATA HANDLING
   Load cybersecurity event records from CSV and display them.
   ============================================================ */

int load_logs(const char *filename, LogEntry logs[], int max_logs)
{
    FILE *file = fopen(filename, "r");

    if (file == NULL)
    {
        perror("Could not open dataset");
        return -1;
    }

    char line[256];
    int count = 0;

    /* Skip CSV header: event_id,timestamp,ip,event,status */
    (void)fgets(line, sizeof(line), file);

    while (count < max_logs && fgets(line, sizeof(line), file) != NULL)
    {
        LogEntry entry;

        int fields_read = sscanf(
            line,
            "%d,%31[^,],%39[^,],%31[^,],%15[^\r\n]",
            &entry.id,
            entry.timestamp,
            entry.ip,
            entry.event,
            entry.status
        );

        /* Only accept complete, valid five-field records. */
        if (fields_read == 5)
        {
            logs[count] = entry;
            count++;
        }
    }

    fclose(file);
    return count;
}

void display_logs(const LogEntry logs[], int count)
{
    printf("\n%-6s %-10s %-16s %-14s %-10s\n",
           "ID", "Time", "IP", "Event", "Status");

    for (int i = 0; i < count; i++)
    {
        printf("%-6d %-10s %-16s %-14s %-10s\n",
               logs[i].id,
               logs[i].timestamp,
               logs[i].ip,
               logs[i].event,
               logs[i].status);
    }
}
