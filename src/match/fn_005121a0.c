// MATCH: exact
// Oracle function at virtual address 0x005121a0.

extern unsigned char DAT_00638b80[];
extern short focus_car;
extern char DAT_00646080[];
extern unsigned char DAT_0066e510[];
int draw_panel_text();

void draw_driver_messages_panel()
{
    int aa[4];

    aa[2] = DAT_00638b80[focus_car];
    aa[3] = DAT_0066e510[focus_car];
    aa[1] = 0x10;
    aa[0] = 0;
    for (; aa[0] < 0xa; aa[0]++) {
        aa[1] += 0x10;
        draw_panel_text(&DAT_00646080[aa[0] * 151], 0x14, aa[1], 0, 0xb);
    }
}
