// MATCH: partial (masked 98.2%, 5 differ)
// Oracle function at virtual address 0x004a83c0. Written by tools/match_decomp.py from the oracle's instructions.

extern short DAT_00647458;
extern int DAT_00661138;
extern int DAT_0066d1b0;
extern char DAT_00678a00[];
extern int DAT_006b75f0;
extern char DAT_006be700[];
extern int DAT_006dd4f4;
extern short DAT_00718778;
extern char DAT_00718bf0[];
extern char DAT_00718c04[];
struct block_19 { char bytes[19]; };
void *memset(void *, int, unsigned int);
#pragma intrinsic(memset)
extern int FUN_00403510();
extern int FUN_00412f40();
extern int FUN_004130c0();
extern int FUN_0044d670();
extern int sprintf();
extern int strcpy();

void FUN_004a83c0(void)
{
#pragma pack(push, 1)
  struct {
    char local_44[19];
    char local_31[13];
    int local_24;
    int local_20;
    int local_1c;
    int local_18;
    int local_14;
    int local_10;
    int local_c;
    int local_8;
    int local_4;
  } _f;
#pragma pack(pop)

  *(struct block_19 *)_f.local_44 = *(struct block_19 *)DAT_00718bf0;
  memset(_f.local_31, 0, 0xb);
  DAT_0066d1b0 = (int)DAT_00678a00;
  DAT_00661138 = DAT_0066d1b0;
  DAT_0066d1b0 += 4;
  _f.local_20 = FUN_00412f40(_f.local_20, 0x27e, 1);
  _f.local_10 = _f.local_20;
  _f.local_24 = FUN_00412f40(_f.local_24, 0x1cc, 1);
  _f.local_18 = _f.local_24;
  _f.local_14 = FUN_00412f40(_f.local_20, 0x27e, 1);
  _f.local_1c = FUN_00412f40(_f.local_24, 0x1cc, 1);
  DAT_00647458 = 0;
  *(short *)(DAT_0066d1b0) = _f.local_20;
  DAT_0066d1b0 += 2;
  *(short *)(DAT_0066d1b0) = _f.local_24;
  DAT_0066d1b0 += 2;
  do {
    do {
      for (_f.local_4 = -1; _f.local_4 < 2; _f.local_4++) {
        for (_f.local_8 = -1; _f.local_8 < 2; _f.local_8++) {
          _f.local_c = (_f.local_8 + _f.local_24) * 0x280 + _f.local_4 + _f.local_20;
          if (((*(unsigned char *)(_f.local_c + DAT_006b75f0) >= 0x60 && *(unsigned char *)(_f.local_c + DAT_006b75f0) <= 0x6d) || *(unsigned char *)(_f.local_c + DAT_006b75f0) == 0x70 || *(unsigned char *)(_f.local_c + DAT_006b75f0) == 0x71 || *(unsigned char *)(_f.local_c + DAT_006b75f0) == 0x72 || *(unsigned char *)(_f.local_c + DAT_006b75f0) == 0x73 ? 1 : 0) && (_f.local_4 != 0 || _f.local_8 != 0) && (_f.local_4 + _f.local_20 != _f.local_14 || _f.local_8 + _f.local_24 != _f.local_1c)) {
            _f.local_14 = _f.local_20;
            _f.local_1c = _f.local_24;
            _f.local_20 += _f.local_4;
            _f.local_24 += _f.local_8;
            _f.local_8 = 3;
            _f.local_4 = _f.local_8;
            *(short *)(DAT_0066d1b0) = _f.local_20;
            DAT_0066d1b0 += 2;
            *(short *)(DAT_0066d1b0) = _f.local_24;
            DAT_0066d1b0 += 2;
            DAT_00647458++;
            _f.local_c = _f.local_24 * 0x280 + _f.local_20;
            *(char *)(_f.local_c + DAT_006b75f0) = 0x10;
            *(char *)(_f.local_c + DAT_006dd4f4) = 0xb;
            FUN_0044d670(_f.local_20, _f.local_24, 2, 2);
          }
        }
      }
    } while (_f.local_10 != _f.local_20);
  } while (_f.local_18 != _f.local_24);
  *(short *)(DAT_00661138) = DAT_00647458 - 2;
  sprintf((int)_f.local_44, (int)DAT_00718c04, DAT_00718778);
  strcpy((int)DAT_006be700, (int)_f.local_44);
  FUN_004130c0(0);
  FUN_00403510((int)DAT_006be700, DAT_00661138, (DAT_0066d1b0 - DAT_00661138 >> 1) * 2);
}
