/* Race results: two tables, rows in finishing order.
 *
 * race_results is 39 records at virtual address 0x0066dc40; the save file writes all
 * 0x222 bytes. race_finishers is 30 records at 0x0069cbb0, saved with the count behind it.
 * FUN_004c5be0 copies one to the other and turns the four time members into thousandths
 * of a second. The podium screen FUN_004a7c00 reads the first three rows, and the
 * result screens FUN_004e8710 and FUN_004eb900 read race_results.
 */
#ifndef RESULT_H
#define RESULT_H

#pragma pack(push, 1)

struct race_result {
    short driver;                       /* +0x00 index in drivers */
    short team;                         /* +0x02 index in teams; -1 ends the list */
    short laps;                         /* +0x04 laps completed */
    short hours;                        /* +0x06 */
    short minutes;                      /* +0x08 */
    short seconds;                      /* +0x0a */
    short fraction;                     /* +0x0c thousandths of a second */
};

struct finisher {
    short car;                          /* +0x00 index in cars */
    short driver;                       /* +0x02 index in drivers */
    short team;                         /* +0x04 index in teams */
    short hours;                        /* +0x06 */
    short minutes;                      /* +0x08 */
    short seconds;                      /* +0x0a */
    short fraction;                     /* +0x0c thousandths of a second */
    short laps;                         /* +0x0e laps completed */
    char unknown_10[10];                /* +0x10 */
};

#pragma pack(pop)

extern struct race_result race_results[39];
extern struct finisher race_finishers[30];

/* Unused. They round this header up to a whole number of the compiler's symbol blocks, so that
 * including it leaves operand order alone. `python tools/match_read.py padding` works out how many. */
extern int result_padding_0, result_padding_1, result_padding_2, result_padding_3, result_padding_4,
    result_padding_5, result_padding_6, result_padding_7, result_padding_8, result_padding_9,
    result_padding_10, result_padding_11, result_padding_12;

#endif
