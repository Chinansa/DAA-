#include <stdio.h>
#include <string.h>
#include "log.h"

#define TEXT_SIZE (IP_LEN + EVENT_LEN + STATUS_LEN + 8)
#define MAX_PATTERN_LENGTH 256

/* ============================================================
   CYBERSHIELD STRING/PATTERN MATCHING
   Search security signatures in: IP + Event + Status.
   Algorithms: Naive, KMP and Rabin-Karp.
   ============================================================ */

/* Convert one log record into searchable security text. */
static void build_search_text(const LogEntry *entry, char text[TEXT_SIZE])
{
    snprintf(text,
             TEXT_SIZE,
             "%s %s %s",
             entry->ip,
             entry->event,
             entry->status);
}

/* Naive Pattern Matching: try the pattern at every possible position. */
static int naive_contains(const char *text, const char *pattern)
{
    size_t text_length = strlen(text);
    size_t pattern_length = strlen(pattern);

    if (pattern_length == 0)
    {
        return 1;
    }

    if (pattern_length > text_length)
    {
        return 0;
    }

    for (size_t start = 0; start <= text_length - pattern_length; start++)
    {
        size_t matched = 0;

        while (matched < pattern_length &&
               text[start + matched] == pattern[matched])
        {
            matched++;
        }

        if (matched == pattern_length)
        {
            return 1;
        }
    }

    return 0;
}

/* Build KMP's Longest Proper Prefix / Suffix (LPS) table. */
static void build_lps(const char *pattern, int lps[])
{
    size_t pattern_length = strlen(pattern);
    int prefix_length = 0;
    size_t current = 1;

    lps[0] = 0;

    while (current < pattern_length)
    {
        if (pattern[current] == pattern[prefix_length])
        {
            prefix_length++;
            lps[current] = prefix_length;
            current++;
        }
        else if (prefix_length > 0)
        {
            prefix_length = lps[prefix_length - 1];
        }
        else
        {
            lps[current] = 0;
            current++;
        }
    }
}

/* KMP: use the LPS table to avoid repeating known comparisons. */
static int kmp_contains(const char *text, const char *pattern)
{
    size_t text_length = strlen(text);
    size_t pattern_length = strlen(pattern);

    if (pattern_length == 0)
    {
        return 1;
    }

    if (pattern_length > text_length)
    {
        return 0;
    }

    /* Keep this educational implementation simple for long patterns. */
    if (pattern_length > MAX_PATTERN_LENGTH)
    {
        return naive_contains(text, pattern);
    }

    int lps[MAX_PATTERN_LENGTH];
    build_lps(pattern, lps);

    size_t text_index = 0;
    size_t pattern_index = 0;

    while (text_index < text_length)
    {
        if (text[text_index] == pattern[pattern_index])
        {
            text_index++;
            pattern_index++;

            if (pattern_index == pattern_length)
            {
                return 1;
            }
        }
        else if (pattern_index > 0)
        {
            pattern_index = (size_t)lps[pattern_index - 1];
        }
        else
        {
            text_index++;
        }
    }

    return 0;
}

/* Rabin-Karp: compare rolling hashes, then verify matching hashes. */
static int rabin_karp_contains(const char *text, const char *pattern)
{
    size_t text_length = strlen(text);
    size_t pattern_length = strlen(pattern);

    if (pattern_length == 0)
    {
        return 1;
    }

    if (pattern_length > text_length)
    {
        return 0;
    }

    const long modulus = 1000000007L;
    const long base = 256L;

    long pattern_hash = 0;
    long window_hash = 0;
    long highest_power = 1;

    for (size_t i = 1; i < pattern_length; i++)
    {
        highest_power = (highest_power * base) % modulus;
    }

    for (size_t i = 0; i < pattern_length; i++)
    {
        pattern_hash =
            (pattern_hash * base + (unsigned char)pattern[i]) % modulus;

        window_hash =
            (window_hash * base + (unsigned char)text[i]) % modulus;
    }

    for (size_t start = 0; start <= text_length - pattern_length; start++)
    {
        if (pattern_hash == window_hash &&
            strncmp(text + start, pattern, pattern_length) == 0)
        {
            return 1;
        }

        if (start < text_length - pattern_length)
        {
            long outgoing =
                ((unsigned char)text[start] * highest_power) % modulus;

            window_hash = (window_hash - outgoing + modulus) % modulus;
            window_hash =
                (window_hash * base +
                 (unsigned char)text[start + pattern_length]) % modulus;
        }
    }

    return 0;
}

/* Compare all three pattern-matching algorithms on the same logs. */
void pattern_compare_logs(const LogEntry logs[], int count, const char *pattern)
{
    int naive_matches = 0;
    int kmp_matches = 0;
    int rabin_karp_matches = 0;

    printf("\nSecurity signature/pattern: '%s'\n", pattern);
    puts("Matching records (IP + event + status):");

    for (int i = 0; i < count; i++)
    {
        char searchable_text[TEXT_SIZE];
        build_search_text(&logs[i], searchable_text);

        int naive_result = naive_contains(searchable_text, pattern);
        int kmp_result = kmp_contains(searchable_text, pattern);
        int rabin_karp_result =
            rabin_karp_contains(searchable_text, pattern);

        naive_matches += naive_result;
        kmp_matches += kmp_result;
        rabin_karp_matches += rabin_karp_result;

        if (naive_result)
        {
            printf("ID %d | %s | %s | %s\n",
                   logs[i].id,
                   logs[i].ip,
                   logs[i].event,
                   logs[i].status);
        }

        if (naive_result != kmp_result ||
            naive_result != rabin_karp_result)
        {
            puts("Internal consistency warning: matching algorithms disagree.");
        }
    }

    printf("Records matched: Naive=%d, KMP=%d, Rabin-Karp=%d\n",
           naive_matches,
           kmp_matches,
           rabin_karp_matches);

    puts("Naive: O(n*m) worst case.");
    puts("KMP: O(n+m) using LPS preprocessing.");
    puts("Rabin-Karp: rolling-hash approach; worst case O(n*m) when many hash collisions require verification.");
}
