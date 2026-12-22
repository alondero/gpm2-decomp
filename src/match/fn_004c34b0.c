// MATCH: partial (masked 88.0%, 41 differ)
// Oracle function at virtual address 0x004c34b0. Written by tools/match_decomp.py from the oracle's instructions.

extern short DAT_0069ced0;
extern char DAT_0069ced4[];
extern char DAT_0069cee7[];
extern char DAT_0069cef7;
extern short DAT_0069cefa;
extern unsigned short DAT_0069cefc;
extern unsigned short DAT_0069cefe;
extern short DAT_0069cf00;
extern short DAT_0069cf02;
extern char DAT_0069eb3b[];
extern char DAT_0069f050[];
extern char DAT_00715f80[];
extern int FUN_004c3a00();
extern int FUN_004c3bb0();
extern int rand();

void FUN_004c34b0(void)
{
#pragma pack(push, 1)
  struct {
    int local_10;
    int local_c;
    int local_8;
    int local_4;
  } _f;
#pragma pack(pop)

  _f.local_c = 0;
  _f.local_10 = 0;
  for (; _f.local_c < 0x13; _f.local_c++) {
    *(char *)(DAT_0069cee7 + _f.local_c) = *(char *)(DAT_0069ced4 + _f.local_c);
  }
  for (_f.local_c = 0; _f.local_c < 3; _f.local_c++) {
    do {
      do {
        do {
          do {
            do {
              do {
                do {
                  _f.local_4 = rand() * 0x13 / 0x7fff;
                } while (_f.local_4 == 0x12);
              } while (_f.local_4 == 0xa);
            } while (_f.local_4 == 0xb);
          } while (_f.local_4 == 0x10);
        } while (_f.local_4 >= 0x13);
      } while (_f.local_4 == 8);
    } while (_f.local_4 == 9);
    *(char *)(DAT_0069cee7 + _f.local_4) = *(char *)(DAT_0069cee7 + _f.local_4) - (rand() * 3 / 0x7fff + 1);
    if (*(char *)(DAT_0069cee7 + _f.local_4) < 2) {
      *(char *)(DAT_0069cee7 + _f.local_4) = 2;
    }
  }
  do {
    do {
      do {
        do {
          do {
            do {
              do {
                _f.local_4 = rand() * 0x13 / 0x7fff;
              } while (_f.local_4 == 0x12);
            } while (_f.local_4 == 0xa);
          } while (_f.local_4 == 0xb);
        } while (_f.local_4 == 0x10);
      } while (_f.local_4 >= 0x13);
    } while (_f.local_4 == 8);
  } while (_f.local_4 == 9);
  *(char *)(DAT_0069cee7 + _f.local_4) = rand() * 3 / 0x7fff + *(char *)(DAT_0069cee7 + _f.local_4) + 1;
  if (*(char *)(DAT_0069cee7 + ((&_f.local_4)[0] + 0)) >= *(unsigned char *)(DAT_00715f80 + _f.local_4) - 1) {
    *(char *)(DAT_0069cee7 + _f.local_4) = *(unsigned char *)(DAT_00715f80 + _f.local_4) - 1;
  }
  DAT_0069cf02 = DAT_0069cefa;
  if (rand() * 6 / 0x7fff == 1 && DAT_0069cf02 > 0x1f4) {
    DAT_0069cf02 = DAT_0069cf02 - 0x19;
  }
  else {
    if (rand() * 0xc / 0x7fff == 1 && DAT_0069cf02 < 0x320) {
      DAT_0069cf02 = DAT_0069cf02 + 0x19;
    }
  }
  DAT_0069cf00 = DAT_0069ced0;
  if (rand() * 0x14 / 0x7fff == 1) {
    DAT_0069cf00 = DAT_0069cf00 - 5;
  }
  else {
    if (rand() * 0x28 / 0x7fff == 1) {
      DAT_0069cf00 = DAT_0069cf00 + 5;
    }
  }
  DAT_0069cefe = (short)DAT_0069cefc;
  _f.local_8 = FUN_004c3bb0(0);
  _f.local_4 = rand() * 2 / 0x7fff + 1;
  for (_f.local_c = 0; _f.local_c < 9; _f.local_c++) {
    if (FUN_004c3a00(_f.local_c) != 0 && (1 << (char)_f.local_c & DAT_0069cefc) == 0) {
      DAT_0069cefe = DAT_0069cefe ^ 1 << (char)_f.local_c;
      _f.local_4 = 1;
      break;
    }
  }
  for (_f.local_c = 0; _f.local_c < 9 && _f.local_4 > 0; _f.local_c++) {
    if (*(unsigned char *)(DAT_0069f050 + _f.local_c + _f.local_8 * 0xe78) >= 0x14 && (1 << (char)_f.local_c & DAT_0069cefc) == 0) {
      DAT_0069cefe = DAT_0069cefe ^ 1 << (char)_f.local_c;
      _f.local_4--;
      break;
    }
  }
  for (_f.local_c = 0xf; _f.local_c >= 0; _f.local_c--) {
    _f.local_8 = FUN_004c3bb0(_f.local_c);
    if (*(unsigned char *)(DAT_0069eb3b + _f.local_8 * 0xe78) != 2) {
      break;
    }
  }
  _f.local_4 = rand() * 2 / 0x7fff + 1;
  for (_f.local_c = 0; _f.local_c < 9 && _f.local_4 > 0; _f.local_c++) {
    if (*(unsigned char *)(DAT_0069f050 + _f.local_c + _f.local_8 * 0xe78) >= 0xa && (FUN_004c3a00(_f.local_c) == 0 || (1 << (char)_f.local_c & DAT_0069cefc) != 0) && ((1 << (char)_f.local_c & DAT_0069cefe) != 0 || (1 << (char)_f.local_c & DAT_0069cefc) != 0)) {
      DAT_0069cefe = DAT_0069cefe & ~(1 << (char)_f.local_c);
      _f.local_4--;
      break;
    }
  }
  if (rand() * 6 / 0x7fff == 1) {
    DAT_0069cef7 = DAT_0069cef7 ^ 1;
  }
}
