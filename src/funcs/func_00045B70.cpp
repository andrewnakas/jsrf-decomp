struct Vector3 {
    float x;
    float y;
    float z;
};

struct Device_00251D6C {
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
    virtual void __stdcall slot25();
    virtual void __stdcall slot26();
    virtual void __stdcall slot27();
    virtual void __stdcall slot28(int first, int second);
    virtual void __stdcall slot29();
    virtual void __stdcall slot30();
    virtual void __stdcall slot31();
    virtual void __stdcall slot32();
    virtual void __stdcall slot33();
    virtual void __stdcall slot34();
    virtual void __stdcall slot35();
    virtual void __stdcall slot36();
    virtual void __stdcall slot37(float *out, float *in, float depth);
    virtual void __stdcall slot38();
    virtual void __stdcall slot39();
    virtual void __stdcall slot40();
    virtual void __stdcall slot41();
    virtual void __stdcall slot42();
    virtual void __stdcall slot43();
    virtual void __stdcall slot44();
    virtual void __stdcall slot45();
    virtual void __stdcall slot46();
    virtual void __stdcall slot47();
    virtual void __stdcall slot48();
    virtual void __stdcall slot49();
    virtual void __stdcall slot50();
    virtual void __stdcall slot51();
    virtual void __stdcall slot52();
    virtual void __stdcall slot53();
    virtual void __stdcall slot54();
    virtual void __stdcall slot55();
    virtual void __stdcall slot56();
    virtual void __stdcall slot57();
    virtual void __stdcall slot58();
    virtual void __stdcall slot59();
    virtual void __stdcall slot60();
    virtual void __stdcall slot61();
    virtual void __stdcall slot62();
    virtual void __stdcall slot63();
    virtual void __stdcall slot64();
    virtual void __stdcall slot65();
    virtual void __stdcall slot66();
    virtual void __stdcall slot67();
    virtual void __stdcall slot68();
    virtual void __stdcall slot69();
    virtual void __stdcall slot70();
    virtual void __stdcall slot71(int value);
    virtual void __stdcall slot72();
    virtual void __stdcall slot73();
    virtual void __stdcall slot74(int first, int second);
    virtual void __stdcall slot75();
    virtual void __stdcall slot76();
    virtual void __stdcall slot77();
    virtual void __stdcall slot78();
    virtual void __stdcall slot79();
    virtual void __stdcall slot80();
    virtual void __stdcall slot81(int first, int second);
};

extern Device_00251D6C *data_00251D6C;

struct Object_0006E130 {
    int func_0006E130(int id);
};

extern Object_0006E130 data_00252790;
extern int data_00251D54;

// One glow of the effect (0x1c bytes): screen offset scale, colours and sizes at the near and far ends.
struct Colour_00045B70 {
    unsigned int blue : 8;
    unsigned int green : 8;
    unsigned int red : 8;
    unsigned int alpha : 8;
};

struct Record_00044940 {
    int unknown_00;
    float offset;
    Colour_00045B70 nearColour;
    Colour_00045B70 farColour;
    float nearSize;
    float farSize;
    int unknown_18;
};

extern Record_00044940 data_001F9148[];

struct Buffer_00045B70 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5();
    virtual int __stdcall slot6(void *entries, int count, int size);
    virtual void __stdcall slot7();
    virtual void __stdcall slot8();
    virtual void __stdcall slot9();
    virtual void __stdcall slot10(int value);
};

#define SET_STAGE(cache, stage, value) \
    if (cache != (value)) { \
        cache = (value); \
        data_00251D6C->slot81(stage, (value)); \
    }

// The class whose table is at 0x1CA788 (Node child, destructor 0x44AE0).
struct Object_00044AE0 {
    char unknown_000[0x7c];
    Buffer_00045B70 *buffer;
    char unknown_080[0x30];
    float scaleX;
    float scaleY;
    char unknown_0b8[0xc];
    float distance;
    float farEnd;
    char unknown_0cc[0x10];
    Record_00044940 *glows;
    char unknown_0e0[8];
    int texture;
    char unknown_0ec[0x4c];
    void *entries;

    void func_00045040(int index, Vector3 *position, int a, float size, int b);
    void func_00045B70();
};

// A colour channel between its near and far value.
inline int mixChannel(int nearValue, int farValue, float blend)
{
    float nearPart = nearValue * (1.0f - blend);
    float farPart = farValue * blend;
    return (int)(nearPart + farPart);
}

// Draws the three glows (copied from 0x1F9148): each at its offset from the screen centre (320, 240) projected to
// depth 10, coloured and sized between its near and far values by (1 - distance) / (1 - farEnd), at most 1.
void Object_00044AE0::func_00045B70()
{
    for (int k = 0; k < 3; k++) {
        glows[k] = data_001F9148[k];
    }
    SET_STAGE(data_00251D54, 0, data_00252790.func_0006E130(texture));
    for (int i = 0; i < 3; i++) {
        float screen[2];
        Vector3 position;
        screen[0] = glows[i].offset * scaleX + 320.0f;
        screen[1] = glows[i].offset * scaleY + 240.0f;
        data_00251D6C->slot37(&position.x, screen, 10.0f);
        float blend = (1.0f - distance) / (1.0f - farEnd);
        if (blend > 1.0f) {
            blend = 1.0f;
        }
        float size = glows[i].nearSize * (1.0f - blend) + (glows[i].farSize * blend);
        unsigned int colour = (((mixChannel(glows[i].nearColour.alpha, glows[i].farColour.alpha, blend) << 8 |
                                  mixChannel(glows[i].nearColour.red, glows[i].farColour.red, blend)) << 8 |
                                 mixChannel(glows[i].nearColour.green, glows[i].farColour.green, blend)) << 8) |
                              mixChannel(glows[i].nearColour.blue, glows[i].farColour.blue, blend);
        func_00045040(0, &position, colour, size, 0);
        buffer->slot3();
        buffer->slot6(entries, 1, 0x20);
        buffer->slot4();
        buffer->slot10(1);
    }
}
