// MATCH: exact
// Oracle function at virtual address 0x00447e90.

extern char DAT_00448020[];
extern char DAT_00448320[];
extern char DAT_006dace0[];
extern int DAT_006f7348;
extern int DAT_0071508c;
extern char DAT_00716258;
extern char DAT_0071625a;
extern char DAT_00717338[];
extern char DAT_0071733c[];
extern int FUN_00405b30();
extern int FUN_00406630();
extern int FUN_00406770();
extern int FUN_00448530();
extern int FUN_004488d0();
extern int FUN_00449fb0();
extern int FUN_00450010();
extern int FUN_0046f4f0();
extern int FUN_004ab610();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

int FUN_00447e90(void)
{
#pragma pack(push, 1)
    struct {
        int local_18;
        char local_14[20];
    } _f;
#pragma pack(pop)

    return 0;
    FUN_004488d0();
    if (FUN_004ab610() == 1) {
        FUN_00448530();
        return 0;
    }
    LoadStringA(DAT_006f7348, 0x127a, (int)DAT_006dace0, 0xff);
    _f.local_18 = (int)DAT_006dace0;
    FUN_00405b30(_f.local_18, 0x1a4, 0xa8, 0, (int)DAT_00448020, (int)DAT_00448320);
    DAT_0071508c |= 0x20;
    FUN_00449fb0(1);
    FUN_00406630(0, 0x14, 0x46, 0x78, 0x14);
    FUN_00406630(0, 0x14, 0x5f, 0x78, 0x14);
    sprintf((int)_f.local_14, (int)DAT_00717338, DAT_00716258);
    FUN_0046f4f0(0x8c, 0x46, 0xb4, 0x58, 0, 2, (int)_f.local_14, 0);
    FUN_00406630(0, 0xe6, 0x46, 0x78, 0x14);
    FUN_00406630(0, 0xe6, 0x5f, 0x78, 0x14);
    sprintf((int)_f.local_14, (int)DAT_0071733c, DAT_0071625a);
    FUN_0046f4f0(0x159, 0x46, 0x181, 0x58, 0, 2, (int)_f.local_14, 0);
    if (DAT_00716258 == 0) {
        FUN_00450010(3);
    }
    if (DAT_0071625a == 0) {
        FUN_00450010(6);
    }
    FUN_00406770(0);
    return 1;
}
