struct Vector3 {
    float x;
    float y;
    float z;
};

struct Touch_000B94B0 {
    int busy;
    char unknown_04[4];
    Vector3 motion;
    char unknown_14[0x18];
    Vector3 direction;
    Touch_000B94B0 *next;
};

int func_000BA800(int bank, int kind, int sound, void *position, int handle);
float __fastcall func_0014C6B0(const Vector3 *vector);

struct Object_000B9960 {
    char unknown_000[0x48];
    int state;
    int unknown_04c;
    char unknown_050[4];
    int unknown_054;
    char unknown_058[8];
    int bank;
    int soundHandle;
    char unknown_068[4];
    int value_6c;
    int value_70;
    char unknown_074[0x11c];
    Touch_000B94B0 *touchA;
    char unknown_194[0x3c];
    Touch_000B94B0 *touchB;
    char unknown_1d4[0x54];
    unsigned int flags_228;
    char unknown_22c[0x10];
    int unknown_23c;
    char unknown_240[0xd4];
    int sound;
    unsigned int flags_318;
    Vector3 position;
    char unknown_328[0x40];
    Vector3 velocity;

    void func_000B97E0();
};

// When in state 1 with unknown_04c and unknown_054 set, scans touchA (if unknown_23c == -1) or touchB for the first
// touch with busy 0 or 1; if 0.7 * |motion| > 0.01, scales and clamps motion to [-1.5, 1.5] into velocity, sets
// bit 31 of flags_318 (copying value_6c to value_70 if bit 30 is clear), sets state to 7 or 3 by flags_228 bit 23,
// and triggers sound via func_000BA800 if sound != -1.
void Object_000B9960::func_000B97E0()
{
    switch (state) {
    case 1:
        if (!unknown_04c || !unknown_054) {
            return;
        }
        Touch_000B94B0 *touch;
        if (unknown_23c == -1) {
            touch = touchA;
        } else {
            touch = touchB;
        }
        while (touch) {
            if (touch->busy == 0 || touch->busy == 1) {
                float speed = func_0014C6B0(&touch->motion) * 0.7f;
                if (speed > 0.01f) {
                    velocity.x = touch->motion.x * speed;
                    velocity.y = touch->motion.y * speed;
                    velocity.z = touch->motion.z * speed;
                    float *components = &velocity.x;
                    for (int i = 0; i < 3; i++) {
                        if (components[i] > 1.5f) {
                            components[i] = 1.5f;
                        } else if (components[i] < -1.5f) {
                            components[i] = -1.5f;
                        }
                    }
                    flags_318 |= 0x80000000;
                    if (!(flags_318 & 0x40000000)) {
                        value_70 = value_6c;
                    }
                    state = (flags_228 & 0x800000) ? 7 : 3;
                    if (sound != -1) {
                        soundHandle = func_000BA800(bank, 0, sound, &position, soundHandle);
                    }
                }
                return;
            }
            touch = touch->next;
        }
        break;
    }
}
