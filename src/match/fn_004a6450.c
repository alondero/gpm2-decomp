// MATCH: exact
// Oracle function at virtual address 0x004a6450.

int memchr();
int sprintf();
int strcpy();
int strlen();

void format_money(char currency, char *text, char *prefix, unsigned int amount)
{
    unsigned char zero_2;
    unsigned char this_count;
    unsigned char the_len;
    char buf_2[20];
    void *this_scan;

    this_scan = memchr(buf_2, 0, 100);
    zero_2 = 0;
    sprintf(buf_2, "%ld", amount);
    the_len = (unsigned char)strlen(buf_2);
    this_count = (unsigned char)((the_len - 1) / 3);
    if (0 < this_count) {
        buf_2[(unsigned int)(the_len) + (unsigned int)this_count] = 0;
        while (0 < this_count) {
            the_len--;
            buf_2[(unsigned int)(the_len) + (unsigned int)this_count] = buf_2[the_len];
            the_len--;
            buf_2[(unsigned int)(the_len) + (unsigned int)this_count] = buf_2[the_len];
            the_len--;
            buf_2[(unsigned int)(the_len) + (unsigned int)this_count] = buf_2[the_len];
            this_count--;
            buf_2[(unsigned int)(the_len) + (unsigned int)this_count] = ',';
        }
    }
    if (*prefix == '~') {
        strcpy(text, buf_2);
    }
    else {
        sprintf(text, "%s%c%s", prefix, (int)currency, buf_2);
    }
}
