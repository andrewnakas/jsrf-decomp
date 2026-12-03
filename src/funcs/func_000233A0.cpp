/* sym: ??0Object_000F7990@@QAE@PAUNode@@HIHMH@Z = 0x000F7990 */
void *func_00025700(unsigned int index, int first, int second, int third);
int func_0005E790(void *source, int flags);
void func_00116870();
void func_00117280(int slot, int track);
void func_000F78E0(float value);
void func_000F78C0(int value);

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Node;

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

// Object 0x1164 (0x130 bytes, constructor 0xF7990).
struct Object_000F7990 {
    Object_000F7990(Node *owner, int id, unsigned int flags, int mode, float value, int argument);

    char unknown_000[0x130];
};

// The setters 0x23A30 / 0x23A60 (two vectors) and 0x23AB0 / 0x23AC0 (two values) of objects 0x1ddc and 0xeb.
struct Object_00023A90 {
    void func_00023A30(const Vector3 *vector);
    void func_00023A60(const Vector3 *vector);
    void func_00023AB0(int value);
    void func_00023AC0(int value);
};

// One row per stage (0x1EC690, 0x14 bytes), found by its id.
struct Entry_2ABC0 {
    int id;
    int unknown_04;
    int unknown_08;
    int value;
    int unknown_10;
};

extern Entry_2ABC0 data_001EC690[];

// The tracks of the block at +0x19c.
struct Tracks_000233A0 {
    unsigned int count;
    int unknown_04;
    int *tracks;
};

// The block +0xdc points at: the current slot (+0x8), a value (+0xc), a flag (+0x14), the entry count (+0x18),
// records (+0x60), the count of the func_0005E790 pass (+0x64), values (+0x68), per slot a block (+0xe8) and its
// counts (+0x138), a flag (+0x178) and the tracks (+0x19c).
struct State_000233A0 {
    char unknown_00[8];
    int slot;
    int unknown_0c;
    char unknown_10[4];
    int unknown_14;
    unsigned int count;
    char unknown_1c[0x44];
    void **records;
    unsigned int calls;
    int *values;
    char unknown_6c[0x7c];
    void *blocks[20];
    int *counts[16];
    int unknown_178;
    char unknown_17c[0x20];
    Tracks_000233A0 tracks;
};

// What +0x8 of an entry points at: its index (+0x4), its key count (+0x34) and record indices (+0x38), and two
// counts (+0xc4, +0xf8).
struct Info_000233A0 {
    int unknown_00;
    int index;
    char unknown_08[0x2c];
    unsigned int count;
    int *records;
    char unknown_3c[0x88];
    unsigned int second;
    char unknown_c8[0x30];
    unsigned int first;
};

// An entry (0xa8 bytes, Object_0001E4D0).
struct Entry_000233A0 {
    char unknown_00[8];
    Info_000233A0 *data;
    char unknown_0c[0x40];
    int *firsts;
    int *seconds;
    char unknown_54[0x14];
    int kind;
    char unknown_6c[4];
    int motion;
};

// Node child with the table at 0x1C4BA8 (destructor 0x22990).
struct Object_00022990 {
    char unknown_00[0x8c];
    int stage;
    int row;
    char unknown_94[0x28];
    int *unknown_bc;
    int *unknown_c0;
    char unknown_c4[0x18];
    State_000233A0 *state;
    Entry_000233A0 **entries;
    char unknown_e4[0x1c];
    int unknown_100;

    void func_00022E50(void *block);
    void func_0001E600();
    void func_000233A0();
};

// A handler per entry kind (0x1EBC80), called with the entry index.
extern void (Object_00022990::*data_001EBC80[])(int index);

// Sets the node up: builds its entries (func_00022E50), finds its stage's row, starts the block's first track, makes
// object 0x1164 when the slot's flag (or no slot block) asks for it, resets object 0x1ddc, gives each entry its two
// arrays, runs func_0001E600, each entry's motion (func_0005E790 of its first record) and each live entry's kind
// handler from the third on.
void Object_00022990::func_000233A0()
{
    Vector3 position = {0.0f, 0.0f, 0.0f};
    Vector3 direction = {0.0f, 0.0f, -1.0f};
    Object_00023A90 *camera = (Object_00023A90 *)data_0022FCE0->func_000128C0(0x1ddc);
    func_00022E50(func_00025700(9, stage, 0, 0));
    if (state->count > 0) {
        unknown_bc = new int[state->count];
        unknown_c0 = new int[state->count];
    }
    for (row = 0; data_001EC690[row].id != stage; row++)
        ;
    Tracks_000233A0 *tracks = &state->tracks;
    func_00116870();
    if (tracks->count > 0)
        func_00117280(0, tracks->tracks[0]);
    void *existing = data_0022FCE0->func_000128C0(0x1164);
    if (state->blocks[state->slot]) {
        if (state->unknown_178 && !existing) {
            new Object_000F7990((Node *)data_0022FCE0->func_000128C0(9), 0x1164, 4, 0, 1.5f, 0);
            func_000F78E0(30.0f);
            func_000F78C0(1);
        }
        unknown_100 = *state->counts[state->slot] - 1;
        if (unknown_100 < 0)
            unknown_100 = 0;
    } else if (!existing) {
        new Object_000F7990((Node *)data_0022FCE0->func_000128C0(9), 0x1164, 4, 0, 1.5f, 0);
        func_000F78E0(30.0f);
        func_000F78C0(1);
    }
    camera->func_00023A30(&position);
    camera->func_00023A60(&direction);
    camera->func_00023AC0(0);
    unsigned int i;
    for (i = 0; i < state->count; i++) {
        if (entries[i]->data->first)
            entries[i]->firsts = new int[entries[i]->data->first];
        if (entries[i]->data->second)
            entries[i]->seconds = new int[entries[i]->data->second];
    }
    camera->func_00023AB0(state->unknown_0c);
    if (!state->unknown_14) {
        Object_00023A90 *other = (Object_00023A90 *)data_0022FCE0->func_000128C0(0xeb);
        if (other)
            other->func_00023AB0(0);
    }
    func_0001E600();
    for (i = 0; i < state->count; i++) {
        if (state->calls > 0 && state->values[entries[i]->data->index] && entries[i]->data->count > 0)
            entries[i]->motion = func_0005E790(state->records[entries[i]->data->records[0]], 1);
    }
    for (i = 0; i < state->count; i++) {
        if (i >= 2 && state->values[entries[i]->data->index])
            (this->*data_001EBC80[entries[i]->kind])(i);
    }
}
