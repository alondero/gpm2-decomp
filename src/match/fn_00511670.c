// MATCH: exact
// Oracle function at virtual address 0x00511670. Workflow: docs/MATCHING.md

extern signed char DAT_006ad151[];
int FUN_00441710();
int FUN_00511610();
void qsort(void *base,int count,int size,int (*compare)());

#pragma pack(push,1)
struct team_order_entry {
    int score;
    unsigned char value;
    unsigned char unused;
};
#pragma pack(pop)

void FUN_00511670(int unused,char *out)
{
    struct team_order_entry entries[39];
    int index;
    int ii;

    for (ii = 0; ii < 0xd; ii++) {
        index = FUN_00441710(ii);
        entries[ii].value = DAT_006ad151[index * 76];
        entries[ii].score = ((*(short *)(DAT_006ad151 + index * 76 + 0x21) + 0) * 1) * 5 +
                            (*(short *)(DAT_006ad151 + index * 76 + 0x1f) * 1) * 2 +
                            DAT_006ad151[index * 76 + 0xf] * 5 +
                            *(short *)(DAT_006ad151 + index * 76 + 0x23) * 10 +
                            *(short *)(DAT_006ad151 + index * 76 + 0x1d);
    }
    qsort(entries,0xd,6,FUN_00511610);
    for (ii = 0; ii < 0xd; ii++) {
        *out = entries[ii].value;
        out++;
    }
}
