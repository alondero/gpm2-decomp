// MATCH: exact
// Oracle function at virtual address 0x004197a0. Written by tools/match_decomp.py from the oracle's instructions.

extern char DAT_0069f339[];
extern char DAT_006adb20[];
extern char DAT_006adb21[];
extern char DAT_006adb36[];
extern char DAT_006adb57[];
extern char DAT_006adb5a[];
extern char DAT_006adb7e[];
extern char DAT_006adb7f[];
extern char DAT_006adb84[];
extern char DAT_006adb85[];
extern int DAT_006b7428;
extern short DAT_006dc7e0;
extern int memset();
extern int rand();
struct block_174 { char bytes[174]; };

void FUN_004197a0(void)
{
#pragma pack(push, 1)
  struct {
    int local_8;
    int local_4;
  } _f;
#pragma pack(pop)

  _f.local_8 = 0;
  _f.local_4 = 0x4e;
  do {
    DAT_006b7428 = rand() * 0x1e / 0x7fff + 0x1e;
  } while (*(unsigned char *)(DAT_006adb21 + DAT_006b7428 * 0xae) <= 0xd);
  *(struct block_174 *)(DAT_006adb20 + _f.local_4 * 0xae) = *(struct block_174 *)(DAT_006adb20 + DAT_006b7428 * 0xae);
  *(char *)(DAT_006adb57 + _f.local_4 * 0xae) = 0;
  *(char *)(DAT_006adb21 + _f.local_4 * 0xae) = 0xe;
  *(short *)(DAT_006adb5a + _f.local_4 * 0xae) = 0;
  memset((int)(DAT_006adb20 + _f.local_4 * 0xae + 0x3c), -1, 0x11);
  *(char *)(DAT_006adb7e + _f.local_4 * 0xae) = 0;
  *(char *)(DAT_006adb7f + _f.local_4 * 0xae) = 0xff;
  *(char *)(DAT_006adb84 + _f.local_4 * 0xae) = 0;
  *(char *)(DAT_006adb85 + _f.local_4 * 0xae) = 0;
  *(char *)(DAT_006adb36 + _f.local_4 * 0xae) = 0;
  *(char *)(DAT_0069f339 + _f.local_4 + DAT_006dc7e0 * 0xe78) = 0;
}
