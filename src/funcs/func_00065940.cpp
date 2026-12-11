struct Context_00251D7C {
    virtual ~Context_00251D7C();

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

extern int data_00251DD8;
extern Pad_00251DE0 data_00251DE0[4];

// Clears data_00251DD8 and the four pads at 0x251DE0 (all but `connected`), then polls the controllers through
// data_00251D7C->func_0005F590().
void func_00065940()
{
    data_00251DD8 = 0;
    for (unsigned int i = 0; i < 4; i++) {
        data_00251DE0[i].pressed = 0;
        data_00251DE0[i].released = 0;
        data_00251DE0[i].held = 0;
        data_00251DE0[i].raw = 0;
        data_00251DE0[i].mask = 0;
        data_00251DE0[i].stickX = 0.0f;
        data_00251DE0[i].stickY = 0.0f;
        data_00251DE0[i].rx0 = 0.0f;
        data_00251DE0[i].rx1 = 0.0f;
        data_00251DE0[i].ry0 = 0.0f;
        data_00251DE0[i].ry1 = 0.0f;
        data_00251DE0[i].triggerL = 0.0f;
        data_00251DE0[i].triggerR = 0.0f;
        data_00251DE0[i].angle = 0;
        data_00251DE0[i].magnitude = 0.0f;
    }
    data_00251D7C->func_0005F590();
}
