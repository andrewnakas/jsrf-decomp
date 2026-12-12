struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

void func_000FE4E0(int sound, int voice, int argument);
int func_0003BF00(int value);
int func_0003BF90();
int func_0003BFE0();
int func_0003C010(int index);

struct List_000149B0;

struct Object_000149B0 {
    List_000149B0 *func_000149D0();
    int func_000149E0();
};

// The object at data_001EB938.
struct Object_00014A80 : Object_000149B0 {
    int func_00014C30(int *first, int *second);
};

extern Object_00014A80 data_001EB938;

struct Object_00065730 {
    int func_00066FF0();
};

extern Object_00065730 data_001FB8E8;

struct Object_0003E750 {
    int func_0003E870(int key);
};

extern Object_0003E750 data_002314B0;

// The object 0xc after a player slot's id: the player's id at +0x8d4.
struct Owner_0004D7C0 {
    char unknown_000[0x8d4];
    int player;
};

struct Score_00054750 {
    char unknown_00[0x44];
    int base;
    char unknown_48[4];
    int scale;
};

// The player (table 0x1CCFF8).
struct Object_000A1C50 {
    char unknown_0000[0xe50];
    int unknown_e50;
    char unknown_0e54[0x168];
    int voice;
    char unknown_0fc0[8];
    int unknown_fc8;
    char unknown_0fcc[0x50];
    Score_00054750 *score;
};

// Object 9.
struct Object_0004ABA0 {
    char unknown_0000[0x264];
    int unknown_264;
    char unknown_0268[0xd8c];
    unsigned int masks[8];
    int count_1014;
    int id_1018;
    int unknown_101c;
    unsigned int slotCount;
    unsigned int slots[9];
    unsigned int unknown_1048;

    void func_00054750();
    int func_0004D790(int index, unsigned int bits);
    void func_0004D7C0(int sound, int slot, int argument);
    void func_0004D810(int sound, int key, int argument);
};

// func_0004D7C0, which retail inlines at 11 of its uses here and calls at the others; the compiler inlines all 11
// only when forced.
static __forceinline void playVoice(int sound, int slot, int argument)
{
    if (slot != -1) {
        Owner_0004D7C0 *owner = (Owner_0004D7C0 *)data_0022FCE0->func_000128C0(slot + 0xc);
        if (owner) {
            Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(owner->player);
            if (player) {
                func_000FE4E0(sound, player->voice, argument);
            }
        }
    }
}

// The player's points: func_00066FF0 of data_001FB8E8 times the word at +0x4c of its score record, plus +0x44.
static inline int points(Object_000A1C50 *player)
{
    Score_00054750 *score = player->score;
    return data_001FB8E8.func_00066FF0() * score->scale + score->base;
}

// Commentary voices for the four slots: changes of the count func_0003BFE0, of the pair func_00014C30 gives, of the
// slots whose player is in state 0x15, and once each the comparisons of the slot counts (func_0003BF00,
// func_0003E870) and points the masks at +0xff4 and +0x1000 ask for (marked done at +0x1004 and +0x1010).
// Retail calls func_0004D790(3, 4) without reloading ecx after func_0004D790(0, 4): it was compiled seeing that the
// callee leaves ecx alone. With func_0004D790's body in this file (it rides along below) the compiler knows that too;
// with a plain declaration it reloads ecx and the two extra bytes move the loop alignment padding after it.
void Object_0004ABA0::func_00054750()
{
    unsigned int count = func_0003BFE0();
    if (count_1014 != count) {
        int old = count_1014;
        count_1014 = count;
        if (old != -1) {
            int index = func_0003C010(func_0003BF90() - 1);
            if ((!unknown_264 && (masks[0] & 1)) || (!unknown_264 && (masks[3] & 1))) {
                switch (count) {
                case 1:
                    func_0004D7C0(0xa6, index, 1);
                    break;
                case 2:
                    func_0004D7C0(0xa6, index, 2);
                    break;
                default:
                    func_0004D7C0(0xa6, index, count);
                    break;
                }
            }
        }
    }

    if (data_001EB938.func_000149D0()) {
        int first;
        int second;
        int id = -1;
        if (data_001EB938.func_00014C30(&first, &second)) {
            id = second;
        }
        if (id_1018 != id) {
            if (id == -1) {
                if (!data_001EB938.func_000149E0()) {
                    if (func_0004D790(0, 4) || func_0004D790(3, 4)) {
                        func_0004D7C0(0xac, 0, 0);
                    }
                }
            } else {
                if (!unknown_264 && (masks[0] & 2) && second == 0) {
                    func_0004D7C0(4, first, 0);
                }
                if (!unknown_264 && (masks[3] & 2)) {
                    func_0004D7C0(0xa7, first, 0);
                }
            }
        }
        unknown_101c = data_001EB938.func_000149E0();
        if (unknown_101c != 1) {
            id_1018 = id;
        }
    }

    unsigned int n = slotCount;
    unsigned int others = 0;
    for (unsigned int i = 0; i < 4; i++) {
        Owner_0004D7C0 *owner = (Owner_0004D7C0 *)data_0022FCE0->func_000128C0(i + 0xc);
        if (owner) {
            Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(owner->player);
            if (player) {
                if (player->unknown_e50 == 0x15) {
                    unsigned int j;
                    for (j = 0; j < n; j++) {
                        if (slots[j] == i) {
                            break;
                        }
                    }
                    if (j >= n) {
                        slots[n++] = i;
                    }
                } else {
                    others++;
                }
            }
        }
    }
    if (slotCount != n) {
        if (others > 2) {
            if (!unknown_264 && (masks[0] & 8) && slots[slotCount] > 0) {
                func_0004D7C0(0xd, slots[slotCount], 0);
            }
            if (!unknown_264 && (masks[3] & 8)) {
                playVoice(0xd, slots[slotCount], 0);
            }
        } else if (others == 2) {
            if (!unknown_264 && (masks[0] & 0x10)) {
                playVoice(0x18, 0, 0);
            } else if (!unknown_264 && (masks[0] & 8) && slots[slotCount] > 0) {
                func_0004D7C0(0xd, slots[slotCount], 0);
            }
            if (!unknown_264 && (masks[3] & 0x10)) {
                playVoice(0x18, 0, 0);
            } else if (!unknown_264 && (masks[3] & 8)) {
                func_0004D7C0(0xd, slots[slotCount], 0);
            }
        }
        slotCount = n;
    }

    if (!unknown_264 && (masks[0] & 0x20) && !(masks[4] & 0x20)) {
        unsigned int own = func_0003BF00(0);
        unsigned int most = 0;
        for (unsigned int i = 1; i < 4; i++) {
            unsigned int value = func_0003BF00(i);
            if (most < value) {
                most = value;
            }
        }
        if (most >= own + 2) {
            playVoice(0x10, 0, 0);
            masks[4] |= 0xa0;
        }
    }
    if (!unknown_264 && (masks[0] & 0x80) && !(masks[4] & 0x80)) {
        unsigned int own = func_0003BF00(0);
        unsigned int most = 5;
        for (unsigned int i = 1; i < 4; i++) {
            unsigned int value = func_0003BF00(i);
            if (most < value) {
                most = value;
            }
        }
        if (own >= most + 2) {
            playVoice(0xf, 0, 0);
            masks[4] |= 0xa0;
        }
    }
    if (!unknown_264 && (masks[0] & 0x40) && !(masks[4] & 0x40)) {
        int own = -10000;
        Owner_0004D7C0 *owner = (Owner_0004D7C0 *)data_0022FCE0->func_000128C0(0xc);
        if (owner) {
            Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(owner->player);
            if (player) {
                own = points(player);
            }
        }
        int most = -10000;
        for (unsigned int i = 1; i < 4; i++) {
            owner = (Owner_0004D7C0 *)data_0022FCE0->func_000128C0(i + 0xc);
            if (owner) {
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(owner->player);
                if (player) {
                    int value = points(player);
                    if (most < value) {
                        most = value;
                    }
                }
            }
        }
        if (most >= own + 20) {
            playVoice(0x10, 0, 0);
            masks[4] |= 0x140;
        }
    }
    if (!unknown_264 && (masks[0] & 0x100) && !(masks[4] & 0x100)) {
        int own = 10000;
        Owner_0004D7C0 *owner = (Owner_0004D7C0 *)data_0022FCE0->func_000128C0(0xc);
        if (owner) {
            Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(owner->player);
            if (player) {
                own = points(player);
            }
        }
        int most = 10000;
        for (unsigned int i = 1; i < 4; i++) {
            owner = (Owner_0004D7C0 *)data_0022FCE0->func_000128C0(i + 0xc);
            if (owner) {
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(owner->player);
                if (player) {
                    int value = points(player);
                    if (most < value) {
                        most = value;
                    }
                }
            }
        }
        if (own >= most + 20) {
            playVoice(0xf, 0, 0);
            masks[4] |= 0x140;
        }
    }

    if (!unknown_264 && (masks[3] & 0x40) && !(masks[7] & 0x40)) {
        unsigned int most = 0;
        int leader = -1;
        for (unsigned int i = 0; i < 4; i++) {
            unsigned int value = data_002314B0.func_0003E870(i);
            if (most < value) {
                most = value;
                leader = i;
            }
        }
        unsigned int next = 0;
        for (unsigned int i = 0; i < 4; i++) {
            unsigned int value = data_002314B0.func_0003E870(i);
            if (next < value && leader != i) {
                next = value;
            }
        }
        if (most >= next + 10) {
            func_0004D810(0xf, leader, 0);
            masks[7] |= 0x240;
        }
    }
    if (!unknown_264 && (masks[3] & 0x200) && !(masks[7] & 0x200)) {
        // Retail compares the count from the top (func_0003BFE0), not func_0003E870's result, in the first loop.
        unsigned int least = 1000;
        int leader = -1;
        for (unsigned int i = 0; i < 4; i++) {
            data_002314B0.func_0003E870(i);
            if (least > count) {
                least = count;
                leader = i;
            }
        }
        unsigned int next = 1000;
        for (unsigned int i = 0; i < 4; i++) {
            unsigned int value = data_002314B0.func_0003E870(i);
            if (next > value && leader != i) {
                next = value;
            }
        }
        if (next >= least + 5) {
            func_0004D810(0x10, leader, 0);
            masks[7] |= 0x240;
        }
    }
    if (!unknown_264 && (masks[3] & 0x80) && !(masks[7] & 0x80)) {
        unsigned int most = 0;
        int leader = -1;
        for (unsigned int i = 0; i < 4; i++) {
            unsigned int value = func_0003BF00(i);
            if (most < value) {
                most = value;
                leader = i;
            }
        }
        unsigned int next = 0;
        for (unsigned int i = 0; i < 4; i++) {
            unsigned int value = func_0003BF00(i);
            if (next < value && leader != i) {
                next = value;
            }
        }
        if (most >= next + 2) {
            func_0004D810(0xf, leader, 0);
            masks[7] |= 0x480;
        }
    }
    if (!unknown_264 && (masks[3] & 0x400) && !(masks[7] & 0x400)) {
        unsigned int least = 5;
        int leader = -1;
        for (unsigned int i = 0; i < 4; i++) {
            unsigned int value = func_0003BF00(i);
            if (least > value) {
                least = value;
                leader = i;
            }
        }
        unsigned int next = 5;
        for (unsigned int i = 0; i < 4; i++) {
            unsigned int value = func_0003BF00(i);
            if (next > value && leader != i) {
                next = value;
            }
        }
        if (next >= least + 2) {
            func_0004D810(0x10, leader, 0);
            masks[7] |= 0x480;
        }
    }
    if (!unknown_264 && (masks[3] & 0x100) && !(masks[7] & 0x100)) {
        int most = -10000;
        int leader = -1;
        for (unsigned int i = 0; i < 4; i++) {
            Owner_0004D7C0 *owner = (Owner_0004D7C0 *)data_0022FCE0->func_000128C0(i + 0xc);
            if (owner) {
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(owner->player);
                if (player) {
                    int value = points(player);
                    if (most < value) {
                        most = value;
                        leader = i;
                    }
                }
            }
        }
        int next = -10000;
        for (unsigned int i = 0; i < 4; i++) {
            Owner_0004D7C0 *owner = (Owner_0004D7C0 *)data_0022FCE0->func_000128C0(i + 0xc);
            if (owner) {
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(owner->player);
                if (player) {
                    int value = points(player);
                    if (next < value && leader != i) {
                        next = value;
                    }
                }
            }
        }
        if (most >= next + 20) {
            playVoice(0xf, leader, 0);
            masks[7] |= 0x900;
        }
    }
    if (!unknown_264 && (masks[3] & 0x800) && !(masks[7] & 0x800)) {
        int least = 10000;
        int leader = -1;
        for (unsigned int i = 0; i < 4; i++) {
            Owner_0004D7C0 *owner = (Owner_0004D7C0 *)data_0022FCE0->func_000128C0(i + 0xc);
            if (owner) {
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(owner->player);
                if (player) {
                    int value = points(player);
                    if (least > value) {
                        least = value;
                        leader = i;
                    }
                }
            }
        }
        int next = 10000;
        for (unsigned int i = 0; i < 4; i++) {
            Owner_0004D7C0 *owner = (Owner_0004D7C0 *)data_0022FCE0->func_000128C0(i + 0xc);
            if (owner) {
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(owner->player);
                if (player) {
                    int value = points(player);
                    if (next > value && leader != i) {
                        next = value;
                    }
                }
            }
        }
        if (next >= least + 20) {
            playVoice(0x10, leader, 0);
            masks[7] |= 0x900;
        }
    }
    if (!unknown_264 && (masks[3] & 0x20) && !(masks[7] & 0x20) && unknown_1048 < 0xe10) {
        unsigned int most = 0;
        int leader = -1;
        for (unsigned int i = 0; i < 4; i++) {
            unsigned int value = data_002314B0.func_0003E870(i);
            if (most < value) {
                most = value;
                leader = i;
            }
        }
        if (leader != -1) {
            func_0004D810(0xe, leader, 0);
        }
        masks[7] |= 0x20;
    }
    if (!unknown_264 && (masks[3] & 0x1000) && !(masks[7] & 0x1000)) {
        int found = -1;
        for (unsigned int i = 0; i < 4; i++) {
            Owner_0004D7C0 *owner = (Owner_0004D7C0 *)data_0022FCE0->func_000128C0(i + 0xc);
            if (owner) {
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(owner->player);
                if (player && player->unknown_fc8 >= 1) {
                    found = i;
                }
            }
        }
        if (found != -1) {
            playVoice(0x12, found, 0);
            masks[7] |= 0x1000;
        }
    }
    if (!unknown_264 && (masks[3] & 0x2000) && !(masks[7] & 0x2000)) {
        int found = -1;
        for (unsigned int i = 0; i < 4; i++) {
            Owner_0004D7C0 *owner = (Owner_0004D7C0 *)data_0022FCE0->func_000128C0(i + 0xc);
            if (owner) {
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(owner->player);
                if (player && player->unknown_fc8 >= 2) {
                    found = i;
                }
            }
        }
        if (found != -1) {
            playVoice(0x14, found, 0);
            masks[7] |= 0x2000;
        }
    }
}

// Rides along: the body of src/funcs/func_0004D790.cpp. Unless the word at +0x264 is set, says whether one of the
// bits is set in the mask at +0xff4 an index picks.
int Object_0004ABA0::func_0004D790(int index, unsigned int bits)
{
    if (!unknown_264 && (masks[index] & bits)) {
        return 1;
    }
    return 0;
}
