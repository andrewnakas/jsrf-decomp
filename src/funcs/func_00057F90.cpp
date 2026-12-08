struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_00039BE0 {
    void func_00039D80(int *values, unsigned int count);
};

extern Object_00039BE0 data_001EFFB0;

struct Owner_00057F90 {
    char unknown_000[0x8d4];
    int targetId;
};

struct Target_00057F90 {
    char unknown_000[0xf14];
    int flag;
};

struct Entry_00057F90 {
    char unknown_00[8];
    int *values;
    unsigned int count;
    char unknown_10[4];
    int nextIndex;
    char unknown_18[4];
    int kind;
};

struct Object_0004ABA0 {
    char unknown_000[0x5c];
    int state;
    char unknown_060[0xf58];
    Entry_00057F90 *entry;

    void func_0004D880();
    void func_00053FB0(int index);
    void func_00057F90(int index);
};

// Dispatches an event/trigger code (0x7e, 0xe2..0xef, 0xf2..0xf8) into Object_0004ABA0's state machine at +0x5c,
// running func_0004D880, flagging the player's target (0xe5), or applying entry values and forwarding to func_00053FB0 (0xe6).
void Object_0004ABA0::func_00057F90(int index)
{
    switch (index) {
    case 0xe2:
        state = 0x10;
        break;
    case 0xe3:
        func_0004D880();
        state = 0x12;
        break;
    case 0xe4:
        state = 0x14;
        break;
    case 0xe5:
        {
            Owner_00057F90 *owner = (Owner_00057F90 *)data_0022FCE0->func_000128C0(0xc);
            if (owner) {
                Target_00057F90 *target = (Target_00057F90 *)data_0022FCE0->func_000128C0(owner->targetId);
                if (target) {
                    target->flag = 1;
                }
            }
            state = entry->kind != 0xa ? 0x1a : 0x18;
        }
        break;
    case 0xe6:
        data_001EFFB0.func_00039D80(entry->values, entry->count);
        func_00053FB0(entry->nextIndex);
        break;
    case 0xe7:
        func_0004D880();
        state = 0x1e;
        break;
    case 0xe8:
        state = 0x22;
        break;
    case 0xe9:
        state = 0x26;
        break;
    case 0xea:
        state = 0x2a;
        break;
    case 0xeb:
        state = 0x2e;
        break;
    case 0xec:
        state = 0x32;
        break;
    case 0xed:
        func_0004D880();
        state = 0x38;
        break;
    case 0xee:
        state = 0x3a;
        break;
    case 0xef:
        func_0004D880();
        state = 0x3c;
        break;
    case 0xf2:
        state = 0x42;
        break;
    case 0xf3:
        state = 0x48;
        break;
    case 0xf4:
        state = 0x4e;
        break;
    case 0xf5:
        state = 0x52;
        break;
    case 0xf6:
        state = 0x3e;
        break;
    case 0xf7:
        state = 0x58;
        break;
    case 0xf8:
        func_0004D880();
        state = 0x40;
        break;
    case 0x7e:
        state = 0x5c;
        break;
    }
}
