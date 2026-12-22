// MATCH: exact
// Oracle function at virtual address 0x00403d00.

int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int text_width(int param_1, unsigned int param_2);

void draw_centred_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4)
{
    struct {
        int width;
        unsigned int text;
    } local;

    local.text = param_1;
    local.width = 0;
    local.width = text_width(param_1, param_4);
    param_2 = param_2 - (local.width >> 1);
    draw_text(param_1, param_2, param_3, param_4);
    return;
}
