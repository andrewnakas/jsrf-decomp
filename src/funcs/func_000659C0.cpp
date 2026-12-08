int func_0004A7A0(float x, float y);
float func_0014C820(float value);

struct Port_000659C0 {
    int stickX;
    int stickY;
    char unknown_08[0x10];
    int rx;
    int ry;
    int pov;
    char unknown_24[0xc];
    int btn0;
    union {
        int btn1;
        unsigned char btn1Bytes[4];
    };
    int btn2;
    char unknown_3c[0x74];
};

struct Context_00251D7C {
    virtual ~Context_00251D7C();

    void *unknown_004;
    void *unknown_008;
    int unknown_00c;
    int unknown_010;
    Port_000659C0 ports[4];
    unsigned long devices;

    void func_0005F590();
};

extern Context_00251D7C *data_00251D7C;

struct Pad_00251DE0 {
    unsigned int raw;
    unsigned int held;
    unsigned int pressed;
    unsigned int released;
    unsigned int mask;
    float stickX;
    float stickY;
    float rx0;
    float rx1;
    float ry0;
    float ry1;
    float triggerR;
    float triggerL;
    int angle;
    float magnitude;
    unsigned long connected;
};

extern Pad_00251DE0 data_00251DE0[4];
extern Pad_00251DE0 data_00251EE0;
extern int data_00251F20;

// Polls all four controllers via data_00251D7C->func_0005F590(), packs button and POV bits into held/pressed/released
// masks, normalises stick and trigger axes (with deadzone 0.25..0.70), and copies the active port into data_00251EE0.
void func_000659C0()
{
    data_00251D7C->func_0005F590();
    for (unsigned int i = 0; i < 4; i++) {
        unsigned int bits = 0;
        bits = (bits << 1) | ((data_00251D7C->ports[i].btn2 >> 31) & 1);
        bits = (bits << 1) | ((data_00251D7C->ports[i].btn2 >> 23) & 1);
        bits = (bits << 1) | ((data_00251D7C->ports[i].btn1 >> 31) & 1);
        bits = (bits << 1) | ((data_00251D7C->ports[i].btn1 >> 23) & 1);
        bits = (bits << 1) | ((data_00251D7C->ports[i].btn1 >> 15) & 1);
        bits = (bits << 1) | ((data_00251D7C->ports[i].btn0 >> 31) & 1);
        bits = (bits << 1) | ((data_00251D7C->ports[i].btn0 >> 23) & 1);
        bits = (bits << 1) | ((data_00251D7C->ports[i].btn1 >> 7) & 1);
        bits = (bits << 1) | ((data_00251D7C->ports[i].btn0 >> 15) & 1);
        bits = (bits << 1) | ((data_00251D7C->ports[i].btn0 >> 7) & 1);
        bits = (bits << 1) | ((data_00251D7C->ports[i].btn2 >> 15) & 1);
        bits = (bits << 1) | ((data_00251D7C->ports[i].btn2 >> 7) & 1);

        int pov = data_00251D7C->ports[i].pov;
        if (pov != -1) {
            if (pov <= 4500 || pov >= 31500) {
                bits |= 0x1000;
            }
            if (pov >= 13500 && pov <= 22500) {
                bits |= 0x2000;
            }
            if (pov >= 22500 && pov <= 31500) {
                bits |= 0x4000;
            }
            if (pov >= 4500 && pov <= 13500) {
                bits |= 0x8000;
            }
        }

        data_00251DE0[i].pressed = (~data_00251DE0[i].held) & data_00251DE0[i].mask & bits;
        data_00251DE0[i].released = (~bits) & data_00251DE0[i].mask & data_00251DE0[i].held;
        data_00251DE0[i].raw = bits;
        data_00251DE0[i].held = data_00251DE0[i].mask & bits;
        data_00251DE0[i].mask |= ~bits;

        data_00251DE0[i].stickX = data_00251D7C->ports[i].stickX * 0.0001f;
        data_00251DE0[i].stickY = data_00251D7C->ports[i].stickY * 0.0001f;
        data_00251DE0[i].rx0 = data_00251D7C->ports[i].rx * 0.0001f;
        data_00251DE0[i].rx1 = data_00251D7C->ports[i].rx * 0.0001f;
        data_00251DE0[i].ry0 = data_00251D7C->ports[i].ry * 0.0001f;
        data_00251DE0[i].ry1 = data_00251D7C->ports[i].ry * 0.0001f;
        data_00251DE0[i].triggerL = (float)((data_00251D7C->ports[i].btn1 >> 16) & 0xff) * (1.0f / 255.0f);
        data_00251DE0[i].triggerR = (float)((data_00251D7C->ports[i].btn1 >> 24) & 0xff) * (1.0f / 255.0f);
        data_00251DE0[i].angle = func_0004A7A0(data_00251DE0[i].stickX, -data_00251DE0[i].stickY);

        float mag = func_0014C820(data_00251DE0[i].stickX * data_00251DE0[i].stickX +
                                 data_00251DE0[i].stickY * data_00251DE0[i].stickY) /
                    func_0014C820(2.0f);
        float scaled;
        if (mag < 0.25f) {
            scaled = 0.0f;
        } else if (mag > 0.7f) {
            scaled = 1.0f;
        } else {
            scaled = (mag - 0.25f) * (1.0f / 0.45f);
        }
        data_00251DE0[i].magnitude = scaled;

        data_00251DE0[i].connected = (data_00251D7C->devices & (1 << i)) >> i;
    }
    data_00251EE0 = data_00251DE0[data_00251F20];
}
