extern "C" int __cdecl memcmp(const void *a, const void *b, unsigned int size);
extern "C" int __cdecl abs(int value);
extern "C" void *__cdecl memset(void *destination, int value, unsigned int size);

#pragma pack(push, 1)
struct PadPacket_00167180 {
    unsigned long packetNumber;
    unsigned short buttons;
    unsigned char analogButtons[8];
    short thumbLX;
    short thumbLY;
    short thumbRX;
    short thumbRY;
};
#pragma pack(pop)

struct PadState_00167180 {
    long x;
    long y;
    long z;
    long rx;
    long ry;
    long rz;
    long sliders[2];
    unsigned long povs[4];
    unsigned char buttons[32];
};

struct FormatObject_001678F0 {
    char unknown_00[0x14];
    unsigned long offset;
};

struct Axis_001678F0 {
    FormatObject_001678F0 *object;
    long min;
    long max;
    unsigned long deadZone;
};

struct Motors_00167180 {
    unsigned short left;
    unsigned short right;
};

#pragma pack(push, 2)
struct Feedback_00167180 {
    unsigned long status;
    char unknown_04[0x3e];
    Motors_00167180 motors;
    char unknown_46[0x42];
};
#pragma pack(pop)

unsigned long __stdcall func_001C3E85(void *device, Feedback_00167180 *feedback);
unsigned long __stdcall func_001C3EBD(void *device);
unsigned long __stdcall func_001C3E14(void *device, PadPacket_00167180 *packet);
int __stdcall func_00145B26(void *event);

struct Object_001E3828 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5();
    virtual void __stdcall slot6();
    virtual void __stdcall slot7();
    virtual void __stdcall slot8();
    virtual void __stdcall slot9();
    virtual void __stdcall slot10();
    virtual void __stdcall slot11();
    virtual void __stdcall slot12();
    virtual void __stdcall slot13();
    virtual void __stdcall slot14();
    virtual void __stdcall slot15();
    virtual void __stdcall slot16();
    virtual void __stdcall slot17();
    virtual void __stdcall slot18();
    virtual void __stdcall slot19();
    virtual void __stdcall slot20();
    virtual void __stdcall slot21();
    virtual void __stdcall slot22();
    virtual void __stdcall slot23();
    virtual void __stdcall slot24();
    virtual long __stdcall func_00167180();

    char unknown_04[0x10];
    void *device;
    char unknown_18[0x10];
    void *event;
    long lastResult;
    char unknown_30[0x2a4];
    PadState_00167180 state;
    PadState_00167180 prevState;
    Axis_001678F0 axes[8];
    Feedback_00167180 feedback;
    Motors_00167180 targetMotors;
};

static inline long codeToResult(unsigned long code)
{
    return (long)code <= 0 ? (long)code : (long)((code & 0xffff) | 0x80070000);
}

long __stdcall Object_001E3828::func_00167180()
{
    if (device) {
        if (memcmp(&feedback.motors, &targetMotors, sizeof(Motors_00167180)) != 0 && feedback.status != 0x3e5) {
            feedback.motors = targetMotors;
            func_001C3E85(device, &feedback);
        }

        long result = 0;
        unsigned long code = func_001C3EBD(device);
        if (code == 0 || (result = codeToResult(code)) >= 0) {
            PadPacket_00167180 packet;
            code = func_001C3E14(device, &packet);
            if (code == 0)
                result = 0;
            else
                result = codeToResult(code);
            if (result >= 0) {
                prevState = state;
                memset(&state, 0, sizeof(state));

                if (packet.thumbLX != 0)
                    state.x = packet.thumbLX;
                if (packet.thumbLY != 0)
                    state.y = -packet.thumbLY;
                if (packet.thumbRX != 0)
                    state.sliders[0] = packet.thumbRX;
                if (packet.thumbRY != 0)
                    state.sliders[1] = -packet.thumbRY;

                if (packet.analogButtons[0] > 30)
                    state.buttons[0] = (unsigned char)((packet.analogButtons[0] - 30) * 255 / 225);
                if (packet.analogButtons[1] > 30)
                    state.buttons[1] = (unsigned char)((packet.analogButtons[1] - 30) * 255 / 225);
                if (packet.analogButtons[2] > 30)
                    state.buttons[2] = (unsigned char)((packet.analogButtons[2] - 30) * 255 / 225);
                if (packet.analogButtons[3] > 30)
                    state.buttons[3] = (unsigned char)((packet.analogButtons[3] - 30) * 255 / 225);
                if (packet.analogButtons[4] > 30)
                    state.buttons[4] = (unsigned char)((packet.analogButtons[4] - 30) * 255 / 225);
                if (packet.analogButtons[5] > 30)
                    state.buttons[5] = (unsigned char)((packet.analogButtons[5] - 30) * 255 / 225);
                if (packet.analogButtons[6] > 30)
                    state.buttons[6] = (unsigned char)((packet.analogButtons[6] - 30) * 255 / 225);
                if (packet.analogButtons[7] > 30)
                    state.buttons[7] = (unsigned char)((packet.analogButtons[7] - 30) * 255 / 225);

                if (packet.buttons & 0x10)
                    state.buttons[8] = 0x80;
                if (packet.buttons & 0x20)
                    state.buttons[9] = 0x80;
                if (packet.buttons & 0x40)
                    state.buttons[10] = 0x80;
                if (packet.buttons & 0x80)
                    state.buttons[11] = 0x80;

                if ((packet.buttons & 0xf) == 1)
                    state.povs[0] = 0;
                else if ((packet.buttons & 0xf) == 2)
                    state.povs[0] = 18000;
                else if ((packet.buttons & 0xf) == 8)
                    state.povs[0] = 9000;
                else if ((packet.buttons & 0xf) == 4)
                    state.povs[0] = 27000;
                else if ((packet.buttons & 0xf) == 9)
                    state.povs[0] = 4500;
                else if ((packet.buttons & 0xf) == 10)
                    state.povs[0] = 13500;
                else if ((packet.buttons & 0xf) == 5)
                    state.povs[0] = 31500;
                else if ((packet.buttons & 0xf) == 6)
                    state.povs[0] = 22500;
                else
                    state.povs[0] = (unsigned long)-1;

                state.povs[1] = (unsigned long)-1;
                state.povs[2] = (unsigned long)-1;
                state.povs[3] = (unsigned long)-1;

                for (unsigned int i = 0; i < 8; i++) {
                    Axis_001678F0 *axis = &axes[i];
                    if (axis->object) {
                        long *slot = (long *)((char *)&state + axis->object->offset);
                        if (abs(*slot) < (long)(axis->deadZone * 32767 / 10000))
                            *slot = 0;
                        if (axis->max > axis->min)
                            *slot = (axis->max - axis->min) * (*slot + 0x8000) / 0xffff + axis->min;
                    }
                }

                if (event && state.x != prevState.x)
                    func_00145B26(event);
            }
        }

        if (result < 0 && lastResult >= 0 && event)
            func_00145B26(event);
        lastResult = result;
        return result;
    }
    return 0x800401f0;
}
