/* const: 0x20000 */
/* const: 0x10000 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Entry_00015090;

struct Object_00015130 {
    void func_00015010(Entry_00015090 *entry, const Vector3 *position, int kind, int flag);
};

extern Object_00015130 data_001EB994;

// An entry of the move table (func_000A0120).
struct Entry_002104A0 {
    char unknown_00[0xc];
    int index;
};

// The parameters at 0xc90.
struct Data_00093920 {
    char unknown_00[0x5c];
    float total;
    unsigned int frames;
    char unknown_64[0x14];
    float share;
    char unknown_7c[0x2c];
    float limit;
};

// The settings at 0x2a0.
struct Settings_0009AA70 {
    char unknown_00[0x88];
    int lean_limit;
};

void __fastcall func_0014C340(Vector3 *vector, const Vector3 *offset);

extern float data_0020E6CC;

// The player (object 0x2c).
struct Object_000A1C50 {
    char unknown_000[0x11c];
    int motion;
    char unknown_120[0x58];
    Vector3 position_178;
    Vector3 position_184;
    Vector3 vector_190;
    char unknown_19c[4];
    Vector3 vector_1a0;
    char unknown_1ac[0xf4];
    Settings_0009AA70 *settings;
    char unknown_2a4[0x17c];
    Entry_00015090 *entry_420;
    char unknown_424[0x674];
    float height_a98;
    int value_a9c;
    int value_aa0;
    int value_aa4;
    char unknown_aa8[4];
    int value_aac;
    int next;
    float height_ab4;
    float rise;
    float fall;
    int value_ac0;
    int value_ac4;
    char unknown_ac8[4];
    int value_acc;
    int value_ad0;
    unsigned int frames;
    int frame;
    int value_adc;
    int value_ae0;
    int value_ae4;
    int value_ae8;
    char unknown_aec[0x2c];
    int value_b18;
    Vector3 offset_b1c;
    char unknown_b28[0xc];
    int value_b34;
    int value_b38;
    char unknown_b3c[0x2c];
    int value_b68;
    char unknown_b6c[0x124];
    Data_00093920 *data;
    char unknown_c94[0x10];
    Vector3 position_ca4;
    char unknown_cb0[0xc];
    int value_cbc;
    int value_cc0;
    int value_cc4;
    int value_cc8;
    int value_ccc;
    int value_cd0;
    float speed;
    char unknown_cd8[4];
    float value_cdc;
    char unknown_ce0[0x124];
    int value_e04;
    int value_e08;
    char unknown_e0c[0x60];
    int state;
    char unknown_e70[0x54];
    int value_ec4;
    char unknown_ec8[0x1ec];
    int count_10b4;
    char unknown_10b8[0x68];
    int lean;

    void func_00099D80(float height, unsigned int up, unsigned int down);
    void func_00099E20(float total, int steps, unsigned int count);
    void func_00099FC0();
    void func_0009A030();
    void func_0009A090();
    void func_0009AA70(int flags);
    void func_0009C0C0(int index);
    void func_0009C130(int kind);
    Entry_002104A0 *func_000A0120(int index);
    float func_000A0280(int index);
    int func_000A0320();
    int func_000A04F0();
    void func_000A1E20();
    void func_000A1F50();
};

// Starts a move by its flags: copies the position at 0xca4 to 0x178 / 0x184 and clears the move state, then per
// flag bit: 1 lands (func_00015010 kind 6; a fast landing with flag 0x20 picks a trick from func_000A04F0, else the
// next motion from the state at 0xe6c or the speed at 0xcd4), 2 / 4 / 0x10 / 0x2000 set up the frame split of
// func_00099E20 from the parameters at 0xc90, 0x10000 / 0x20000 / 0x800 / 0x40 / 0x4000 set flags or call helpers.
// Retail keeps `this` in ecx across func_00099D80 and func_00099E20 and calls func_000A1F50 (0x9AC16),
// func_000A1E20 (0x9ADBA) and func_000A0320 (0x9AF26) with it: it was compiled seeing that those callees leave ecx
// alone. With their bodies in this file (they ride along below) the compiler knows that too.
void Object_000A1C50::func_0009AA70(int flags)
{
    height_a98 = position_ca4.y;
    position_178 = position_ca4;
    value_cbc = 0;
    value_cc4 = 0;
    value_ac0 = 0;
    value_a9c = 0;
    value_aac = 0;
    value_ec4 = 0;
    value_ac4 = 0;
    value_acc = 0;
    value_b34 = 0;
    value_b38 = 0;
    position_184 = position_ca4;
    value_ad0 = 0;
    value_adc = 0;
    value_ae0 = 0;
    value_ae4 = 0;
    value_ae8 = 0;
    if (flags & 1) {
        data_001EB994.func_00015010(entry_420, &position_ca4, 6, 0);
        if ((speed < 0.0f ? -speed : speed) > data->limit && (flags & 0x20)) {
            value_adc = 1;
            next = func_000A04F0();
            value_ae4 = 0x2d;
            value_ae8 = 0x44;
            func_0009C0C0(next);
            func_0009C130(1);
            int half = (int)func_000A0280(func_000A0120(next)->index) / 2;
            func_00099D80(data->total, half, half);
            speed = data_0020E6CC * speed;
            value_ec4 = 1;
            motion = next;
            next = 0x6a;
            func_000A1F50();
            value_adc = 1;
            data_001EB994.func_00015010(entry_420, &position_ca4, 3, 0);
        } else {
            switch (state) {
            case 0x18: case 0x19: case 0x1a: case 0x1b:
                next = 0x1d;
                break;
            case 0x20: case 0x21: case 0x22: case 0x23:
                next = 0x25;
                break;
            case 0x28: case 0x29: case 0x2a: case 0x2b:
                next = 0x2d;
                break;
            case 0x30: case 0x31: case 0x32: case 0x33:
                next = 0x35;
                break;
            case 0x38: case 0x39: case 0x3a: case 0x3b:
                next = 0x3d;
                break;
            case 0x40: case 0x41: case 0x42: case 0x43:
                next = 0x45;
                break;
            case 0x48:
                next = 0x49;
                break;
            case 0x4c:
                next = 0x4d;
                break;
            default:
                if ((speed < 0.0f ? -speed : speed) > 0.69444442f) {
                    next = 0x6a;
                } else if ((speed < 0.0f ? -speed : speed) > 0.46296296f) {
                    next = 0x6d;
                } else if ((speed < 0.0f ? -speed : speed) > 0.0f) {
                    next = 0x70;
                } else {
                    next = 0x73;
                }
                break;
            }
            motion = next;
            float frames = (float)data->frames;
            func_00099D80(data->total, (int)(frames * data->share), (int)((1.0f - data->share) * frames));
            func_000A1E20();
        }
        value_a9c = 1;
        value_aa0 = 0;
        value_aa4 = 0;
    }
    if (flags & 2) {
        float frames = (float)data->frames;
        func_00099E20(data->total, (int)(frames * data->share), (int)((1.0f - data->share) * frames));
        value_aa0 = 1;
        value_aa4 = 1;
        value_aac = 0x24;
        next = 0x7e;
        motion = 0x7e;
    }
    if (flags & 4) {
        value_aa4 = 1;
        value_aa0 = 2;
        float frames = (float)data->frames;
        func_00099E20(data->total, (int)(frames * data->share), (int)((1.0f - data->share) * frames));
        motion = 0xa0;
    }
    if (flags & 0x10) {
        func_0014C340(&position_ca4, &offset_b1c);
        value_ad0 = 1;
        value_aa0 = 2;
        value_aa4 = 0;
        float frames = (float)data->frames;
        func_00099E20(data->total, (int)(frames * data->share), (int)((1.0f - data->share) * frames));
        value_ac0 = 0;
        if (func_000A0320() != value_b18) {
            next = 0x77;
            count_10b4++;
        } else {
            next = 0x76;
        }
        speed = speed * 0.5f;
        value_cc0 = value_e08;
        value_cc8 = 0;
        value_cd0 = 0;
        value_ccc = value_e08;
        motion = next;
        func_000A1E20();
    }
    if (flags & 0x2000) {
        if (speed < 0.0f) {
            if (lean < -settings->lean_limit) {
                value_ac4 = 1;
            }
        } else if (lean > settings->lean_limit) {
            value_ac4 = 1;
        }
        if (value_e04 != 0) {
            value_ac0 = 0;
            value_cc0 = value_e08;
            float frames = (float)data->frames;
            func_00099E20(data->total, (int)(frames * data->share), (int)((1.0f - data->share) * frames));
            value_aa0 = 2;
        }
    }
    if (flags & 0x10000) {
        value_b34 = 1;
    }
    if (flags & 0x20000) {
        value_b38 = 1;
    }
    if (flags & 0x800) {
        func_00099FC0();
    }
    if (flags & 0x40) {
        func_0009A030();
    }
    if (flags & 0x2000) {
        func_0009A090();
    }
    if (flags & 0x4000) {
        value_ac0 = value_b68;
    }
    position_178 = position_ca4;
    position_184 = position_ca4;
    height_ab4 = position_ca4.y;
    vector_1a0 = vector_190;
    vector_1a0.y = 0;
}

// Rides along: the body of src/funcs/func_00099D80.cpp. Plans a jump of the height over up frames rising and down
// frames falling: each step grows by the height over the sum 1 + 2 + ... of its frames (0xab8 rising, 0xabc
// falling), 0xcdc starts at up steps, 0xad4 counts all frames and 0xad8 starts at 0.
void Object_000A1C50::func_00099D80(float height, unsigned int up, unsigned int down)
{
    unsigned int sum = 0;
    for (unsigned int i = 0; i < up; i++) {
        sum += i + 1;
    }
    rise = height / sum;
    value_cdc = up * rise;
    sum = 0;
    for (unsigned int j = 0; j < down; j++) {
        sum += j + 1;
    }
    fall = height / sum;
    frames = up + down;
    frame = 0;
}

// Rides along: the body of src/funcs/func_00099E20.cpp. The share at 0xabc becomes the total at 0x5c of the data at
// 0xc90 divided by 1 + 2 + ... + count, and 0xcdc is cleared. The first two arguments are not read.
void Object_000A1C50::func_00099E20(float total, int steps, unsigned int count)
{
    unsigned int sum = 0;
    for (unsigned int i = 0; i < count; i++) {
        sum += i + 1;
    }
    fall = data->total / sum;
    value_cdc = 0;
}
