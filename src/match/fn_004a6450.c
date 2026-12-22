// MATCH: exact
// Oracle function at virtual address 0x004a6450.

extern unsigned char DAT_00718b64;
extern char s__s_c_s_00718b68[];
int memchr();
int sprintf();
int strcpy();
int strlen();

void FUN_004a6450(char param_1, char *param_2, char *param_3, unsigned int param_4)
{
    struct {
        unsigned char len;
        unsigned char padL1;
        unsigned char padL2;
        unsigned char padL3;
        char buf[20];
        void *scan;
        unsigned char zero;
        unsigned char padZ1;
        unsigned char padZ2;
        unsigned char padZ3;
        unsigned char count;
        unsigned char padC1;
        unsigned char padC2;
        unsigned char padC3;
    } s;

    s.scan = memchr(s.buf, 0, 100);
    s.zero = 0;
    sprintf(s.buf, &DAT_00718b64, param_4);
    s.len = (unsigned char)strlen(s.buf);
    s.count = (unsigned char)((s.len - 1) / 3);
    if (0 < s.count) {
        s.buf[(unsigned int)(s.len + 0) + (unsigned int)s.count] = 0;
        while (0 < s.count) {
            s.len--;
            s.buf[(unsigned int)(s.len + 0) + (unsigned int)s.count] = s.buf[s.len];
            s.len--;
            s.buf[(unsigned int)(s.len + 0) + (unsigned int)s.count] = s.buf[s.len];
            s.len--;
            s.buf[(unsigned int)(s.len + 0) + (unsigned int)s.count] = s.buf[s.len];
            s.count--;
            s.buf[(unsigned int)(s.len + 0) + (unsigned int)s.count] = ',';
        }
    }
    if (*param_3 == '~') {
        strcpy(param_2, s.buf);
    }
    else {
        sprintf(param_2, s__s_c_s_00718b68, param_3, (int)param_1, s.buf);
    }
}
