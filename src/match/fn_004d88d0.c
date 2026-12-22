// MATCH: exact
// Oracle function at virtual address 0x004d88d0. Written by tools/match_decomp.py from the oracle's instructions.

extern char DAT_005beb92[];
extern char DAT_005beb96[];
extern char DAT_005beb9a[];
extern char DAT_005beb9e[];
extern char DAT_005beba2[];
extern int DAT_0069c99c;
extern char DAT_006dace0[];
extern int DAT_006f7348;
extern int FUN_004039a0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_004d88d0(int param_1)
{
#pragma pack(push, 1)
  struct {
    int local_78;
    int local_74;
    int local_70;
    int local_6c;
    int local_68;
    char local_64[100];
  } _f;
#pragma pack(pop)

  _f.local_68 = 0x91;
  LoadStringA(DAT_006f7348, 0xa0a, (int)DAT_006dace0, 0xff);
  _f.local_6c = (int)DAT_006dace0;
  FUN_004039a0(_f.local_6c, 0x78, 0x64, 0);
  _f.local_68 += 0x14;
  LoadStringA(DAT_006f7348, 0xa0b, (int)DAT_006dace0, 0xff);
  _f.local_70 = (int)DAT_006dace0;
  FUN_004039a0(_f.local_70, 0x78, _f.local_68, 0);
  _f.local_68 += 0x14;
  LoadStringA(DAT_006f7348, 0xa0c, (int)DAT_006dace0, 0xff);
  _f.local_74 = (int)DAT_006dace0;
  FUN_004039a0(_f.local_74, 0x78, _f.local_68, 0);
  LoadStringA(DAT_006f7348, 0xa0d, (int)DAT_006dace0, 0xff);
  _f.local_78 = (int)DAT_006dace0;
  sprintf((int)_f.local_64, _f.local_78, *(int *)(DAT_005beb92 + param_1 * 0xb7c + DAT_0069c99c * 0x2a), *(int *)(DAT_005beb96 + param_1 * 0xb7c + DAT_0069c99c * 0x2a), *(int *)(DAT_005beb9a + param_1 * 0xb7c + DAT_0069c99c * 0x2a), *(int *)(DAT_005beb9e + param_1 * 0xb7c + DAT_0069c99c * 0x2a), *(int *)(DAT_005beba2 + param_1 * 0xb7c + DAT_0069c99c * 0x2a));
  _f.local_68 += 0x14;
  FUN_004039a0((int)_f.local_64, 0x78, _f.local_68, 0);
}
