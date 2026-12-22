/* sym: ??0Object_00015D50@@QAE@PAX@Z = 0x00015420 */
// What func_00025700 hands back for a part: the part's data, with a value at 0x3c.
struct Data_0009CC40 {
    char unknown_00[0x3c];
    int value_3c;
};

// A loaded bank entry; its value at 0x8 is what func_0005E7B0 is handed.
struct Bank_0009CC40 {
    char unknown_00[8];
    void *data;
};

struct Motion_0005F060;

struct Object_00015D50 {
    Object_00015D50(void *owner);
    virtual ~Object_00015D50();

    int value_04;
    int value_08;
    int value_0c;
    int value_10;
    int value_14;
    int value_18;
    int value_1c;
    int value_20;
    int value_24;
    int value_28;
    int value_2c;
    int value_30;
    int value_34;
    char unknown_38[0xe0];

    void func_00015480();
    void func_00015D90();
};

// One part's placement in the player's part table (0x250 bytes each).
struct Part_0009CC40 {
    int value_00;
    int value_04;
    int value_08;
    int value_0c;
    int value_10;
    int value_14;
    int value_18;
    char unknown_1c[4];
    int value_20;
    int value_24;
    int value_28;
    char unknown_2c[4];
    int value_30;
    char unknown_34[4];
    int used;
    int value_3c;
    char unknown_40[0x210];
};

void *func_00025700(unsigned int index, int first, int second, int third);
int func_0005E790(void *motion, int value);
int func_0005E7B0(void *data, int first, int second, int third, int fourth);

// The player (0x1178 bytes).
struct Object_000A1C50 {
    char unknown_000[0x54];
    Part_0009CC40 *parts;
    char unknown_058[0x424];
    void *sounds[0x149];
    int motions[8];
    char unknown_9c0[0x468];
    void *effects[4];
    char unknown_e38[0x44];
    int motion_e7c;
    char unknown_e80[0xa0];
    Bank_0009CC40 *banks[0xd];
    void *value_f54;
    void *value_f58;
    Object_00015D50 *models[10];

    Motion_0005F060 *func_000A0150(int index, int value);
    void func_0009CC40(int bank);
};

// Loads the player's resources out of a bank: 13 banks, two single entries, a model for each of the 10 parts that has
// data (placed from the part table when the part is used), 329 sounds and 4 effects; then makes the motions out of
// motion 0xd8 (or 0xda) and hands four of them to the first bank's data.
void Object_000A1C50::func_0009CC40(int bank)
{
    unsigned int i;

    for (i = 0; i < 0xd; i++) {
        banks[i] = (Bank_0009CC40 *)func_00025700(1, bank, 0, i);
    }
    value_f54 = func_00025700(1, bank, 2, 0);
    value_f58 = func_00025700(1, bank, 1, 0);
    for (i = 0; i < 10; i++) {
        Data_0009CC40 *data = (Data_0009CC40 *)func_00025700(1, bank, 3, i);
        if (data) {
            // FAKEMATCH: a loop that runs once around the creation. It leaves no code, but its block changes the order of
            // base and index in the part reads below: retail has [parts + offset] at all twelve sites (0x9CD21
            // `mov ecx, [edx+ebx+0x38]` to 0x9CDBE `mov eax, [edx+ebx+0x30]`), the plain statement gives
            // [offset + parts].
            bool pending = true;
            while (pending) {
                models[i] = new Object_00015D50(data);
                pending = false;
            }
            if (models[i]) {
                models[i]->func_00015D90();
                if (parts[i].used) {
                    models[i]->value_04 = parts[i].value_00;
                    models[i]->value_08 = parts[i].value_04;
                    models[i]->value_0c = parts[i].value_08;
                    models[i]->value_14 = parts[i].value_0c;
                    models[i]->value_18 = parts[i].value_10;
                    models[i]->value_1c = parts[i].value_14;
                    models[i]->value_20 = parts[i].value_18;
                    models[i]->value_24 = 0;
                    models[i]->value_28 = parts[i].value_20;
                    models[i]->value_2c = parts[i].value_24;
                    models[i]->value_30 = parts[i].value_28;
                    models[i]->value_34 = 0;
                    models[i]->value_10 = parts[i].value_3c;
                    data->value_3c = parts[i].value_30;
                    models[i]->func_00015480();
                }
            }
        } else {
            models[i] = 0;
        }
    }
    for (i = 0; i < 0x149; i++) {
        sounds[i] = func_00025700(1, bank, 4, i);
    }
    for (i = 0; i < 4; i++) {
        effects[i] = func_00025700(1, bank, 8, i);
    }
    Motion_0005F060 *motion = func_000A0150(0xd8, 1);
    if (!motion) {
        motion = func_000A0150(0xda, 1);
    }
    motion_e7c = func_0005E790(motion, 1);
    motions[0] = func_0005E790(motion, 1);
    motions[1] = func_0005E790(motion, 1);
    motions[2] = func_0005E790(motion, 1);
    motions[3] = func_0005E790(motion, 1);
    motions[4] = func_0005E790(motion, 1);
    motions[5] = func_0005E790(motion, 1);
    motions[6] = func_0005E790(motion, 1);
    func_0005E7B0(banks[0]->data, motions[0], 0, (int)motion, 0);
    func_0005E7B0(banks[0]->data, motions[1], 0, (int)motion, 0);
    func_0005E7B0(banks[0]->data, motion_e7c, 0, (int)motion, 0);
    motions[7] = func_0005E790(motion, 1);
    func_0005E7B0(banks[0]->data, motions[7], 0, (int)motion, 0);
}
