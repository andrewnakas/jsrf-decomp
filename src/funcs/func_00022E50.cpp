/* sym: ??0Object_0001E4D0@@QAE@PAX@Z = 0x0001E4D0 */
/* sym: ??0Object_000800D0@@QAE@HPAMPAHH@Z = 0x00084010 */
void *func_00025700(unsigned int index, int first, int second, int third);

struct Game {
    int func_000127E0(int id);
};

extern Game *data_0022FCE0;

// The 15-bit pseudo-random generator (data_00251F28).
struct Object_00066980 {
    float func_00066950();
};

extern Object_00066980 data_00251F28;

// The class whose table at 0x1CD088 holds only its scalar deleting destructor 0x84160 (constructor 0x84010).
struct Object_000800D0 {
    Object_000800D0(int value, float *position, int *rotation, int unused);
    virtual ~Object_000800D0();

    void func_000800D0(int value);

    void *block;
    int id;
};

// A record +0x60 of the block points at: a scale at +0x2.
struct Record_00022E50 {
    short unknown_00;
    short scale;
};

// What func_00025700 (9, stage) gives (kept at +0xdc): the entry count (+0x18), the 0x12c-byte entry sources (+0x1c),
// the counts of the func_0001F820 (+0x44) and func_0001F8B0 (+0x64) passes, records (+0x60), values (+0x68), game
// value indices (+0x7c), kinds (+0x88) and default ids (+0x8c), one per entry index.
struct State_00022E50 {
    char unknown_00[0x18];
    unsigned int count;
    char *sources;
    char unknown_20[0x24];
    unsigned int passes;
    char unknown_48[0x18];
    Record_00022E50 **records;
    unsigned int calls;
    int *values;
    char unknown_6c[0x10];
    int *indices;
    char unknown_80[8];
    int *kinds;
    int *ids;
};

// What +0x8 of an entry points at: its index (+0x4), whether it has a part (+0x8), and per key (count at +0x34) a
// record index (+0x38), a result (+0x48) and whether it is scaled (+0x4c).
struct Info_00022E50 {
    int unknown_00;
    int index;
    int part;
    char unknown_0c[0x28];
    unsigned int count;
    int *records;
    char unknown_3c[0xc];
    int *results;
    int *scaled;
};

// A 0xa8-byte record made here.
struct Object_0001E4D0 {
    int unknown_00;
    int unknown_04;
    Info_00022E50 *data;
    Object_000800D0 *part;
    char unknown_10[0x58];
    int kind;
    char unknown_6c[0x20];
    int id;
    char unknown_90[0x18];

    Object_0001E4D0(void *data);
};

// Node child with the table at 0x1C4BA8 (destructor 0x22990).
struct Object_00022990 {
    char unknown_00[0x8c];
    int stage;
    char unknown_90[0x4c];
    State_00022E50 *state;
    Object_0001E4D0 **entries;

    void func_0001F820(int index);
    void func_0001F8B0(int index);
    void func_00022E50(void *block);
};

// Builds the entries of the block func_00025700 (9, stage) gives (the caller passes the same block, unused): one
// Object_0001E4D0 per entry source; from the third entry on, the id of each kind-2 entry (game value 0x2d + index, or
// the block's default) and its part (Object_000800D0, when func_00025700 (1, id) has one; otherwise its value is
// cleared); then the func_0001F8B0 and func_0001F820 passes, each entry's scaled results (a random value times the
// record's scale) and the entries' kinds.
void Object_00022990::func_00022E50(void *)
{
    int rotation[3] = {0, 0, 0};
    float position[3] = {0.0f, 0.0f, 0.0f};
    State_00022E50 *block = (State_00022E50 *)func_00025700(9, stage, 0, 0);
    state = block;
    entries = new Object_0001E4D0 *[block->count];
    unsigned int i;
    for (i = 0; i < state->count; i++)
        entries[i] = new Object_0001E4D0(state->sources + i * 0x12c);
    for (i = 2; i < state->count; i++) {
        Object_0001E4D0 *entry = entries[i];
        entry->id = -1;
        int index = entry->data->index;
        if (state->kinds[index] == 2) {
            if (block->indices[index] >= 0)
                entry->id = data_0022FCE0->func_000127E0(block->indices[index] + 0x2d);
            else
                entry->id = block->ids[index];
        }
    }
    for (i = 2; i < state->count; i++) {
        Object_0001E4D0 *entry = entries[i];
        if (state->kinds[entry->data->index] == 2 && entry->data->part) {
            if (entry->id == -1) {
                state->values[entry->data->index] = 0;
            } else if (func_00025700(1, entry->id, 0, 0)) {
                entry->part = new Object_000800D0(entry->id, position, rotation, 0);
                entry->part->func_000800D0(0);
            } else {
                state->values[entry->data->index] = 0;
            }
        }
    }
    for (i = 0; i < state->calls; i++)
        func_0001F8B0(i);
    for (i = 0; i < state->passes; i++)
        func_0001F820(i);
    for (i = 0; i < state->count; i++) {
        Object_0001E4D0 *entry = entries[i];
        for (unsigned int j = 0; j < entry->data->count; j++) {
            if (state->records[entry->data->records[j]] && entry->data->scaled[j]) {
                entry->data->results[j] =
                    (int)(data_00251F28.func_00066950() * state->records[entry->data->records[j]]->scale);
            }
        }
    }
    for (i = 2; i < state->count; i++)
        entries[i]->kind = state->kinds[entries[i]->data->index];
}
