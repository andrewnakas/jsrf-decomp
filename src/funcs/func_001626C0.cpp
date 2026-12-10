extern "C" int __cdecl abs(int value);

struct JoystickData {
    long axes[6];
    long sliders[2];
    unsigned long povs[4];
    unsigned char buttons[32];
};

// The class whose table is at 0x1E1968 (input device).
struct Object_001E1968 {
    virtual void __stdcall slot0();

    long __stdcall func_001626C0(int count, void *argument1, void *argument2);

    char unknown_04[0x274];
    unsigned long axisCount;
    unsigned long buttonCount;
    unsigned long povCount;
    char unknown_284[0x2c];
    char stateBuf[0x100];
};

// Queries a joystick button, axis, slider, POV, or directional pseudo-control value and range from the
// current input snapshot, returning 0x800710D8 if the control id is out of range or inactive.
long __stdcall Object_001E1968::func_001626C0(int count, void *argument1, void *argument2)
{
    JoystickData *joy = (JoystickData *)stateBuf;
    unsigned long value = 0;
    unsigned long range = 0;
    long result = 0x800710D8;

    if (count != 0) {
        if (count >= 0x101 && count <= 0x120) {
            unsigned long idx = count - 0x101;
            if (idx < buttonCount && joy->buttons[idx]) {
                value = 0x80;
                range = 0x80;
                result = 0;
            }
        } else if (count >= 0x121 && count <= 0x126) {
            unsigned long idx = count - 0x121;
            if (idx < axisCount) {
                value = joy->axes[idx];
                range = 0x2710;
                result = 0;
            }
        } else if (count >= 0x127 && count <= 0x128) {
            unsigned long idx = count - 0x127;
            if (idx < 2) {
                value = joy->sliders[idx];
                range = 0x2710;
                result = 0;
            }
        } else if (count >= 0x129 && count <= 0x12c) {
            unsigned long idx = count - 0x129;
            if (idx < povCount && (unsigned short)joy->povs[idx] != 0xffff) {
                value = joy->povs[idx];
                range = 0x8ca0;
                result = 0;
            }
        } else if (count >= 0x12d && count <= 0x14c) {
            unsigned long idx = count - 0x12d;
            if (idx < buttonCount && joy->buttons[idx]) {
                value = joy->buttons[idx];
                range = 0xff;
                result = 0;
            }
        } else if (count >= 0x14d && count <= 0x158) {
            unsigned long idx = (count - 0x14d) / 2;
            int dir = (count - 0x14d) & 1;
            if (idx < axisCount) {
                if ((dir && joy->axes[idx] > 0) || (!dir && joy->axes[idx] < 0)) {
                    value = abs(joy->axes[idx]);
                    range = 0x2710;
                    result = 0;
                }
            }
        } else if (count >= 0x159 && count <= 0x168) {
            unsigned long idx = (count - 0x159) / 4;
            int dir = (count - 0x159) & 3;
            if (idx < povCount) {
                int angle = (unsigned short)joy->povs[idx];
                if (angle >= dir * 9000 - 4500 && angle <= dir * 9000 + 4500) {
                    value = 0x80;
                    range = 0x80;
                    result = 0;
                }
            }
        } else if (count >= 0x169 && count <= 0x16c) {
            int idx = (count - 0x169) / 2;
            int dir = (count - 0x169) & 1;
            if (idx < 2) {
                if ((dir && joy->sliders[idx] > 0) || (!dir && joy->sliders[idx] < 0)) {
                    value = abs(joy->sliders[idx]);
                    range = 0x2710;
                    result = 0;
                }
            }
        }
    }

    if (argument1)
        *(unsigned long *)argument1 = value;
    if (argument2)
        *(unsigned long *)argument2 = range;
    return result;
}
