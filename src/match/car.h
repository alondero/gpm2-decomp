/* Race car records: 39 of them, three for each of the first thirteen teams, in a block of memory
 * the game allocates. The pointer to it is at virtual address 0x00638ba8.
 *
 * Offsets and widths come from the exact code; names from docs/RACE-CAR-STATE.md. A
 * member called field_XXX or unknown_XXX is one whose meaning is not proven yet.
 */
#ifndef CAR_H
#define CAR_H

#pragma pack(push, 1)

struct tyre_set {
    unsigned char compound;             /* +0x00 */
    unsigned char laps;                 /* +0x01 laps used */
    unsigned char condition;            /* +0x02 percent */
};

struct car_pair {
    int first;                          /* +0x00 */
    int second;                         /* +0x04 */
};

struct car {
    short x;                            /* +0x000 map position */
    short y;                            /* +0x002 */
    short track_position;               /* +0x004 sample index along the lap */
    short state;                        /* +0x006 what the car is doing now; docs/RACE-CAR-STATE.md lists the values */
    short field_008;                    /* +0x008 */
    short heading;                      /* +0x00a */
    short position;                     /* +0x00c running order, 0 leads */
    short speed_step;                   /* +0x00e distance gathered towards the next step */
    short field_010;                    /* +0x010 */
    short field_012;                    /* +0x012 */
    short field_014;                    /* +0x014 a copy of position */
    unsigned char field_016;            /* +0x016 */
    char unknown_017;                   /* +0x017 */
    unsigned char field_018;            /* +0x018 */
    char unknown_019;                   /* +0x019 */
    short laps_since_pit;               /* +0x01a -1 on entering the pits */
    short laps_left;                    /* +0x01c */
    short lap_target;                   /* +0x01e laps in the session */
    unsigned char field_020;            /* +0x020 */
    unsigned char lap;                  /* +0x021 laps completed */
    short driver;                       /* +0x022 index in drivers */
    short team;                         /* +0x024 index in teams */
    unsigned char seat;                 /* +0x026 */
    char unknown_027;                   /* +0x027 */
    short speed_class;                  /* +0x028 */
    unsigned char field_02a;            /* +0x02a */
    char unknown_02b;                   /* +0x02b */
    short field_02c;                    /* +0x02c */
    char unknown_02e[48];               /* +0x02e */
    unsigned char pit_lap[4];           /* +0x05e planned stops; 0xff is unused */
    short lane_offset;                  /* +0x062 */
    short stop_counter;                 /* +0x064 ticks left in the pit stop */
    short lane_target;                  /* +0x066 */
    short field_068;                    /* +0x068 */
    unsigned char field_06a;            /* +0x06a */
    char unknown_06b;                   /* +0x06b */
    short lane_marker;                  /* +0x06c last overtaking marker on the track */
    short field_06e;                    /* +0x06e */
    short field_070;                    /* +0x070 */
    short field_072;                    /* +0x072 */
    short field_074;                    /* +0x074 bits */
    short field_076;                    /* +0x076 */
    short field_078;                    /* +0x078 */
    short braking;                      /* +0x07a */
    short field_07c;                    /* +0x07c */
    char fuel_laps;                     /* +0x07e range left */
    char fuel_capacity;                 /* +0x07f in laps */
    short sample_count;                 /* +0x080 */
    unsigned char lap_speed[280];       /* +0x082 speed samples, this lap */
    unsigned char best_speed[280];      /* +0x19a best lap */
    unsigned char lap_zone[280];        /* +0x2b2 track zones, this lap */
    unsigned char best_zone[280];       /* +0x3ca best lap */
    short lap_hours;                    /* +0x4e2 */
    short lap_minutes;                  /* +0x4e4 */
    short lap_seconds;                  /* +0x4e6 */
    short lap_fraction;                 /* +0x4e8 */
    short race_hours;                   /* +0x4ea */
    short race_minutes;                 /* +0x4ec */
    short race_seconds;                 /* +0x4ee */
    short race_fraction;                /* +0x4f0 */
    short best_hours;                   /* +0x4f2 */
    short best_minutes;                 /* +0x4f4 */
    short best_seconds;                 /* +0x4f6 */
    short best_fraction;                /* +0x4f8 */
    char unknown_4fa[2];                /* +0x4fa */
    short qualifying_minutes;           /* +0x4fc 9999 is no time */
    short qualifying_seconds;           /* +0x4fe */
    short qualifying_fraction;          /* +0x500 */
    short grid_slot;                    /* +0x502 starting position */
    unsigned char field_504;            /* +0x504 */
    unsigned char field_505;            /* +0x505 */
    unsigned short field_506;           /* +0x506 */
    short field_508;                    /* +0x508 */
    short field_50a;                    /* +0x50a */
    char unknown_50c;                   /* +0x50c */
    unsigned char pit_wish;             /* +0x50d how much the driver wants to stop */
    short field_50e;                    /* +0x50e */
    unsigned char field_510;            /* +0x510 */
    unsigned char tyre_set;             /* +0x511 index in tyres */
    short field_512;                    /* +0x512 */
    unsigned char status;               /* +0x514 taking part or why not; docs/DRIVER-SEASON-END.md */
    char unknown_515[2];                /* +0x515 */
    struct tyre_set tyres[7];           /* +0x517 */
    char field_52c;                     /* +0x52c */
    char field_52d;                     /* +0x52d */
    char field_52e;                     /* +0x52e */
    char unknown_52f;                   /* +0x52f */
    short field_530;                    /* +0x530 */
    short score;                        /* +0x532 */
    unsigned char field_534;            /* +0x534 */
    unsigned char field_535;            /* +0x535 */
    int field_536;                      /* +0x536 pace gathered over the lap */
    short field_53a;                    /* +0x53a */
    struct car_pair field_53c[7];       /* +0x53c */
    char unknown_574[2];                /* +0x574 */
    short field_576;                    /* +0x576 */
    short pit_position;                 /* +0x578 place along the pit lane */
    short field_57a;                    /* +0x57a */
    short field_57c[6];                 /* +0x57c */
    short field_588[6];                 /* +0x588 */
    short field_594[6];                 /* +0x594 */
    unsigned char field_5a0;            /* +0x5a0 */
    unsigned char stability;            /* +0x5a1 */
    short field_5a2;                    /* +0x5a2 */
    short field_5a4;                    /* +0x5a4 */
    short field_5a6;                    /* +0x5a6 */
    short field_5a8;                    /* +0x5a8 */
    short field_5aa;                    /* +0x5aa */
    char unknown_5ac[4];                /* +0x5ac */
    short field_5b0;                    /* +0x5b0 */
    short field_5b2;                    /* +0x5b2 */
    short field_5b4;                    /* +0x5b4 */
    char unknown_5b6[2];                /* +0x5b6 */
    short field_5b8[39];                /* +0x5b8 by car */
};

#pragma pack(pop)

extern struct car *cars;

/* Unused. They round this header up to a whole number of the compiler's symbol blocks, so that
 * including it leaves operand order alone. `python tools/match_read.py padding` works out how many. */
extern int car_padding_0, car_padding_1, car_padding_2, car_padding_3, car_padding_4,
    car_padding_5, car_padding_6, car_padding_7, car_padding_8, car_padding_9,
    car_padding_10, car_padding_11, car_padding_12;

#endif
