struct Object_00118CB0 {
    int func_001192E0(int group, int index, void *position);
};

struct Object_00070850 {
    void func_00070960(int index);
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

// A menu: the buttons at +0x48, a cursor over nine entries at +0x54 (three columns of three), of which the mask at
// +0x60 says which are there, and four player flags at +0x3b8.
struct Object_001379E0 {
    char unknown_000[0x44];
    int value_44;
    unsigned int buttons;
    int value_4c;
    int value_50;
    unsigned int entry;
    int value_58;
    char unknown_05c[4];
    unsigned int mask;
    char unknown_064[0x24c];
    int state;
    char unknown_2b4[0x104];
    int players[4];

    void func_00139CF0();
};

// Reacts to the buttons at +0x48 (the four bytes or-ed together): 0x0a sets +0x44 to 1 and plays sound 2 of group 8
// on object 4; 0x10 and 0x20 move the entry between the first and second column (when the mask has it) and play
// sound 3; 0x40 and 0x80 step the entry back and forth over the ones the mask has (2, 0 and 8, 3 wrap) and pass 3 to
// func_00070960; 1 or 4 flag the first player pressing them at +0x3b8 and, with +0x4c set and +0x50 not 1, set state
// 2 and +0x58 and play sound 1, otherwise clear +0x58, set +0x44 to 3 and pass 0 to func_00070960.
void Object_001379E0::func_00139CF0()
{
    if ((buttons | buttons >> 8 | buttons >> 16 | buttons >> 24) & 0xa) {
        value_44 = 1;
        Object_00118CB0 *object = (Object_00118CB0 *)data_0022FCE0->func_000128C0(4);
        if (object) {
            object->func_001192E0(8, 2, 0);
        }
        return;
    }
    if ((buttons | buttons >> 8 | buttons >> 16 | buttons >> 24) & 0x10 ||
        (buttons | buttons >> 8 | buttons >> 16 | buttons >> 24) & 0x20) {
        if (entry < 3 && (mask & 1 << (entry + 3))) {
            entry += 3;
        } else if (entry > 2 && entry < 6 && (mask & 1 << (entry - 3))) {
            entry -= 3;
        }
        Object_00118CB0 *object = (Object_00118CB0 *)data_0022FCE0->func_000128C0(4);
        if (object) {
            object->func_001192E0(8, 3, 0);
        }
        return;
    }
    if ((buttons | buttons >> 8 | buttons >> 16 | buttons >> 24) & 0x40) {
        if (entry > 0) {
            if (entry == 3) {
                entry = 8;
            } else {
                entry--;
            }
        } else {
            entry = 2;
        }
        while (!(mask & 1 << entry)) {
            if (--entry == -1) {
                entry = 8;
            }
        }
        ((Object_00070850 *)this)->func_00070960(3);
        return;
    }
    if ((buttons | buttons >> 8 | buttons >> 16 | buttons >> 24) & 0x80) {
        if (entry < 8) {
            if (entry == 2) {
                entry = 0;
            } else {
                entry++;
            }
        } else {
            entry = 3;
        }
        while (!(mask & 1 << entry)) {
            if (++entry > 8) {
                entry = 3;
            }
        }
        ((Object_00070850 *)this)->func_00070960(3);
        return;
    }
    if ((buttons | buttons >> 8 | buttons >> 16 | buttons >> 24) & 5) {
        for (int k = 0; k < 4; k++) {
            players[k] = 0;
        }
        if (value_4c != 0 && value_50 != 1) {
            state = 2;
            value_58 = 1;
            unsigned int pressed = buttons;
            int i = 0;
            for (unsigned int shift = 0; shift < 32; shift += 8, i++) {
                if (pressed >> shift & 5) {
                    players[i] = 1;
                    break;
                }
            }
            Object_00118CB0 *object = (Object_00118CB0 *)data_0022FCE0->func_000128C0(4);
            if (object) {
                object->func_001192E0(8, 1, 0);
            }
        } else {
            value_58 = 0;
            value_44 = 3;
            ((Object_00070850 *)this)->func_00070960(0);
        }
    }
}
