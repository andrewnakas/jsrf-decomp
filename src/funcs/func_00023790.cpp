int func_000256C0(unsigned int index, int argument);
int func_000FE620(int index);
int func_00116980(int which);
void func_001169B0(int a, int b, float c, unsigned int d);

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

// The setters 0x23A30 / 0x23A60 (two vectors) and 0x23AB0 / 0x23AC0 (two values) of objects 0x1ddc and 0xeb.
struct Object_00023A90 {
    void func_00023A30(const Vector3 *vector);
    void func_00023A60(const Vector3 *vector);
    void func_00023AC0(int value);
};

struct Object_00039BE0 {
    int func_0003A8C0(unsigned int index);
};

extern Object_00039BE0 data_001EFFB0;
extern unsigned int data_00251EE8;

// The block +0xdc points at: the last row (+0x4), the entry count (+0x18), per info index a count (+0x88) and the
// track count (+0x19c).
struct State_00023790 {
    int unknown_00;
    int rows;
    char unknown_08[0x10];
    unsigned int count;
    char unknown_1c[0x6c];
    unsigned int *counts;
    char unknown_8c[0x110];
    unsigned int tracks;
};

// What +0x8 of an entry points at: its index (+0x4).
struct Info_00023790 {
    int unknown_00;
    int index;
};

// An entry (0xa8 bytes, Object_0001E4D0): its info (+0x8) and kind (+0x68).
struct Entry_00023790 {
    char unknown_00[8];
    Info_00023790 *info;
    char unknown_0c[0x5c];
    int kind;
};

// Node child with the table at 0x1C4BA8 (destructor 0x22990).
struct Object_00022990 {
    char unknown_00[0x88];
    int mode;
    int stage;
    int unknown_90;
    int row;
    int paused;
    char unknown_9c[0x14];
    int track;
    char unknown_b4[0x28];
    State_00023790 *state;
    Entry_00023790 **entries;

    void func_0001E8C0();
    int func_00021830();
    void func_000214C0();
    void func_00021B20(unsigned int index);
    void func_00021D00();
    void func_00021D90(unsigned int index);
    void func_00021F30();
    void func_00022010(unsigned int index);
    void func_00022530(unsigned int index);
    void func_00022AF0();
    void func_000233A0();
    void func_00023790();
};

// A handler per entry kind (0x1EBCF0), called with the entry index.
extern void (Object_00022990::*data_001EBCF0[])(unsigned int index);

// Slot 4 of the table at 0x1C4BA8, one step of the node by its mode (+0x88). Mode 0: once block 9 of the stage is
// there, sets the node up (func_000233A0); with tracks it starts sound 0x3c (unless the stage is 200..279) and goes
// to mode 1, without them to mode 2. Mode 1: goes to mode 2 when func_00116980 (0) gives 2, and resets object
// 0x1ddc's two vectors and value. Mode 2: runs each entry's four steps (and, from the third entry on, its kind
// handler when its info's count is set), then the node's own steps; moves to the next row unless paused; on the last
// row it ends the node (func_0001E8C0) when its run finished and nothing plays; it also ends it when the stage is
// done (func_0003A8C0) and flag 1 or 4 of 0x251EE8 is set.
void Object_00022990::func_00023790()
{
    Object_00023A90 *camera = (Object_00023A90 *)data_0022FCE0->func_000128C0(0x1ddc);
    Vector3 position = {0.0f, 0.0f, 0.0f};
    Vector3 direction = {0.0f, 0.0f, -1.0f};
    switch (mode) {
    case 0:
        if (func_000256C0(9, stage)) {
            func_000233A0();
            if (state->tracks) {
                if (stage < 200u || stage >= 280u)
                    func_001169B0(0, 0, 0.95f, 0x3c);
                mode = 1;
            } else {
                mode = 2;
            }
        }
        break;
    case 1:
        if (func_00116980(0) == 2)
            mode = 2;
        camera->func_00023A30(&position);
        camera->func_00023A60(&direction);
        camera->func_00023AC0(0);
        break;
    case 2: {
        func_00022AF0();
        for (unsigned int i = 0; i < state->count; i++) {
            func_00022530(i);
            func_00021D90(i);
            func_00022010(i);
            func_00021B20(i);
            if (i >= 2) {
                Entry_00023790 *entry = entries[i];
                if (state->counts[entry->info->index] > 0)
                    (this->*data_001EBCF0[entry->kind])(i);
            }
        }
        int finished = func_00021830();
        func_000214C0();
        func_00021F30();
        func_00021D00();
        if (row < state->rows - 1) {
            if (!paused)
                row++;
        } else {
            int playing = func_000FE620(track);
            if (finished && !playing && !func_00116980(0) && !func_00116980(1)) {
                func_0001E8C0();
                return;
            }
        }
        if (data_001EFFB0.func_0003A8C0(stage) && (data_00251EE8 & 5))
            func_0001E8C0();
        break;
    }
    }
}
