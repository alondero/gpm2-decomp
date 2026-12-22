// MATCH: exact
// Oracle function at virtual address 0x004e7f30.

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern char text_colour;
extern int draw_centred_text();
extern int text_width();
extern int strcpy();
extern int strlen();

void draw_wrapped_text(int text, int x, int y, char colour, int font, int right)
{
#pragma pack(push, 1)
    struct {
        int i;
        char local_d8[200];
        int local_10;
        int width;
        char local_8;
        char pad_1[3];
        int text;
    } _f;
#pragma pack(pop)

    _f.local_10 = 0;
    _f.text = (int)_f.local_d8;
    strcpy(_f.text, text);
    do {
        _f.width = text_width(_f.text, font);
        if (_f.width <= right) {
            text_colour = colour;
            draw_centred_text(_f.text, x, y, font);
            _f.local_10 = 1;
        }
        else {
            for (_f.i = strlen(_f.text) - 1; _f.i >= 0; _f.i--) {
                _f.local_8 = *(char *)(_f.i + _f.text);
                if (_f.local_8 == 0x20 || _f.local_8 == 0x2d) {
                    *(char *)(_f.i + _f.text) = 0;
                    _f.width = text_width(_f.text, font);
                    if (_f.width <= right) {
                        draw_centred_text(_f.text, x, y, font);
                        if (font == 9 || font == 0xa) {
                            y += 0x1b;
                        }
                        else {
                            y += 0xf;
                        }
                        _f.text += _f.i + 1;
                        if (*(char *)(_f.text) == 0) {
                            _f.local_10 = 1;
                        }
                        break;
                    }
                    else {
                        *(char *)(_f.i + _f.text) = _f.local_8;
                    }
                }
            }
        }
    } while (_f.local_10 == 0);
}
