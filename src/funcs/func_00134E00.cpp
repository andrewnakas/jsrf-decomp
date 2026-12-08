// One controller's state (0x40 bytes); +0 holds the buttons pressed this frame.
struct Entry_00251DE8 {
    unsigned char flags;
    char unknown_01[0x3f];
};

struct Object_00118CB0 {
    int func_001192E0(int group, int index, void *position);
};

struct Object_00137910 {
    int func_00137920();
};

struct Game {
    void *func_000128C0(int id);
};

struct Slot_00134970 {
    int state;
    char unknown_04[0xc];
    int id;
    char unknown_14[0x24];
};

struct Object_00134880 {
    char unknown_000[0x64];
    unsigned int state;
    char unknown_068[0x4e4];
    Slot_00134970 slots[4];

    int func_00134E00();
};

extern Game *data_0022FCE0;
extern Entry_00251DE8 data_00251DE8[];
extern int data_0022C6E4[];

// While object 0x1deb is in mode 3: when any of the four players whose id (+0x10) is set (not negative) and
// whose state is not 1 presses 2 or 8, moves to state 6, plays sound 2 of group 8 on object 4 and returns 1;
// else 0.
int Object_00134880::func_00134E00()
{
    if (((Object_00137910 *)data_0022FCE0->func_000128C0(0x1deb))->func_00137920() == 3) {
        int count = 0;
        if (slots[0].id >= 0 && slots[0].state != 1
            && (data_00251DE8[data_0022C6E4[0]].flags & 2 || data_00251DE8[data_0022C6E4[0]].flags & 8)) {
            count++;
        }
        if (slots[1].id >= 0 && slots[1].state != 1
            && (data_00251DE8[data_0022C6E4[1]].flags & 2 || data_00251DE8[data_0022C6E4[1]].flags & 8)) {
            count++;
        }
        if (slots[2].id >= 0 && slots[2].state != 1
            && (data_00251DE8[data_0022C6E4[2]].flags & 2 || data_00251DE8[data_0022C6E4[2]].flags & 8)) {
            count++;
        }
        if (slots[3].id >= 0 && slots[3].state != 1
            && (data_00251DE8[data_0022C6E4[3]].flags & 2 || data_00251DE8[data_0022C6E4[3]].flags & 8)) {
            count++;
        }
        if (count) {
            state = 6;
            Object_00118CB0 *object = (Object_00118CB0 *)data_0022FCE0->func_000128C0(4);
            if (object) {
                object->func_001192E0(8, 2, 0);
            }
            return 1;
        }
    }
    return 0;
}
