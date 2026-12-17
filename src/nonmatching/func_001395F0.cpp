/* fuzzy: 92.2 */
struct Game {
    void func_000127C0(int index, unsigned int value);
};

extern Game *data_0022FCE0;

struct Object_00039BE0 {
    void func_00039DE0(int kind, int index, int shown);
};

extern Object_00039BE0 data_001EFFB0;

struct Entry_0022CEE0 {
    int first;
    int mode;
    int second;
    int third;
    int unknown_10;
};

extern Entry_0022CEE0 data_0022CEE0[];
extern int data_0022DAF8[];
extern int data_0022DAE0[][4];
extern int data_0022DA70[][4];

struct Object_001379E0 {
    char unknown_000[0x4c];
    int mode;
    int first;
    int second;
    int third;
    int kind;
    char unknown_060[0x358];
    int slots[4];

    int Count()
    {
        int count = 1;
        if (first == 1 && kind == 1) {
            count = 2;
        }
        return count;
    }

    void func_001395F0();
};

void Object_001379E0::func_001395F0()
{
    int counts[4];
    int shown[4];
    data_0022FCE0->func_000127C0(0x1b6, data_0022DAF8[first]);
    unsigned int i;
    data_0022FCE0->func_000127C0(0x1b5, mode);
    int index = 0;
    data_0022FCE0->func_000127C0(0x1b9, mode == 1 ? Count() + 1 : third);
    while (data_0022CEE0[index].first != first || data_0022CEE0[index].mode != mode ||
           data_0022CEE0[index].second != second || data_0022CEE0[index].third != third) {
        index++;
        if (index == 0x6f) {
            index = 0xd;
        }
    }
    data_0022FCE0->func_000127C0(0x1b7, index + 1);
    data_0022FCE0->func_000127C0(0x1b8, third);
    int table = data_0022DAE0[mode][kind];
    data_0022FCE0->func_000127C0(0x1ba, table);
    int next = 1;
    for (i = 0; i < 4; i++) {
        if (slots[i] == 0) {
            counts[i] = -1;
        } else {
            counts[i] = next++;
        }
    }
    if (mode == 1) {
        unsigned int limit = Count();
        unsigned int added = 0;
        for (i = 0; i < 4; i++) {
            if (added < limit && counts[i] == -1) {
                counts[i] = 0;
                added++;
            }
        }
    }
    data_0022FCE0->func_000127C0(0x1bc, counts[0]);
    data_0022FCE0->func_000127C0(0x1bd, counts[1]);
    data_0022FCE0->func_000127C0(0x1be, counts[2]);
    data_0022FCE0->func_000127C0(0x1bf, counts[3]);
    for (int player = 0; player < 4; player++) {
        for (int j = 0; j < 4; j++) {
            data_001EFFB0.func_00039DE0(1, player * 8 + j, 0);
            data_001EFFB0.func_00039DE0(1, player * 8 + j + 4, 0);
        }
        if (counts[player] > 0) {
            data_001EFFB0.func_00039DE0(1, player * 9, 1);
            data_001EFFB0.func_00039DE0(1, data_0022DA70[table][player] + player * 8 + 4, 1);
        }
    }
    for (i = 0; i < 4; i++) {
        shown[i] = 0;
    }
    if (mode == 0) {
        switch (kind) {
        case 0:
            for (i = 0; i < 4; i++) {
                if (counts[i] != -1) {
                    shown[i] = 1;
                }
            }
            break;
        case 1:
            if (counts[0] == -1) {
                shown[1] = 1;
                shown[2] = 1;
            } else {
                shown[0] = 1;
                if (counts[2] == -1) {
                    shown[3] = 1;
                } else {
                    shown[2] = 1;
                }
            }
            break;
        case 2:
            if (counts[0] == -1) {
                shown[1] = 1;
                shown[2] = 1;
            } else {
                shown[0] = 1;
                if (counts[1] == -1) {
                    shown[3] = 1;
                } else {
                    shown[1] = 1;
                }
            }
            break;
        case 3:
            if (counts[0] == -1) {
                shown[1] = 1;
                shown[3] = 1;
            } else {
                shown[0] = 1;
                if (counts[1] != -1) {
                    shown[1] = 1;
                } else {
                    shown[2] = 1;
                }
            }
            break;
        }
        data_0022FCE0->func_000127C0(0x1c0, shown[0]);
        data_0022FCE0->func_000127C0(0x1c1, shown[1]);
        data_0022FCE0->func_000127C0(0x1c2, shown[2]);
        data_0022FCE0->func_000127C0(0x1c3, shown[3]);
    } else {
        for (i = 0; i < 4; i++) {
            if (counts[i] == 1) {
                shown[i] = 1;
            }
        }
        data_0022FCE0->func_000127C0(0x1c0, shown[0]);
        data_0022FCE0->func_000127C0(0x1c1, shown[1]);
        data_0022FCE0->func_000127C0(0x1c2, shown[2]);
        data_0022FCE0->func_000127C0(0x1c3, shown[3]);
    }
}
