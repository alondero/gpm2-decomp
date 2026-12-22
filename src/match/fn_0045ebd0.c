// MATCH: exact
// Oracle function at virtual address 0x0045ebd0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0068040c;
extern unsigned int DAT_0069c994;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e5738;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_006f734c;
extern unsigned int DAT_00715088;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405c90(unsigned char param_1);
int FUN_00406630(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_00406770(unsigned char param_1);
int FUN_0045ed60(void);
int FUN_0045efe0(void);

void FUN_0045ebd0(void)
{
    struct {
        int address;
        int cache;
        int counter;
        int table[16];
        int count;
    } local_50;

    local_50.counter = 0;
    local_50.count = 0;
    local_50.table[0] = 0x31;
    local_50.table[1] = 0x32;
    local_50.table[2] = 0x33;
    local_50.table[3] = 0x34;
    local_50.table[4] = 0x35;
    local_50.table[5] = 0x36;
    local_50.table[6] = 0x37;
    local_50.table[7] = 0x38;
    local_50.table[8] = 0x71;
    local_50.table[9] = 0x77;
    local_50.table[10] = 0x65;
    local_50.table[0xb] = 0x72;
    local_50.table[0xc] = 0x74;
    local_50.table[0xd] = 0x79;
    local_50.table[0xe] = 0x75;
    local_50.table[0xf] = 0x69;
    DAT_0068040c = DAT_0069c994;
    local_50.cache = DAT_0069c994;
    LoadStringA(DAT_006f7348, 0x1ac2, &DAT_006dace0, 0xff);
    local_50.address = (int)&DAT_006dace0;
    FUN_00405b30(local_50.address, 0x140, 0x180, 0, FUN_0045ed60, FUN_0045efe0);
    FUN_00405c90(2);
    for (; local_50.counter < 0xd; local_50.counter = local_50.counter + 1) {
        if ((&DAT_0069eb3b)[local_50.counter * 0xe78] != '') {
            FUN_00406630(local_50.counter, 0x12, local_50.count * 0x12 + 0x32, DAT_006f734c - 0x24, 0x12);
            *(int *)(&DAT_006e5738 + (DAT_00715088 - 1) * 0x40) = local_50.table[local_50.count];
            if (local_50.cache + 0 == local_50.counter) {
                DAT_0069c994 = local_50.count;
            }
            local_50.count = local_50.count + 1;
        }
    }
    FUN_00406770(0);
}
