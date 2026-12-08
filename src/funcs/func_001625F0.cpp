struct MouseData {
    long axes[3];
    unsigned char buttons[4];
};

// The class whose table is at 0x1E1968 (input device).
struct Object_001E1968 {
    virtual void __stdcall slot0();

    long __stdcall func_001625F0(int count, void *argument1, void *argument2);

    char unknown_04[0x274];
    unsigned long axisCount;
    unsigned long buttonCount;
    char unknown_280[0x30];
    char stateBuf[0x100];
};

// Queries a mouse button (0x201..0x204 digital, 0x208..0x20B analog) or axis (0x205..0x207) value and range from
// the current input snapshot, returning 0x800710D8 if the control id is out of range or inactive.
long __stdcall Object_001E1968::func_001625F0(int count, void *argument1, void *argument2)
{
    MouseData *mouse = (MouseData *)stateBuf;
    unsigned long value = 0;
    unsigned long range = 0;
    long result = 0x800710D8;

    if (count != 0) {
        if (count >= 0x201 && count <= 0x204) {
            unsigned long idx = count - 0x201;
            if (idx < buttonCount && mouse->buttons[idx]) {
                value = 0x80;
                range = 0x80;
                result = 0;
            }
        } else if (count >= 0x205 && count <= 0x207) {
            unsigned long idx = count - 0x205;
            if (idx < axisCount) {
                value = mouse->axes[idx];
                range = 0x2710;
                result = 0;
            }
        } else if (count >= 0x208 && count <= 0x20B) {
            unsigned long idx = count - 0x208;
            if (idx < buttonCount && mouse->buttons[idx]) {
                value = mouse->buttons[idx];
                range = 0xFF;
                result = 0;
            }
        }
    }

    if (argument1)
        *(unsigned long *)argument1 = value;
    if (argument2)
        *(unsigned long *)argument2 = range;
    return result;
}
