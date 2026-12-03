struct Object_000A1C50 {
    char unknown_0000[0xa90];
    int unknown_a90;
    char unknown_0a94[0x2c];
    int pitch;
    char unknown_0ac4[0x1f8];
    int angleX;
    int unknown_cc0;
    int angleZ;
    char unknown_0cc8[0xc];
    float speed;
    char unknown_0cd8[0x448];
    int slopePitch;

    void func_00091A60();
};

// Zeroes angleX/angleZ and sets pitch (+0xac0) to slopePitch (+0x1120) or 0 depending on unknown_a90, slopePitch sign, and speed sign.
void Object_000A1C50::func_00091A60()
{
    angleX = 0;
    angleZ = 0;
    if (unknown_a90 != 0) {
        if (slopePitch > 0) {
            if (speed < 0.0f) {
                pitch = slopePitch;
            } else {
                pitch = 0;
            }
        } else {
            if (speed < 0.0f) {
                pitch = 0;
            } else {
                pitch = slopePitch;
            }
        }
    } else {
        if (slopePitch > 0) {
            if (speed < 0.0f) {
                pitch = 0;
            } else {
                pitch = slopePitch;
            }
        } else {
            if (speed < 0.0f) {
                pitch = slopePitch;
            } else {
                pitch = 0;
            }
        }
    }
}
