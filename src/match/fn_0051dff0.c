// MATCH: exact
// Oracle function at virtual address 0x0051dff0. Workflow: docs/MATCHING.md

extern int DAT_0054dfe0;
extern int DAT_0054dfe4;
extern int DAT_0054dfe8;
extern int DAT_0054dfec;
extern unsigned char DAT_0054e120;
int memset();

void FUN_0051dff0(int a,int b,int c,int d)
{
    if (a == 0) {
        DAT_0054e120 = 0;
        memset(&DAT_0054dfe0,0,0x140);
    } else {
        *(int *)((char *)&DAT_0054dfe0 + ((unsigned char)DAT_0054e120 << 4)) = a;
        *(int *)((char *)&DAT_0054dfe4 + ((unsigned char)DAT_0054e120 << 4)) = b;
        *(int *)((char *)&DAT_0054dfe8 + ((unsigned char)DAT_0054e120 << 4)) = c;
        *(int *)((char *)&DAT_0054dfec + ((unsigned char)DAT_0054e120 << 4)) = d;
        DAT_0054e120++;
        if ((unsigned char)DAT_0054e120 >= 0x14) {
            DAT_0054e120 = 0;
        }
    }
}
