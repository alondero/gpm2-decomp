// MATCH: exact
// Oracle function at virtual address 0x00537770.

int find_machine_by_conversation();

void look_up_disconnected_machine(int conversation)
{
    int machine;

    machine = find_machine_by_conversation(conversation);
}
