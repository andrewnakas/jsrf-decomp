struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_00043700 {
    int func_00043700();
};

extern Object_00043700 data_001FC724;

struct Object_00047110 {
    void func_00157F30_1(int index, const void *slot, char *out);
};

extern Object_00047110 data_001F97A8;

struct Sound_001FBCA8 {
    int unknown_00;
    char unknown_04[0xc];
    int unknown_10;
    int unknown_14;
};

extern Sound_001FBCA8 *data_001FBCA8[];

void func_0006F450(int sound, int first, int flags, int value);
int func_00119540(int group, int index, void *position);
int func_00145CCB(char *buffer, const char *format, ...);

struct Object_00067850 {
    int func_00067850(int index);
};

struct Object_0011ED70 {
    void func_0011ED70(int value);
};

struct PageGroup_000676A0 {
    int unknown_00;
    int count;
    int index;
    int unknown_0c;
};

struct Settings_000676A0 {
    PageGroup_000676A0 groups[3];
};

struct Item_00067730 {
    int unknown_00;
    int nextPage;
    int enabled;
    char unknown_0c[0x14];
};

struct Slot_00047080 {
    int unknown_00[2];
    int unknown_08;
    int unknown_0c;
    char unknown_10[0x40];
};

struct Info_00047080 {
    Slot_00047080 slots[9];
};

struct Slot_00067860 {
    int used;
    char unknown_04[0xc];
};

struct Object_00067980 {
    void func_000673D0(int kind, int enable);
    void func_00067730(int mode);
    void func_00067860(int mode);
    void func_00067A40(int mode);
    void func_00068250();

    char unknown_000[0x98];
    int state;
    int unknown_9c;
    int unknown_a0;
    int unknown_a4;
    int page;
    char unknown_0ac[0x290];
    Settings_000676A0 *settings;
    Item_00067730 *buffers[3];
    Info_00047080 info;
    char unknown_61c[0x50];
    int childIds[3];
    char unknown_678[0x10];
    Slot_00067860 slots[3];
    int unknown_6b8;
};

// Handles confirm on the current save/load menu page (+0xa8): page 0 picks a storage device and opens page 1,
// page 1 opens the confirm dialog (page 2) with prompt 5/6/7, and page 2 starts save (state 4) or load (state 5)
// and closes the dialog before playing confirm sound (8, 0).
void Object_00067980::func_00068250()
{
    switch (page) {
    case 0: {
        int slot = ((Object_00067850 *)this)->func_00067850(settings->groups[0].index);
        if (info.slots[slot].unknown_0c > 0) {
            unknown_6b8 = 0;
            func_00067A40(0);
        } else {
            unknown_6b8 = 1;
            func_00067860(1);
        }
        func_000673D0(page, 0);
        page = buffers[0][settings->groups[0].index].nextPage;
        func_000673D0(page, 1);
        func_00067730(unknown_6b8);
        settings->groups[page].index = 0;
        if (unknown_a4 == 1) {
            while (!buffers[1][settings->groups[page].index].enabled) {
                settings->groups[page].index++;
            }
        }
        break;
    }
    case 1: {
        page = buffers[1][settings->groups[1].index].nextPage;
        settings->groups[page].index = 1;
        func_000673D0(page, 1);
        Object_0011ED70 *dialog = (Object_0011ED70 *)data_0022FCE0->func_000128C0(childIds[2]);
        if (dialog) {
            if (!unknown_a4) {
                if (slots[settings->groups[1].index].used == 1) {
                    dialog->func_0011ED70(7);
                } else {
                    dialog->func_0011ED70(6);
                }
            } else {
                dialog->func_0011ED70(5);
            }
        }
        break;
    }
    case 2: {
        Object_0011ED70 *dialog = (Object_0011ED70 *)data_0022FCE0->func_000128C0(childIds[2]);
        if (dialog) {
            dialog->func_0011ED70(-1);
        }
        if (!settings->groups[page].index) {
            if (!unknown_a4) {
                int idx = settings->groups[0].index;
                if (!idx) {
                    func_0006F450(data_001FBCA8[data_001FC724.func_00043700()]->unknown_14, -1, 0x28000000, -1);
                } else {
                    char slotName[0x40];
                    char message[0x100];
                    int drive = idx - 1;
                    data_001F97A8.func_00157F30_1(drive, info.slots[drive].unknown_10, slotName);
                    func_00145CCB(message, (const char *)data_001FBCA8[data_001FC724.func_00043700()]->unknown_10,
                                  slotName);
                    func_0006F450((int)message, -1, 0x28000000, -1);
                }
                state = 4;
                unknown_a0 = 0;
            } else {
                func_0006F450(data_001FBCA8[data_001FC724.func_00043700()]->unknown_00, -1, 0x28000000, -1);
                state = 5;
                unknown_a0 = 0;
            }
        }
        func_000673D0(page, 0);
        page = 1;
        break;
    }
    }
    func_00119540(8, 0, 0);
}
