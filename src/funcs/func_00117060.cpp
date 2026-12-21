struct Entry_001160D0 {
    int id;
    const char *name;
};

// Object 5, the sound player.
struct Object_00116A10 {
    char unknown_000[0x68];
    void *handles[2];
    char unknown_070[0x10];
    int value_80;
    char unknown_084[0xc];
    float volume;
    char unknown_094[0x38];
    int playing;
    float step;
    char unknown_0d4[0xc];
    int value_e0;
    char unknown_0e4[0xc];
    int fading;
    int value_f4;
    char unknown_0f8[0x8];
    int value_100;
    char unknown_104[0x4];
    int alternate;
    char unknown_10c[0x4];
    int value_110;

    int func_001160D0(int kind, int id);
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;
extern const Entry_001160D0 data_001D3878[];

void func_0013AA80(void *handle, int value);
void func_0013AA70(void *handle, char value);
void func_0013AA60(void *handle, char value);
void func_0013A6B0(void *handle);
void func_0013AEB0(void *handle, const char *name);

// Starts music `id` (kind 1 of func_001160D0) on object 5's ADX handle at +0x6c at full volume, fading in over
// `frames` frames (step 1 / frames); id 11 also clears the alternate flag at +0x108.
void func_00117060(int id, unsigned int frames)
{
    Object_00116A10 *object = (Object_00116A10 *)data_0022FCE0->func_000128C0(5);
    if (object) {
        int channel = 1;
        if (id == 0xb) {
            object->alternate = 0;
        }
        object->playing = 1;
        object->value_80 = 1;
        object->volume = 1.0f;
        object->value_f4 = 0;
        func_0013AA80(object->handles[channel], 0);
        func_0013AA70(object->handles[channel], 1);
        int index = object->func_001160D0(1, id);
        if (index >= 0) {
            func_0013AA60(object->handles[channel], 1);
            func_0013A6B0(object->handles[channel]);
            func_0013AEB0(object->handles[channel], data_001D3878[index].name);
        }
        // FAKEMATCH: one-pass flag loop. Retail aligns the join at 0x117100 like a loop head (`jmp 0x117100` at
        // 0x1170FB, pad `lea ecx, [ecx]` at 0x1170FD) but has no loop there; the honest straight-line tail
        // leaves no pad. A loop whose exit is known only after copy propagation reproduces it.
        int done = 0;
        while (!done) {
            object->value_110 = 1;
            object->value_100 = 0;
            object->value_e0 = 0;
            object->step = 1.0f / frames;
            object->fading = 1;
            done = 1;
        }
    }
}
