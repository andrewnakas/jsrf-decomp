extern "C" void *memset(void *destination, int value, unsigned int size);
int func_0003BEC0(int key);
void func_00106F10(unsigned int id, int value);

struct Game {
    void func_000127C0(int index, unsigned int value);
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

// A slot's record (0x34 bytes): its state first, a value at +0x30.
struct Record_0004B6A0 {
    int state;
    char unknown_04[0x28];
    int unknown_2c;
    int unknown_30;
};

// Object 0xb: the slots' records at +0x544.
struct Object_0004B6A0 {
    char unknown_000[0x544];
    Record_0004B6A0 records[1];
};

// Objects 0xc-0x2b: the slot at +0x8a4, the mode at +0x8b4, the player's id at +0x8d4 and another id at +0x8d8.
struct Owner_0004B6A0 {
    char unknown_000[0x8a4];
    int slot;
    char unknown_8a8[0xc];
    int mode;
    char unknown_8b8[0x1c];
    int player;
    int other;
};

// The player (table 0x1CCFF8): a key at +0xc9c, its team at +0xca0, a state at +0xe50 and its rank at +0xfc4.
struct Object_000A1C50 {
    char unknown_0000[0xc9c];
    int key;
    int team;
    char unknown_0ca4[0x1ac];
    int state;
    char unknown_0e54[0x170];
    int rank;
};

// What object 0xb's +0x23c is given to func_00106F10.
struct Other_0004B6A0 {
    char unknown_000[0x23c];
    unsigned int id;
};

struct Index_0004B6A0 {
    char unknown_00[0x1c];
    int index;
};

struct Entry_0004B6A0 {
    char unknown_00[0x10];
};

struct Table_0004B6A0 {
    char unknown_00[0xdc];
    Entry_0004B6A0 *entries;
};

// Object 9.
struct Object_0004ABA0 {
    char unknown_0000[0x5c];
    int unknown_5c;
    char unknown_0060[0x258];
    Record_0004B6A0 records[1];
    char unknown_02ec[0xccc];
    Index_0004B6A0 *index;
    int unknown_fbc;
    char unknown_0fc0[0x80];
    Table_0004B6A0 *table;

    void func_0004B6A0();
};

// Entry 4 of the table at 0x1F9980: counts the players of slots 0xc-0xf and the teams it has not seen (the list it
// checks holds each new entry's own index, not the team, as retail stores). When the two counts agree, ranks the
// players by their teams' totals (func_0003BEC0 of each player's key; ties share a rank, a first place needs a
// positive total). Then copies object 0xb's record of each idle owner's slot, sets it to state 4 with the entry of
// the table at +0x1040 the block at +0xfb8 names, copies it back and hands it to func_000127C0 (0x6d + slot, and
// 0xcd + slot with 1); runs func_00106F10 (0x11) for the first owner's other object and sets +0xfbc to 0xb4 and +0x5c
// to 0x43.
void Object_0004ABA0::func_0004B6A0()
{
    int players = 0;
    unsigned int teams = 0;
    int values[4];
    for (unsigned int i = 0; i < 4; i++) {
        Owner_0004B6A0 *owner = (Owner_0004B6A0 *)data_0022FCE0->func_000128C0(i + 0xc);
        if (owner) {
            Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(owner->player);
            if (player) {
                players++;
                unsigned int j;
                for (j = 0; j < teams; j++) {
                    if (values[j] == player->team)
                        break;
                }
                if (j >= teams)
                    values[teams++] = j;
            }
        }
    }
    memset(values, 0, sizeof(values));
    for (unsigned int i = 0; i < 4; i++) {
        Owner_0004B6A0 *owner = (Owner_0004B6A0 *)data_0022FCE0->func_000128C0(i + 0xc);
        if (!owner)
            continue;
        Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(owner->player);
        if (!player || player->state == 0x15)
            continue;
        values[player->team] += func_0003BEC0(player->key);
    }
    int id;
    if (teams == players) {
        int next = 1;
        unsigned int done = 0;
        int ranked[4];
        for (int round = 0; round < 4; round++) {
            int rank = next;
            int best = -1;
            for (id = 0xc; id <= 0x2b; id++) {
                Owner_0004B6A0 *owner = (Owner_0004B6A0 *)data_0022FCE0->func_000128C0(id);
                if (!owner)
                    continue;
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(owner->player);
                if (!player || player->state == 0x15)
                    continue;
                int value = values[player->team];
                if (best < value) {
                    unsigned int j;
                    for (j = 0; j < done; j++) {
                        if (ranked[j] == value)
                            break;
                    }
                    if (j < done)
                        continue;
                    best = value;
                }
            }
            if (best >= 0)
                ranked[done++] = best;
            for (id = 0xc; id <= 0x2b; id++) {
                Owner_0004B6A0 *owner = (Owner_0004B6A0 *)data_0022FCE0->func_000128C0(id);
                if (!owner)
                    continue;
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(owner->player);
                if (!player || player->state == 0x15)
                    continue;
                if (rank == 1 && best <= 0)
                    continue;
                if (values[player->team] == best) {
                    player->rank = rank;
                    next++;
                }
            }
        }
    }
    for (id = 0xc; id <= 0x2b; id++) {
        Owner_0004B6A0 *owner = (Owner_0004B6A0 *)data_0022FCE0->func_000128C0(id);
        if (!owner || owner->mode)
            continue;
        if (!data_0022FCE0->func_000128C0(owner->player))
            continue;
        int slot = owner->slot;
        Object_0004B6A0 *other = (Object_0004B6A0 *)data_0022FCE0->func_000128C0(0xb);
        Record_0004B6A0 *record = &records[slot];
        *record = other->records[slot];
        Entry_0004B6A0 *entry = &table->entries[index->index];
        record->state = 4;
        record->unknown_2c = 0;
        record->unknown_30 = (int)entry;
        other->records[slot] = *record;
        data_0022FCE0->func_000127C0(slot + 0x6d, (int)record);
        data_0022FCE0->func_000127C0(slot + 0xcd, 1);
    }
    for (id = 0xc; id <= 0x2b; id++) {
        Owner_0004B6A0 *owner = (Owner_0004B6A0 *)data_0022FCE0->func_000128C0(id);
        if (!owner)
            continue;
        Other_0004B6A0 *other = (Other_0004B6A0 *)data_0022FCE0->func_000128C0(owner->other);
        if (other) {
            func_00106F10(other->id, 0x11);
            break;
        }
    }
    unknown_fbc = 0xb4;
    unknown_5c = 0x43;
}
