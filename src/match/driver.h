/* Driver records: the table at virtual address 0x006adb20.
 *
 * Offsets come from the exact code; names from docs/DRIVER-SEASON-END.md, the driver
 * profile screen FUN_004134c0 and the developer page FUN_004d3a40. A member called
 * field_XX or unknown_XX is one whose meaning is not proven yet.
 */
#ifndef DRIVER_H
#define DRIVER_H

#pragma pack(push, 1)

struct driver {
    unsigned char id;                   /* +0x00 */
    unsigned char team;                 /* +0x01 14 is a free agent */
    unsigned char seat;                 /* +0x02 */
    char unknown_03;                    /* +0x03 */
    int salary;                         /* +0x04 */
    unsigned char contract_races;       /* +0x08 "Contract length" */
    unsigned char contract_races_left;  /* +0x09 */
    unsigned char age;                  /* +0x0a */
    unsigned char character;            /* +0x0b twelve attributes, 0 to 4 */
    unsigned char quickness;            /* +0x0c */
    unsigned char reliability;          /* +0x0d */
    unsigned char wet_weather;          /* +0x0e */
    unsigned char stamina;              /* +0x0f */
    unsigned char intelligence;         /* +0x10 */
    unsigned char ambition;             /* +0x11 */
    unsigned char luck;                 /* +0x12 */
    unsigned char leadership;           /* +0x13 */
    unsigned char experience;           /* +0x14 */
    unsigned char overtaking;           /* +0x15 */
    unsigned char morale;               /* +0x16 */
    char unknown_17;                    /* +0x17 */
    int race_bonus;                     /* +0x18 */
    int championship_bonus;             /* +0x1c */
    unsigned short races;               /* +0x20 career totals */
    unsigned short wins;                /* +0x22 */
    unsigned short points;              /* +0x24 */
    unsigned short poles;               /* +0x26 */
    unsigned short fastest_laps;        /* +0x28 */
    unsigned short points_finishes;     /* +0x2a */
    int field_2c;                       /* +0x2c money; salary demands start from it */
    unsigned char field_30;             /* +0x30 */
    unsigned char last_season_races;    /* +0x31 */
    unsigned char season_races;         /* +0x32 */
    unsigned char season_poles;         /* +0x33 */
    unsigned char field_34;             /* +0x34 */
    unsigned char field_35;             /* +0x35 */
    unsigned char field_36;             /* +0x36 */
    unsigned char season_wins;          /* +0x37 */
    unsigned char position;             /* +0x38 in the championship, 0 leads */
    char unknown_39;                    /* +0x39 */
    unsigned short season_points;       /* +0x3a */
    unsigned char result[17];           /* +0x3c by race; 0xff is none */
    unsigned char field_4d[17];         /* +0x4d by race */
    unsigned char field_5e;             /* +0x5e */
    unsigned char field_5f;             /* +0x5f */
    unsigned char last_position;        /* +0x60 championship position in the previous season */
    char unknown_61;                    /* +0x61 */
    unsigned short last_season_points;  /* +0x62 */
    unsigned char championships;        /* +0x64 */
    unsigned char field_65;             /* +0x65 */
    char unknown_66;                    /* +0x66 */
    unsigned char field_67;             /* +0x67 */
    unsigned char field_68;             /* +0x68 */
    unsigned char country;              /* +0x69 */
    unsigned char field_6a;             /* +0x6a */
    unsigned char field_6b;             /* +0x6b not zero keeps the driver out of the car */
    char unknown_6c[2];                 /* +0x6c */
    unsigned char retired;              /* +0x6e */
    char unknown_6f[63];                /* +0x6f */
};

#pragma pack(pop)

extern struct driver drivers[78];

/* Unused. They round this header up to a whole number of the compiler's symbol blocks, so that
 * including it leaves operand order alone. `python tools/match_read.py padding` works out how many. */
extern int driver_padding_0, driver_padding_1, driver_padding_2, driver_padding_3, driver_padding_4,
    driver_padding_5, driver_padding_6, driver_padding_7, driver_padding_8, driver_padding_9,
    driver_padding_10, driver_padding_11, driver_padding_12, driver_padding_13, driver_padding_14;

#endif
