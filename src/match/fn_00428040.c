// MATCH: exact
// Oracle function at virtual address 0x00428040. Written by tools/match_decomp.py from the oracle's instructions.

extern char DAT_004280b0[];
extern char DAT_00428180[];
extern char DAT_006dace0[];
extern int DAT_006f7348;
extern int FUN_00405b30();
extern int FUN_00405c90();
extern int FUN_00406770();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_00428040(void)
{
#pragma pack(push, 1)
  struct {
    int local_4;
  } _f;
#pragma pack(pop)

  return;
  LoadStringA(DAT_006f7348, 0x198d, (int)DAT_006dace0, 0xff);
  _f.local_4 = (int)DAT_006dace0;
  FUN_00405b30(_f.local_4, 0x1e0, 0x100, 0, (int)DAT_004280b0, (int)DAT_00428180);
  FUN_00405c90(0x10);
  FUN_00406770(0);
}
