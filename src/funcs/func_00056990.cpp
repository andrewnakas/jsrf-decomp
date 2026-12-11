struct Game {
    int func_000127E0(int id);
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_00039BE0 {
    int func_00039D40(int *values, unsigned int count);
    void func_00039D80(int *values, unsigned int count);
    int func_00039EB0(unsigned int index);
    int func_00039FD0();
    void func_0003A2F0(unsigned int id, int bit);
    int func_0003A5C0();
    int func_0003A780(int kind);
};

extern Object_00039BE0 data_001EFFB0;

struct Entry_0003E720 {
    char unknown_00[0xc8];
    float remain;
    float total;
};

struct Object_0003E750 {
    Entry_0003E720 *func_0003E720(int key);
    int func_0003E7A0(int second);
    int func_0003E830(int key, int unused);
    int func_0003E8B0(int second);
};

extern Object_0003E750 data_002314B0;

struct Object_00014A80 {
    int func_00014CA0(int *first, int *second);
};

extern Object_00014A80 data_001EB938;

struct Table_00015090;

struct Object_00015130 {
    int func_00015090(Table_00015090 *table, int index);
    void func_000150B0(Table_00015090 *table, int index);
    int func_000150D0(Table_00015090 *table, int index);
    void func_000150F0(Table_00015090 *table, int index);
};

extern Object_00015130 data_001EB994;

struct Object_000149B0 {
    int func_0006C680(int count, int value);
};

extern Object_000149B0 data_0020C750;

struct Object_000C0670 {
    void func_000C0670(int *firstOut, int *secondOut);
};

struct Object_000C05F0 {
    int func_000C05F0(int id);
    int func_000C0620(int id);
    int func_000C06A0(int id);
    int func_000C06D0(int id);
};

int func_0003BEC0(int key);
int func_0003BF00(int value);
int func_0003BFB0();
void func_00106F40(unsigned int id, int value);

struct GroupItem_00056990 {
    int unknown_00;
    int unknown_04;
    unsigned int key;
};

struct Group_00056990 {
    char unknown_00[0x68];
    GroupItem_00056990 *items;
    unsigned int count;
};

struct SlotItem_00056990 {
    int state;
    unsigned int id;
};

struct SlotTable_00056990 {
    char unknown_00[0x10];
    SlotItem_00056990 *items;
    unsigned int count;
};

struct IdList_00056990 {
    int *ids;
    unsigned int count;
};

struct Stage_00056990 {
    char unknown_00[0x60];
    unsigned int listCount;
};

struct Progress_00056990 {
    char unknown_00[0x4c];
    int laps;
};

struct VoiceHolder_00056990 {
    char unknown_00[0x23c];
    unsigned int voiceId;
};

struct Holder_00056990 {
    char unknown_000[0x8b0];
    int flag_8b0;
    int mode_8b4;
    char unknown_8b8[0x1c];
    int playerId;
    int voiceHolderId;
};

struct Object_000A1C50 {
    char unknown_000[0xc9c];
    int key_c9c;
    unsigned int team_ca0;
    char unknown_ca4[0x1ac];
    int state_e50;
    char unknown_e54[0x144];
    int hp_f98;
    int maxHp_f9c;
    int stat_fa0;
    char unknown_fa4[0x20];
    int flag_fc4;
    char unknown_fc8[0x54];
    Progress_00056990 *progress_101c;
    char unknown_1020[0x1c];
    int hasGraf_103c;
    int grafId_1040;
    char unknown_1044[0x8];
    unsigned int value_104c;
    unsigned int value_1050;
    int unknown_1054;
    int stat_1058;
    char unknown_105c[0x8];
    int stat_1064;
    int unknown_1068;
    int stat_106c;
    unsigned int stat_1070;
    unsigned int stat_1074;
    char unknown_1078[0x8];
    int stat_1080;
    float stat_1084;
    int unknown_1088;
    int stat_108c;
    int unknown_1090;
    int stat_1094;
    int unknown_1098;
    int stat_109c;
    unsigned int stat_10a0;
    unsigned int stat_10a4;
    unsigned int stat_10a8;
    float stat_10ac;
    unsigned int stat_10b0;
    unsigned int stat_10b4;
    int unknown_10b8;
    unsigned int stat_10bc;
    int unknown_10c0;
    unsigned int stat_10c4;
    int stat_10c8;
    unsigned int stat_10cc;
    int unknown_10d0;
    unsigned int stat_10d4;

    void func_0007FDA0();
};

struct Rule_00056990 {
    int *requireKeys;
    unsigned int requireCount;
    int *setKeys;
    unsigned int setCount;
    unsigned int kind;
    unsigned int param0;
    unsigned int param1;
    union {
        unsigned int u;
        float f;
    } param2;
    int param3;
    float param4;
    char unknown_28[0x2c];
};

struct Object_0004ABA0 {
    char unknown_0000[0x78];
    Group_00056990 **groups_78;
    SlotTable_00056990 **tables_7c;
    char unknown_0080[0x14];
    Table_00015090 **zones_94;
    char unknown_0098[0x180];
    IdList_00056990 *lists_218;
    char unknown_021c[0x84];
    int flags_2a0[4];
    char unknown_02b0[0xd1c];
    unsigned int winners_fcc[4];
    unsigned int winnerCount_fdc;
    char unknown_0fe0[0x60];
    Stage_00056990 *stage_1040;
    int unknown_1044;
    unsigned int timer_1048;
    unsigned int value_104c;

    void func_0004CA90();
    int func_0004CC80();
    unsigned int func_0004CCF0();
    void func_0004CDC0();
    void func_0004CE60();
    int func_00054150(int targetLaps, int finishIndex);
    void func_00056990(int first, int second);
};

// Evaluates the `second` stage-event rules at `first` (0x54 bytes each): for each rule whose prerequisite keys
// are satisfied (func_00039D40), checks its condition kind (0..43) and triggers its output keys (func_00039D80)
// or match-end winner resolution.
void Object_0004ABA0::func_00056990(int first, int second)
{
    Rule_00056990 *rules = (Rule_00056990 *)first;
    unsigned int i, j, k;
    for (i = 0; i < (unsigned int)second; i++) {
        if (!data_001EFFB0.func_00039D40(rules[i].requireKeys, rules[i].requireCount)) {
            continue;
        }
        switch (rules[i].kind) {
        case 0: {
            unsigned int seconds = (unsigned int)data_001EFFB0.func_0003A780(rules[i].param3) / 60;
            if (seconds >= rules[i].param1 && seconds <= rules[i].param2.u) {
                data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
            }
            break;
        }
        case 1: {
            Group_00056990 *group = groups_78[rules[i].param2.u];
            if (group != 0 && group->count != 0) {
                for (j = 0; j < group->count; j++) {
                    if (group->items[j].key == rules[i].param0) {
                        data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                        break;
                    }
                }
            }
            break;
        }
        case 2: {
            Holder_00056990 *holder = (Holder_00056990 *)data_0022FCE0->func_000128C0(rules[i].param0 + 0xc);
            if (holder != 0) {
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(holder->playerId);
                if (player != 0 && player->hasGraf_103c != 0) {
                    Entry_0003E720 *entry = data_002314B0.func_0003E720(player->grafId_1040);
                    if (entry != 0) {
                        unsigned int pct = (int)((1.0f - entry->remain / entry->total) * 100.0f);
                        if (pct >= rules[i].param1) {
                            data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                        }
                    }
                }
            }
            break;
        }
        case 3: {
            Holder_00056990 *holder = (Holder_00056990 *)data_0022FCE0->func_000128C0(rules[i].param0 + 0xc);
            if (holder != 0) {
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(holder->playerId);
                if (player != 0 && player->value_104c >= rules[i].param1) {
                    data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                }
            }
            break;
        }
        case 4:
            if (data_0020C750.func_0006C680(rules[i].param0, rules[i].param1)) {
                data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
            }
            break;
        case 5:
            if (data_001EFFB0.func_00039EB0(rules[i].param1)) {
                data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
            }
            break;
        case 6: {
            Holder_00056990 *holder = (Holder_00056990 *)data_0022FCE0->func_000128C0(rules[i].param0 + 0xc);
            if (holder != 0) {
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(holder->playerId);
                if (player != 0 && player->value_1050 >= rules[i].param1) {
                    data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                }
            }
            break;
        }
        case 7:
            if ((unsigned int)data_002314B0.func_0003E7A0(1) >= rules[i].param1) {
                data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
            }
            break;
        case 8:
            if (data_002314B0.func_0003E8B0(1)) {
                data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
            }
            break;
        case 10: {
            Object_000C05F0 *mgr = (Object_000C05F0 *)data_0022FCE0->func_000128C0(0x12b1);
            if (mgr != 0 && lists_218[rules[i].param1].ids != 0) {
                for (j = 0; j < lists_218[rules[i].param1].count; j++) {
                    if (!mgr->func_000C05F0(lists_218[rules[i].param1].ids[j])) {
                        break;
                    }
                }
                if (j >= lists_218[rules[i].param1].count) {
                    data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                }
            }
            break;
        }
        case 11: {
            Object_000C05F0 *mgr = (Object_000C05F0 *)data_0022FCE0->func_000128C0(0x12b1);
            if (mgr != 0) {
                for (k = 0; k < stage_1040->listCount; k++) {
                    if (lists_218[k].ids != 0) {
                        for (j = 0; j < lists_218[k].count; j++) {
                            if (!mgr->func_000C05F0(lists_218[k].ids[j])) {
                                break;
                            }
                        }
                        if (j < lists_218[k].count) {
                            break;
                        }
                    }
                }
                if (k >= stage_1040->listCount) {
                    data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                }
            }
            break;
        }
        case 12: {
            Object_000C0670 *mgr = (Object_000C0670 *)data_0022FCE0->func_000128C0(0x12b1);
            if (mgr != 0) {
                int firstOut;
                int secondOut;
                mgr->func_000C0670(&firstOut, &secondOut);
                if ((unsigned int)firstOut >= rules[i].param2.u) {
                    data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                }
            }
            break;
        }
        case 13: {
            Object_000C05F0 *mgr = (Object_000C05F0 *)data_0022FCE0->func_000128C0(0x12b1);
            if (mgr != 0 && lists_218[rules[i].param1].ids != 0) {
                for (j = 0; j < lists_218[rules[i].param1].count; j++) {
                    if (!mgr->func_000C0620(lists_218[rules[i].param1].ids[j])) {
                        break;
                    }
                }
                if (j >= lists_218[rules[i].param1].count) {
                    data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                }
            }
            break;
        }
        case 14: {
            Object_000C05F0 *mgr = (Object_000C05F0 *)data_0022FCE0->func_000128C0(0x12b1);
            if (mgr != 0) {
                for (k = 0; k < stage_1040->listCount; k++) {
                    if (lists_218[k].ids != 0) {
                        for (j = 0; j < lists_218[k].count; j++) {
                            if (!mgr->func_000C0620(lists_218[k].ids[j])) {
                                break;
                            }
                        }
                        if (j < lists_218[k].count) {
                            break;
                        }
                    }
                }
                if (k >= stage_1040->listCount) {
                    data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                }
            }
            break;
        }
        case 15: {
            Object_000C05F0 *mgr = (Object_000C05F0 *)data_0022FCE0->func_000128C0(0x12b1);
            if (mgr != 0 && lists_218[rules[i].param1].ids != 0) {
                for (j = 0; j < lists_218[rules[i].param1].count; j++) {
                    if (mgr->func_000C06D0(lists_218[rules[i].param1].ids[j])) {
                        break;
                    }
                }
                if (j < lists_218[rules[i].param1].count) {
                    data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                }
            }
            break;
        }
        case 16: {
            Holder_00056990 *holder = (Holder_00056990 *)data_0022FCE0->func_000128C0(rules[i].param0 + 0xc);
            if (holder != 0) {
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(holder->playerId);
                if (player != 0 && (float)player->hp_f98 * 100.0f / player->maxHp_f9c <= (int)rules[i].param1) {
                    data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                }
            }
            break;
        }
        case 17:
            if (data_001EB994.func_00015090(zones_94[rules[i].param1], rules[i].param0)) {
                data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                data_001EB994.func_000150B0(zones_94[rules[i].param1], rules[i].param0);
            }
            break;
        case 18:
            if (data_001EB994.func_000150D0(zones_94[rules[i].param1], rules[i].param0)) {
                data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                data_001EB994.func_000150F0(zones_94[rules[i].param1], rules[i].param0);
            }
            break;
        case 19: {
            Holder_00056990 *holder = (Holder_00056990 *)data_0022FCE0->func_000128C0(rules[i].param0 + 0xc);
            if (holder != 0) {
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(holder->playerId);
                if (player != 0 && player->progress_101c->laps >= (int)rules[i].param1) {
                    data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                }
            }
            break;
        }
        case 20:
            if (func_0004CC80()) {
                data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
            }
            break;
        case 21:
            if (timer_1048 == 0) {
                data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
            }
            break;
        case 22:
            if (flags_2a0[rules[i].param0] == 1) {
                data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
            }
            break;
        case 23:
            if (flags_2a0[rules[i].param0] == 0) {
                data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
            }
            break;
        case 24:
            if (tables_7c[rules[i].param1] != 0) {
                for (j = 0; j < tables_7c[rules[i].param1]->count; j++) {
                    if (tables_7c[rules[i].param1]->items[j].state == 0 &&
                        tables_7c[rules[i].param1]->items[j].id == rules[i].param0) {
                        data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                    }
                }
            }
            break;
        case 25:
            if (tables_7c[rules[i].param1] != 0) {
                unsigned int total = tables_7c[rules[i].param1]->count;
                for (j = 0; j < tables_7c[rules[i].param1]->count; j++) {
                    if (tables_7c[rules[i].param1]->items[j].state == 0 &&
                        tables_7c[rules[i].param1]->items[j].id == rules[i].param0) {
                        break;
                    }
                }
                if (j >= total) {
                    data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                }
            }
            break;
        case 26: {
            Holder_00056990 *holder = (Holder_00056990 *)data_0022FCE0->func_000128C0(rules[i].param0 + 0xc);
            if (holder != 0) {
                if ((holder->mode_8b4 != 0 && holder->mode_8b4 != 6) || holder->flag_8b0 != 0) {
                    data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                }
            }
            break;
        }
        case 27: {
            Holder_00056990 *holder = (Holder_00056990 *)data_0022FCE0->func_000128C0(rules[i].param0 + 0xc);
            if (holder != 0) {
                if ((holder->mode_8b4 == 0 || holder->mode_8b4 == 6) && holder->flag_8b0 == 0) {
                    data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                }
            }
            break;
        }
        case 28: {
            int laps = rules[i].param0;
            if (laps == 0) {
                laps = data_0022FCE0->func_000127E0(0x1a0);
            }
            if (func_00054150(laps, rules[i].param1)) {
                data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
            }
            break;
        }
        case 29:
            if ((unsigned int)data_001EFFB0.func_00039FD0() >= rules[i].param0) {
                data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
            }
            break;
        case 30: {
            Object_000C05F0 *mgr = (Object_000C05F0 *)data_0022FCE0->func_000128C0(0x12b1);
            if (mgr != 0 && lists_218[rules[i].param1].ids != 0) {
                for (j = 0; j < lists_218[rules[i].param1].count; j++) {
                    if (mgr->func_000C06A0(lists_218[rules[i].param1].ids[j])) {
                        break;
                    }
                }
                if (j < lists_218[rules[i].param1].count) {
                    data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                }
            }
            break;
        }
        case 31:
            if ((unsigned int)data_001EFFB0.func_0003A5C0() >= rules[i].param0) {
                data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
            }
            break;
        case 32:
            data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
            break;
        case 33:
            if (timer_1048 / 60 >= rules[i].param0) {
                data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
            }
            break;
        case 34: {
            Holder_00056990 *holder = (Holder_00056990 *)data_0022FCE0->func_000128C0(rules[i].param0 + 0xc);
            if (holder != 0) {
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(holder->playerId);
                if (player != 0) {
                    int ok = 0;
                    switch (rules[i].param1) {
                    case 0:
                        if (player->stat_1058 >= (int)rules[i].param2.f) {
                            ok = 1;
                        }
                        break;
                    case 1:
                        if (player->stat_1064 >= (int)(rules[i].param2.f * 60.0f)) {
                            ok = 1;
                        }
                        break;
                    case 2:
                        if (player->stat_fa0 >= (int)rules[i].param2.f) {
                            ok = 1;
                        }
                        break;
                    case 3:
                        if (player->stat_106c != 0) {
                            ok = 1;
                        }
                        break;
                    case 4:
                        if (player->stat_1070 >= (unsigned int)(int)rules[i].param2.f) {
                            ok = 1;
                        }
                        break;
                    case 5:
                        if (player->stat_1074 >= (unsigned int)(int)rules[i].param2.f) {
                            ok = 1;
                        }
                        break;
                    case 6:
                        if (player->stat_1080 >= (int)(rules[i].param2.f * 60.0f)) {
                            ok = 1;
                        }
                        break;
                    case 7:
                        if (player->stat_1084 >= rules[i].param2.f * 10.0f) {
                            ok = 1;
                        }
                        break;
                    case 8:
                        if (player->stat_108c != 0) {
                            ok = 1;
                        }
                        break;
                    case 9:
                        if (player->stat_1094 != 0) {
                            ok = 1;
                        }
                        break;
                    case 10:
                        if (player->stat_109c != 0) {
                            ok = 1;
                        }
                        break;
                    case 11:
                        if (player->stat_10a4 >= (unsigned int)(int)rules[i].param2.f) {
                            ok = 1;
                        }
                        break;
                    case 12:
                        if (player->stat_10a0 >= (unsigned int)(int)rules[i].param2.f) {
                            ok = 1;
                        }
                        break;
                    case 13:
                        if (player->stat_10a8 >= (unsigned int)(int)rules[i].param2.f &&
                            player->stat_10ac >= rules[i].param4 * 0.046283331f) {
                            ok = 1;
                        }
                        break;
                    case 14:
                        if (player->stat_10b0 >= (unsigned int)(int)rules[i].param2.f) {
                            ok = 1;
                        }
                        break;
                    case 15:
                        if (player->stat_10b4 >= (unsigned int)(int)rules[i].param2.f) {
                            ok = 1;
                        }
                        break;
                    case 16:
                        if (player->stat_10bc >= (unsigned int)(int)rules[i].param2.f) {
                            ok = 1;
                        }
                        break;
                    case 17:
                        if (player->stat_10c4 >= (unsigned int)(int)rules[i].param2.f) {
                            ok = 1;
                        }
                        break;
                    case 18:
                        if (player->stat_10c8 != 0) {
                            ok = 1;
                        }
                        break;
                    case 19:
                        if (player->stat_10cc >= (unsigned int)(int)rules[i].param2.f) {
                            ok = 1;
                        }
                        break;
                    case 20:
                        if (player->stat_10d4 >= (unsigned int)(int)rules[i].param2.f) {
                            ok = 1;
                        }
                        break;
                    }
                    if (ok) {
                        data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                        if (rules[i].param3 != 0) {
                            player->func_0007FDA0();
                        }
                    }
                }
            }
            break;
        }
        case 35: {
            Holder_00056990 *holder = (Holder_00056990 *)data_0022FCE0->func_000128C0(rules[i].param0 + 0xc);
            if (holder != 0) {
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(holder->playerId);
                if (player != 0 && player->stat_fa0 <= (int)rules[i].param1) {
                    data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                }
            }
            break;
        }
        case 36: {
            Holder_00056990 *holder = (Holder_00056990 *)data_0022FCE0->func_000128C0(rules[i].param0 + 0xc);
            if (holder != 0) {
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(holder->playerId);
                if (player != 0 && player->stat_fa0 >= (int)rules[i].param1) {
                    data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                }
            }
            break;
        }
        case 37: {
            for (j = 0; j < 4; j++) {
                Holder_00056990 *holder = (Holder_00056990 *)data_0022FCE0->func_000128C0(j + 0xc);
                if (holder != 0) {
                    Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(holder->playerId);
                    if (player != 0 && player->team_ca0 == rules[i].param0 && player->hasGraf_103c != 0) {
                        Entry_0003E720 *entry = data_002314B0.func_0003E720(player->grafId_1040);
                        if (entry != 0 && entry->remain > 0.0f) {
                            break;
                        }
                    }
                }
            }
            if (j >= 4) {
                data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
            }
            break;
        }
        case 38: {
            float total = 0.0f;
            float remain = 0.0f;
            for (j = 0; j < 4; j++) {
                Holder_00056990 *holder = (Holder_00056990 *)data_0022FCE0->func_000128C0(j + 0xc);
                if (holder != 0) {
                    Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(holder->playerId);
                    if (player != 0 && player->team_ca0 == rules[i].param0 && player->hasGraf_103c != 0) {
                        Entry_0003E720 *entry = data_002314B0.func_0003E720(player->grafId_1040);
                        if (entry != 0) {
                            total += entry->total;
                            remain += entry->remain;
                        }
                    }
                }
            }
            unsigned int pct = (int)((1.0 - remain / total) * 100.0);
            if (pct >= rules[i].param1) {
                data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
            }
            break;
        }
        case 39:
            data_001EFFB0.func_0003A2F0(value_104c, rules[i].param0);
            break;
        case 41:
            switch (rules[i].param0) {
            case 0:
                if (func_0003BFB0()) {
                    unsigned int best = 0;
                    unsigned int scores[4];
                    for (j = 0; j < 4; j++) {
                        scores[j] = func_0003BF00(j);
                        if (best < scores[j]) {
                            best = scores[j];
                        }
                    }
                    if (scores[rules[i].param1] == best) {
                        data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                    }
                }
                break;
            case 1: {
                int firstOut;
                int secondOut;
                if (data_001EB938.func_00014CA0(&firstOut, &secondOut) && secondOut == (int)rules[i].param1) {
                    data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                }
                break;
            }
            }
            break;
        case 42:
            switch (rules[i].param0) {
            case 0:
                if (func_0003BFB0()) {
                    unsigned int totals[4];
                    for (k = 0; k < 4; k++) {
                        totals[k] = 0;
                    }
                    for (j = 0; j < 4; j++) {
                        Holder_00056990 *holder = (Holder_00056990 *)data_0022FCE0->func_000128C0(j + 0xc);
                        if (holder != 0) {
                            Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(holder->playerId);
                            if (player != 0 && player->state_e50 != 0x15) {
                                totals[player->team_ca0] += func_0003BEC0(player->key_c9c);
                            }
                        }
                    }
                    unsigned int best = 0;
                    for (k = 0; k < 4; k++) {
                        if (best < totals[k]) {
                            best = totals[k];
                        }
                    }
                    winnerCount_fdc = 0;
                    for (k = 0; k < 4; k++) {
                        if (totals[k] == best) {
                            winners_fcc[winnerCount_fdc++] = k;
                        }
                    }
                    func_0004CE60();
                    data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                } else {
                    if (func_0004CCF0() <= 1) {
                        func_0004CDC0();
                        func_0004CE60();
                        data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                    }
                }
                break;
            case 1: {
                int firstOut;
                int secondOut;
                if (data_001EB938.func_00014CA0(&firstOut, &secondOut)) {
                    winnerCount_fdc = 0;
                    winners_fcc[winnerCount_fdc++] = secondOut;
                    func_0004CE60();
                    data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                } else {
                    if (func_0004CCF0() <= 1) {
                        func_0004CDC0();
                        func_0004CE60();
                        data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                    }
                }
                break;
            }
            case 2:
                if (timer_1048 == 0) {
                    unsigned int totals[4];
                    for (k = 0; k < 4; k++) {
                        totals[k] = 0;
                    }
                    for (j = 0; j < 4; j++) {
                        Holder_00056990 *holder = (Holder_00056990 *)data_0022FCE0->func_000128C0(j + 0xc);
                        if (holder != 0) {
                            Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(holder->playerId);
                            if (player != 0 && player->state_e50 != 0x15) {
                                totals[player->team_ca0] += data_002314B0.func_0003E830(player->key_c9c, 0);
                            }
                        }
                    }
                    unsigned int best = 0;
                    for (k = 0; k < 4; k++) {
                        if (best < totals[k]) {
                            best = totals[k];
                        }
                    }
                    winnerCount_fdc = 0;
                    for (k = 0; k < 4; k++) {
                        if (totals[k] == best) {
                            winners_fcc[winnerCount_fdc++] = k;
                        }
                    }
                    func_0004CE60();
                    data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                } else {
                    if (func_0004CCF0() <= 1) {
                        func_0004CDC0();
                        func_0004CE60();
                        data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                    }
                }
                break;
            case 3: {
                unsigned int teams[4];
                unsigned int n = 0;
                for (j = 0; j < 4; j++) {
                    Holder_00056990 *holder = (Holder_00056990 *)data_0022FCE0->func_000128C0(j + 0xc);
                    if (holder != 0) {
                        Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(holder->playerId);
                        if (player != 0 && player->state_e50 != 0x15) {
                            for (k = 0; k < n; k++) {
                                if (teams[k] == player->team_ca0) {
                                    break;
                                }
                            }
                            if (k >= n) {
                                teams[n++] = player->team_ca0;
                            }
                        }
                    }
                }
                if (n <= 1) {
                    winnerCount_fdc = 0;
                    for (k = 0; k < n; k++) {
                        winners_fcc[winnerCount_fdc++] = teams[k];
                    }
                    func_0004CE60();
                    data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                }
                for (j = 0; j < 4; j++) {
                    Holder_00056990 *holder = (Holder_00056990 *)data_0022FCE0->func_000128C0(j + 0xc);
                    if (holder != 0) {
                        Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(holder->playerId);
                        if (player != 0 && player->state_e50 == 0x15 && player->flag_fc4 >= 0) {
                            VoiceHolder_00056990 *voice =
                                (VoiceHolder_00056990 *)data_0022FCE0->func_000128C0(holder->voiceHolderId);
                            if (voice != 0) {
                                Entry_0003E720 *entry = data_002314B0.func_0003E720(player->grafId_1040);
                                if (entry != 0) {
                                    if (entry->remain > 0.0f) {
                                        func_00106F40(voice->voiceId, 8);
                                    } else {
                                        func_00106F40(voice->voiceId, 0xb);
                                    }
                                }
                            }
                            player->flag_fc4 = -1;
                        }
                    }
                }
                break;
            }
            case 4: {
                int firstOut;
                int secondOut;
                if (data_001EB938.func_00014CA0(&firstOut, &secondOut)) {
                    winnerCount_fdc = 0;
                    winners_fcc[winnerCount_fdc++] = secondOut;
                    func_0004CE60();
                    data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                } else {
                    Holder_00056990 *holder = (Holder_00056990 *)data_0022FCE0->func_000128C0(0xc);
                    if (holder != 0) {
                        Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(holder->playerId);
                        if (player != 0 && player->state_e50 == 0x15) {
                            if (player->flag_fc4 >= 0) {
                                VoiceHolder_00056990 *voice =
                                    (VoiceHolder_00056990 *)data_0022FCE0->func_000128C0(holder->voiceHolderId);
                                if (voice != 0) {
                                    func_00106F40(voice->voiceId, 8);
                                }
                                player->flag_fc4 = -1;
                            }
                            winnerCount_fdc = 0;
                            func_0004CE60();
                            data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                            break;
                        }
                    }
                    if (func_0004CCF0() <= 1) {
                        func_0004CDC0();
                        func_0004CE60();
                        data_001EFFB0.func_00039D80(rules[i].setKeys, rules[i].setCount);
                    }
                }
                break;
            }
            }
            break;
        case 43:
            func_0004CA90();
            break;
        }
    }
}
