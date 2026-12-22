// MATCH: exact
// Oracle function at virtual address 0x005353e0.

extern int dde_queue_length;
extern char dde_is_ready;
int sprintf();
void log_network_text();

void __stdcall dde_timer_step(int param_1, int param_2, int param_3, int param_4)
{
    char text[100];

    sprintf(text, "q_dde_ptr = %d", dde_queue_length);
    log_network_text(text);
    dde_is_ready = 1;
}
