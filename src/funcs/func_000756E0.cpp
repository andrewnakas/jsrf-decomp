struct Object_00039BE0 {
    int func_000149D0_1();
    int func_0003A0A0(unsigned int id);
    int func_0003A130(unsigned int id);
};

extern Object_00039BE0 data_001EFFB0;
extern int data_0021C098[];

struct Entry_00075490 {
    int index;
    int unknown_04;
    int unlocked;
    int state;
};

struct Part_000756E0 {
    char unknown_00[0x58];
    int any;
};

struct SourceEntry_000756E0 {
    int unknown_00;
    int stageIndex;
    int state;
    int unknown_0c;
};

struct Source_000756E0 {
    SourceEntry_000756E0 group0[13];
    SourceEntry_000756E0 group1[13];
    SourceEntry_000756E0 group2[6];
    SourceEntry_000756E0 group3[7];
};

struct Object_00074D60 {
    char unknown_00[0xb4];
    Part_000756E0 *part;
    char unknown_b8[0x14];
    Entry_00075490 *categories;
    char unknown_d0[4];
    Entry_00075490 *group0;
    Entry_00075490 *group1;
    Entry_00075490 *group2;
    Entry_00075490 *group3;
    char unknown_e4[0x14];
    SourceEntry_000756E0 *source;

    void func_000756E0();
};

// Populates the four challenge-mode category lists (+0xd4..+0xe0) and category header (+0xcc) from the resource at
// +0xf8 when the save state (func_000149D0_1) is 9, unlocking entries whose stage has all graffiti completed.
void Object_00074D60::func_000756E0()
{
    if (!categories) {
        return;
    }
    if (data_001EFFB0.func_000149D0_1() != 9) {
        return;
    }
    int completed[14];
    for (int i = 0; i < 14; i++) {
        int a = data_001EFFB0.func_0003A0A0(data_0021C098[i]);
        int b = data_001EFFB0.func_0003A130(data_0021C098[i]);
        if (a == b) {
            completed[i] = 1;
        } else {
            completed[i] = 0;
        }
    }

    categories[0].index = 0;
    categories[0].unknown_04 = 8;
    categories[0].unlocked = 0;
    categories[0].state = -1;

    categories[1].index = 1;
    categories[1].unknown_04 = 9;
    categories[1].unlocked = 0;
    categories[1].state = -1;

    categories[2].index = 2;
    categories[2].unknown_04 = 10;
    categories[2].unlocked = 0;
    categories[2].state = -1;

    categories[3].index = 3;
    categories[3].unknown_04 = 11;
    categories[3].unlocked = 0;
    categories[3].state = -1;

    int off = 0;
    for (int i = 0; i < 13; i++) {
        group0[i].index = source[off + i].stageIndex;
        group0[i].unknown_04 = source[off + i].unknown_0c;
        group0[i].unlocked = 0;
        group0[i].state = source[off + i].state;
        if (completed[source[off + i].stageIndex] == 1) {
            group0[i].unlocked = 1;
            part->any = 1;
            categories[0].unlocked = 1;
        }
    }

    off += 13;
    for (int i = 0; i < 13; i++) {
        group1[i].index = source[off + i].stageIndex;
        group1[i].unknown_04 = source[off + i].unknown_0c;
        group1[i].unlocked = 0;
        group1[i].state = source[off + i].state;
        if (completed[source[off + i].stageIndex] == 1) {
            group1[i].unlocked = 1;
            part->any = 1;
            categories[1].unlocked = 1;
        }
    }

    off += 13;
    for (int i = 0; i < 6; i++) {
        group2[i].index = source[26 + i].stageIndex;
        group2[i].unknown_04 = source[26 + i].unknown_0c;
        group2[i].unlocked = 0;
        group2[i].state = source[26 + i].state;
        if (completed[source[26 + i].stageIndex] == 1) {
            group2[i].unlocked = 1;
            part->any = 1;
            categories[2].unlocked = 1;
        }
    }

    off += 6;
    for (int i = 0; i < 7; i++) {
        group3[i].index = source[off + i].stageIndex;
        group3[i].unknown_04 = source[off + i].unknown_0c;
        group3[i].unlocked = 0;
        group3[i].state = source[off + i].state;
        if (completed[source[off + i].stageIndex] == 1) {
            group3[i].unlocked = 1;
            part->any = 1;
            categories[3].unlocked = 1;
        }
    }
}
