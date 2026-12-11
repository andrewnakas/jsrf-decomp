/* fuzzy: 88.4 */
struct Interface_002589F4 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4();
    virtual long __stdcall slot5();
    virtual long __stdcall slot6();
    virtual long __stdcall slot7();
    virtual long __stdcall slot8();
    virtual long __stdcall slot9();
    virtual long __stdcall slot10();
    virtual long __stdcall slot11();
    virtual long __stdcall slot12();
    virtual long __stdcall slot13();
    virtual long __stdcall slot14();
    virtual long __stdcall slot15();
    virtual long __stdcall slot16();
    virtual long __stdcall slot17(int id, unsigned int entry, int left, int right);
    virtual long __stdcall slot18();
    virtual long __stdcall slot19();
    virtual long __stdcall slot20();
    virtual long __stdcall slot21();
    virtual long __stdcall slot22();
    virtual long __stdcall slot23(int id, unsigned int entry, int flags);
};

extern Interface_002589F4 *data_002589F4;

// A bank of voices: per voice a current and a target level, a step and what to do on arrival.
struct Bank_00117EB0 {
    int id;
    int count;
    char unknown_08[8];
    int enabled;
    char unknown_14[0x14];
    float *current;
    float *target;
    float *step;
    int *mode;
};

struct Object_00118CB0 {
    char unknown_0000[0x3eb8];
    float master;
    char unknown_3ebc[0x5c];
    int count;
    Bank_00117EB0 *banks[256];

    int func_00117F40(int id, unsigned int index);
    void func_00118410();
};

// Fades every voice of every enabled bank: its level steps toward the target and, on arrival, takes it and runs the
// voice's mode (1: func_00117F40, 2: slot 23 of data_002589F4 with flag 1). Every voice not at its target gets the
// volume -2500 * (1 - level * master * level) (or -10000 at level 0) through slot 17.
void Object_00118CB0::func_00118410()
{
    for (int b = 0; b < count; b++) {
        Bank_00117EB0 *bank = banks[b];
        if (bank->enabled == 0) {
            continue;
        }
        for (int i = 0; i < bank->count; i++) {
            if (bank->current[i] == bank->target[i]) {
                continue;
            }
            int arrived = 0;
            if (bank->current[i] > bank->target[i]) {
                bank->current[i] -= bank->step[i];
                if (bank->current[i] <= bank->target[i]) {
                    arrived = 1;
                }
            } else {
                bank->current[i] += bank->step[i];
                if (bank->current[i] >= bank->target[i]) {
                    arrived = 1;
                }
            }
            if (arrived) {
                bank->current[i] = bank->target[i];
                switch (bank->mode[i]) {
                case 1: {
                    int handle = bank->id << 16 | i;
                    func_00117F40(handle >> 16 & 0xffff, handle & 0xffff);
                    break;
                }
                case 2: {
                    int handle = bank->id << 16 | i;
                    if (handle >= 0) {
                        int id = handle >> 16 & 0xffff;
                        unsigned int index = handle & 0xffff;
                        data_002589F4->slot23(id, index, 1);
                    }
                    break;
                }
                }
            }
            float level = bank->current[i];
            float share = 1.0f - level * level * master;
            int volume;
            if (share == 1.0f) {
                volume = -10000;
            } else {
                volume = (int)(share * -2500.0f);
            }
            data_002589F4->slot17(bank->id, i + 1, volume, volume);
        }
    }
}
