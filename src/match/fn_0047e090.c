// MATCH: exact
// Oracle function at virtual address 0x0047e090.

extern char text_buffer[];
extern int app_instance;
int strcpy();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void goods_name(int goods, int text)
{
    int the_text;

    LoadStringA(app_instance, goods + 0x901, (int)text_buffer, 0xff);
    the_text = (int)text_buffer;
    strcpy(text, the_text);
}
