/* sym: ?func_00011C90@Object_00071040@@UAEXXZ = 0x00071CB0 */
struct Node {
    Node(Node *owner, int id, unsigned int flags);
    virtual ~Node();
    virtual void func_00011C90();

    unsigned int flags;
    int id;
    unsigned int mask;
    float depth;
    int sortKey;
    char unknown_18[0xc];
    Node *parent;
    Node *child;
    Node *previous;
    Node *next;
    char unknown_34[0x10];
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

extern char data_001BC860[];

unsigned long __stdcall func_001BD5FF(void *type);
void func_00024620(unsigned int color, float step);
int func_00024650();

struct Object_00137910 {
    void func_00137910(int value);
    int func_00137920();
};

struct Object_00118CB0 {
    int func_001192E0(int group, int index, void *position);
};

// A node whose word at +0x44 func_0003E430 sets.
struct Object_0003E430 : Node {
    int unknown_44;

    void func_0003E430(int value);
};

// A player's entry of the menu (func_00119BD0 keeps the value at +0x5c, func_00119C00 gives the slot).
struct Object_001197F0 : Object_0003E430 {
    char unknown_48[0x14];
    int value;

    void func_00119BD0(int value);
    int func_00119C00();
};

struct Slot_00071850 {
    unsigned int id;
    int unknown_04;
    int enabled;
    int owner;
    char unknown_10[0x10];
    int unknown_20;
    int unknown_24;
};

struct Object_00012170 : Node {
    Object_00012170(Node *owner, int id, unsigned int flags);

    char unknown_44[0x50];
    int unknown_94;
};

// The members of Object_00071040 that are named after 0x70850.
struct Object_00070850 : Object_00012170 {
    int state;
    int count_9c;
    int arr_a0[4];
    int firsts[4];
    int seconds[4];
    int ownerSlots[4];
    char unknown_0e0[8];
    Slot_00071850 slots[24];
    char unknown_4a8[0x24];
    int port;
    int previous;
    char unknown_4d4[0xc];
    unsigned int choice;
    int ids[4];

    void func_00070960(int index);
    void func_00071850();
};

// The class whose table is at 0x1CCA80 (constructor 0x70E30, destructor 0x71040).
struct Object_00071040 : Object_00070850 {
    virtual void func_00011C90();

    void func_0006FA70();
    unsigned int func_0006FAC0();
    void func_0006FDB0();
    void func_00070320();
    int func_000708C0();
    int func_00071090();
};

// Slot 1: steps the state at +0x98 with object 0x1deb (func_00137920, func_00137910). State 2 waits for the players
// (func_000708C0) and enables their entries; 3 reads the menu input (func_0006FAC0): confirm runs the choice at
// +0x4e0 (0 fades out to state 4, 1 goes back to state 2, 2 hands each player's slot to +0xd0 and leaves through
// state 6), cancel goes back to state 2, up and down move the choice (wrapping in 0..2); state 10 waits for the pad at
// +0x4cc and returns to the state kept at +0x4d0.
void Object_00071040::func_00011C90()
{
    Object_00137910 *menu = (Object_00137910 *)data_0022FCE0->func_000128C0(0x1deb);
    switch (state) {
    case 6:
        if (menu->func_00137920() == 2) {
            state = 7;
        }
        break;
    case 0:
        state = 6;
        break;
    case 2:
        func_00071090();
        if (func_000708C0()) {
            state = 3;
            for (unsigned int i = 0; i < 4; i++) {
                Object_001197F0 *entry = (Object_001197F0 *)data_0022FCE0->func_000128C0(ids[i]);
                if (entry) {
                    entry->func_00119BD0(1);
                }
            }
            choice = 0;
        }
        break;
    case 3: {
        func_00071090();
        func_00070320();
        unsigned int input = func_0006FAC0();
        if (input & 5) {
            switch (choice) {
            case 0:
                func_0006FDB0();
                state = 4;
                func_00024620(0xff000000, 0.05f);
                func_00070960(1);
                return;
            case 1:
                state = 2;
                for (unsigned int i = 0; i < 4; i++) {
                    Object_001197F0 *entry = (Object_001197F0 *)data_0022FCE0->func_000128C0(ids[i]);
                    if (entry) {
                        if (!entry->value) {
                            entry->func_00119BD0(0);
                        }
                        entry->func_0003E430(4);
                    }
                }
                func_00070960(2);
                return;
            case 2:
                state = 6;
                func_0006FA70();
                menu->func_00137910(3);
                func_0006FDB0();
                for (unsigned int i = 0; i < 4; i++) {
                    int slot = ((Object_001197F0 *)data_0022FCE0->func_000128C0(ids[i]))->func_00119C00();
                    ownerSlots[i] = slot;
                    slots[slot].unknown_20 = 0;
                    arr_a0[i] = 0;
                }
                func_00070960(1);
                return;
            }
        }
        if (input & 0xa) {
            state = 2;
            for (unsigned int i = 0; i < 4; i++) {
                Object_001197F0 *entry = (Object_001197F0 *)data_0022FCE0->func_000128C0(ids[i]);
                if (entry) {
                    if (!entry->value) {
                        entry->func_00119BD0(0);
                    }
                    entry->func_0003E430(4);
                }
            }
            Object_00118CB0 *sound = (Object_00118CB0 *)data_0022FCE0->func_000128C0(4);
            if (sound) {
                sound->func_001192E0(8, 2, 0);
            }
        } else if (input & 0x40) {
            if (choice > 0) {
                choice--;
            } else {
                choice = 2;
            }
            func_00070960(3);
        } else if (input & 0x80) {
            if (choice < 2) {
                choice++;
            } else {
                choice = 0;
            }
            func_00070960(3);
        }
        break;
    }
    case 9:
        state = 6;
        func_0006FA70();
        menu->func_00137910(1);
        func_00070960(2);
        break;
    case 4:
        if (func_00024650()) {
            menu->func_00137910(4);
        }
        break;
    case 10: {
        unsigned long mask = func_001BD5FF((void *)data_001BC860);
        int present[4];
        present[0] = mask & 1;
        present[1] = mask & 2;
        present[2] = mask & 4;
        present[3] = mask & 8;
        if (present[port]) {
            state = previous;
            for (unsigned int i = 0; i < 4; i++) {
                Object_0003E430 *entry = (Object_0003E430 *)data_0022FCE0->func_000128C0(ids[i]);
                entry->func_0003E430(4);
            }
        }
        break;
    }
    case 7:
        func_00071850();
        state = 2;
        break;
    }
}
