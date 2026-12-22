// MATCH: exact
// Oracle function at virtual address 0x004e7f30.

extern char text_colour;
extern int draw_centred_text();
extern int text_width();
extern int strcpy();
extern int strlen();

void draw_wrapped_text(int param_1, int param_2, int param_3, char param_4, int param_5, int param_6)
{
#pragma pack(push, 1)
    struct {
        int local_dc;
        char local_d8[200];
        int local_10;
        int local_c;
        char local_8;
        char pad_1[3];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_10 = 0;
    _f.local_4 = (int)_f.local_d8;
    strcpy(_f.local_4, param_1);
    do {
        _f.local_c = text_width(_f.local_4, param_5);
        if (_f.local_c <= param_6) {
            text_colour = param_4;
            draw_centred_text(_f.local_4, param_2, param_3, param_5);
            _f.local_10 = 1;
        }
        else {
            for (_f.local_dc = strlen(_f.local_4) - 1; _f.local_dc >= 0; _f.local_dc--) {
                _f.local_8 = *(char *)(_f.local_dc * 1 + _f.local_4);
                if (_f.local_8 == 0x20 || _f.local_8 == 0x2d) {
                    *(char *)(_f.local_dc * 1 + _f.local_4) = 0;
                    _f.local_c = text_width(_f.local_4, param_5);
                    if (_f.local_c <= param_6) {
                        draw_centred_text(_f.local_4, param_2, param_3, param_5);
                        if (param_5 == 9 || param_5 == 0xa) {
                            param_3 += 0x1b;
                        }
                        else {
                            param_3 += 0xf;
                        }
                        _f.local_4 += _f.local_dc + 1;
                        if (*(char *)(_f.local_4) == 0) {
                            _f.local_10 = 1;
                        }
                        break;
                    }
                    else {
                        *(char *)(_f.local_dc * 1 + _f.local_4) = _f.local_8;
                    }
                }
            }
        }
    } while (_f.local_10 == 0);
}
