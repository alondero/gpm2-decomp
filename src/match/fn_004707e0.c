// MATCH: exact
// Oracle function at virtual address 0x004707e0.

extern unsigned short page_context;
extern unsigned int page_choice_2;
int show_finance_page(void);
int show_insurance_page(void);
int show_bank_loans_page(void);

void FUN_004707e0(int param_1)
{  switch (param_1) {
    case 0:
        show_bank_loans_page();
        break;
    case 1:
        page_context = 0;
        show_finance_page();
        break;
    case 2:
        page_choice_2 = 1;
        show_insurance_page();
        break;
    }
}
