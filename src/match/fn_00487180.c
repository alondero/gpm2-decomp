// MATCH: exact
// Oracle function at virtual address 0x00487180. Workflow: docs/MATCHING.md

typedef struct {
    char pad_0000[0x0006];
    short state_0006;
    char pad_0008[0x0014];
    short word_001c;
    short word_001e;
    char pad_0020[0x0002];
    short driver_0022;
    short team_0024;
    unsigned char seat_0026;
    char pad_0027[0x0001];
    short word_0028;
    char pad_002a[0x0034];
    unsigned char byte_005e;
    unsigned char byte_005f;
    unsigned char byte_0060;
    unsigned char byte_0061;
    char pad_0062[0x0002];
    short word_0064;
    char pad_0066[0x0012];
    short word_0078;
    char pad_007a[0x058c];
} Car487180;

typedef struct {
    short word_0000;
    short word_0002;
    char pad_0004[0x001a];
    short word_001e;
    char pad_0020[0x0042];
} Session487180;

typedef struct {
    short word_0000;
    short word_0002;
    short word_0004;
    short word_0006;
    short word_0008;
    short word_000a;
    short word_000c;
} Timing487180;

extern Car487180 *DAT_00638ba8;
extern Timing487180 DAT_00651250[];
extern Session487180 DAT_006515b6[];
extern short DAT_0066d26a;
extern unsigned char DAT_0066d3e0;
extern unsigned char DAT_0066d3ea;
extern unsigned char DAT_0066d3f4;
extern unsigned char DAT_0066d3fe;
extern short DAT_006dc7e0;
int FUN_004417d0();
int FUN_00489540();

void FUN_00487180()
{
    int pp;
    int mm;

    mm = 0;
    DAT_006515b6[DAT_006dc7e0].word_0000 = 3;
    DAT_006515b6[DAT_006dc7e0].word_0002 = DAT_006515b6[DAT_006dc7e0].word_0000;
    DAT_006515b6[DAT_006dc7e0].word_001e = 0;
    DAT_0066d26a = 0x27;
    for (; mm < 0x27; mm++) {
        DAT_00638ba8[mm].team_0024 = mm / 3;
        DAT_00638ba8[mm].seat_0026 = mm % 3;
        DAT_00638ba8[mm].driver_0022 = FUN_004417d0(DAT_00638ba8[mm].team_0024, DAT_00638ba8[mm].seat_0026) - 1;
        DAT_00638ba8[mm].word_0028 = 0;
        DAT_00638ba8[mm].word_0064 = 0;
        DAT_00638ba8[mm].word_0078 = 0;
        DAT_00638ba8[mm].byte_005e = 0xff;
        DAT_00638ba8[mm].byte_005f = 0xff;
        DAT_00638ba8[mm].byte_0060 = 0xff;
        DAT_00638ba8[mm].byte_0061 = 0xff;
        DAT_00638ba8[mm].word_001c = 0x5a;
        pp = 0;
        if (DAT_00638ba8[mm].team_0024 == DAT_0066d3e0) {
            pp = 1;
        } else if (DAT_00638ba8[mm].team_0024 == DAT_0066d3ea) {
            pp = 1;
        } else if (DAT_00638ba8[mm].team_0024 == DAT_0066d3f4) {
            pp = 1;
        } else if (DAT_00638ba8[mm].team_0024 == DAT_0066d3fe) {
            pp = 1;
        }
        if (pp == 0 || FUN_00489540(mm) == 0) {
            DAT_00638ba8[mm].state_0006 = 0x8e;
        } else {
            DAT_00638ba8[mm].state_0006 = 0x8d;
        }
        DAT_00651250[mm].word_0000 = DAT_00638ba8[mm].driver_0022;
        DAT_00651250[mm].word_0002 = DAT_00638ba8[mm].team_0024;
        DAT_00651250[mm].word_0004 = 0;
        DAT_00651250[mm].word_0006 = 0;
        DAT_00651250[mm].word_0008 = 0;
        DAT_00651250[mm].word_000a = 0;
        DAT_00651250[mm].word_000c = 0;
    }
}
