float __fastcall func_0014C640(int angle);
float __fastcall func_0014C620(int angle);
float func_0014C7F0(float value);

// One entry of the array at 0x44 (0x1d0 bytes).
struct Entry_000BCC00 {
    char unknown_00[0x48];
    unsigned int flags;
    char unknown_4c[0x28];
    float sizeX;
    float sizeY;
    float sizeZ;
    char unknown_80[0x24];
    float turn;
    int angleX;
    int angleY;
    int angleZ;
    char unknown_b4[0x3c];
    float base;
    char unknown_f4[0xdc];
};

struct Object_000BC0C0 {
    char unknown_00[0x44];
    Entry_000BCC00 *entries;

    void func_000BCC00(int index);
};

// Sets the entry's turn at 0xa4 from its angles and sizes: the larger of two projected extents (scaled by 1.4
// in the 0x20000000 modes) chosen by the mode bits, then base (0xf0) less the result's func_0014C7F0.
void Object_000BC0C0::func_000BCC00(int index)
{
    float extent[2];
    unsigned int flags = entries[index].flags;
    if ((flags & 0x20000000) && !(flags & 0x5000000)) {
        extent[0] = func_0014C7F0(func_0014C640(entries[index].angleX) * entries[index].sizeY * 1.4f);
        extent[1] = func_0014C7F0(func_0014C620(entries[index].angleZ) * entries[index].sizeX * 1.4f);
        if (extent[0] > extent[1]) {
            entries[index].turn = extent[0];
        } else {
            entries[index].turn = extent[1];
        }
    } else if ((flags & 0x20000000) && (flags & 0x1000000)) {
        extent[0] = func_0014C7F0(func_0014C640(entries[index].angleX) * entries[index].sizeY * 1.4f);
        extent[1] = func_0014C7F0(func_0014C640(entries[index].angleZ) * entries[index].sizeZ * 1.4f);
        if (extent[0] > extent[1]) {
            entries[index].turn = extent[0];
        } else {
            entries[index].turn = extent[1];
        }
    } else if ((flags & 0x20000000) && (flags & 0x4000000)) {
        extent[0] = func_0014C7F0(func_0014C620(entries[index].angleX) * entries[index].sizeY * 1.4f);
        extent[1] = func_0014C7F0(func_0014C640(entries[index].angleZ) * entries[index].sizeX * 1.4f);
        if (extent[0] > extent[1]) {
            entries[index].turn = extent[0];
        } else {
            entries[index].turn = extent[1];
        }
    } else if (flags & 0x10000000) {
        entries[index].turn = func_0014C7F0(func_0014C640(entries[index].angleZ) * entries[index].base);
    } else if (flags & 0x8000000) {
        extent[0] = func_0014C7F0(func_0014C640(entries[index].angleZ) * entries[index].sizeY);
        extent[1] = func_0014C7F0(func_0014C620(entries[index].angleZ) * entries[index].sizeX);
        if (extent[0] > extent[1]) {
            entries[index].turn = extent[0];
        } else {
            entries[index].turn = extent[1];
        }
    }
    entries[index].turn = entries[index].base - func_0014C7F0(entries[index].turn);
}
