struct Node {
    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);

    char unknown_00[0x28];
    Node *child;
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

// Object 0x12ac: the count of its ids (+0x890), the slot each id has (+0x894), the slots being worked out (+0x898) and
// each id's phase (+0x89c).
struct Object_0004FC40 {
    char unknown_000[0x890];
    unsigned int count;
    int *slots;
    int *next;
    int *phases;

    int func_0004FC80(unsigned int index);
    void func_00055820(unsigned int index);
};

// Keeps slots for the id at `index` and its two neighbours (wrapping around): gives each a phase when it has none (0,
// then one more and one less modulo 3), keeps their slots or gets new ones (func_0004FC80), then takes out the node
// (0xc + slot) of every other slot and frees it.
void Object_0004FC40::func_00055820(unsigned int index)
{
    unsigned int i;
    for (i = 0; i < count; i++) {
        next[i] = -1;
    }
    int phase = phases[index];
    if (phase < 0) {
        phase = 0;
        phases[index] = phase;
    }
    if (index == count - 1) {
        if (phases[0] < 0)
            phases[0] = (phase + 4) % 3;
    } else {
        if (phases[index + 1] < 0)
            phases[index + 1] = (phase + 4) % 3;
    }
    if (index == 0) {
        if (phases[count - 1] < 0)
            phases[count - 1] = (phase + 2) % 3;
    } else {
        if (phases[index - 1] < 0)
            phases[index - 1] = (phase + 2) % 3;
    }
    if (slots[index] < 0)
        next[index] = func_0004FC80(index);
    else
        next[index] = slots[index];
    if (index == count - 1) {
        if (slots[0] < 0 && next[0] < 0)
            next[0] = func_0004FC80(0);
        else
            next[0] = slots[0];
    } else {
        if (slots[index + 1] < 0 && next[index + 1] < 0)
            next[index + 1] = func_0004FC80(index + 1);
        else
            next[index + 1] = slots[index + 1];
    }
    if (index == 0) {
        if (slots[count - 1] < 0 && next[count - 1] < 0)
            next[count - 1] = func_0004FC80(count - 1);
        else
            next[count - 1] = slots[count - 1];
    } else {
        if (slots[index - 1] < 0 && next[index - 1] < 0)
            next[index - 1] = func_0004FC80(index - 1);
        else
            next[index - 1] = slots[index - 1];
    }
    for (i = 0; i < count; i++) {
        if (slots[i] >= 0 && next[i] < 0) {
            Node *node = (Node *)data_0022FCE0->func_000128C0(slots[i] + 0xc);
            if (node) {
                node->func_00011BE0(node);
                node->func_00011C20(node->child);
            }
            slots[i] = -1;
            phases[i] = -1;
        }
        slots[i] = next[i];
    }
}
