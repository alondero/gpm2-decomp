// MATCH: exact
// Oracle function at virtual address 0x00528070. Workflow: docs/MATCHING.md

extern unsigned char *DAT_00638ba8;
extern int DAT_0066d270[];
extern int DAT_0066d274[];
extern int DAT_0066d278[];
extern int DAT_0066d3a8;
extern int DAT_0069eb3b[];

void FUN_00528070(int record,int mode,int value)
{
    int slot;

    slot = DAT_0066d3a8;
    if (mode != 0x1c) {
        return;
    }
    if (mode == 0x1b) {
        goto write;
    }
    if (*(unsigned char *)&DAT_0069eb3b[
        *(short *)(DAT_00638ba8 + record * 0x606 + 0x24) * 926] != 1) {
        return;
    }
write:
    DAT_0066d270[slot * 3] = record;
    DAT_0066d274[slot * 3] = mode;
    DAT_0066d278[slot * 3] = value;
    DAT_0066d3a8++;
}
