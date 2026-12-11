// The Direct3D device wrapper (table 0x1E0F00); data_002650D8 points at the one in use. Slot 81 sets a stage's
// texture.
struct Object_001E0F00 {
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
    virtual void __stdcall slot28();
    virtual void __stdcall slot29();
    virtual void __stdcall slot30();
    virtual void __stdcall slot31();
    virtual void __stdcall slot32();
    virtual void __stdcall slot33();
    virtual void __stdcall slot34();
    virtual void __stdcall slot35();
    virtual void __stdcall slot36();
    virtual void __stdcall slot37();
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
    virtual void __stdcall slot71();
    virtual void __stdcall slot72();
    virtual void __stdcall slot73();
    virtual void __stdcall slot74();
    virtual void __stdcall slot75();
    virtual void __stdcall slot76();
    virtual void __stdcall slot77();
    virtual void __stdcall slot78();
    virtual void __stdcall slot79();
    virtual void __stdcall slot80();
    virtual long __stdcall slot81(unsigned long stage, void *texture);
};

extern Object_001E0F00 *data_002650D8;

// The graphics library's immediate-mode calls: the vertex format (0x190490), begin (0x1996A0), a vertex register with
// two (0x199600) or four (0x199640) floats (register -1, the position, ends the vertex), end (0x1996E0).
void __stdcall func_00190490(unsigned long value);
void __stdcall func_001996A0(int kind);
void __stdcall func_00199600(int index, float first, float second);
void __stdcall func_00199640(int index, float first, float second, float third, float fourth);
void __stdcall func_001996E0();

// One character of a font's texture (from the space on): its top-left texture coordinates and its width.
struct Glyph {
    float u;
    float v;
    float width;
    float unknown_0c;
};

// The debug font (table 0x1E1248, 9 slots): its colour as four floats, the character table and the texture, and the
// scale (level / 16).
struct Object_001E1248 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall func_00151840(unsigned long x, unsigned long y, const char *text);  // slot 4

    float color[4];
    Glyph *glyphs;
    void *texture;
    float scale;
};

// Slot 4: draws `text` at (x, y) as one quad per character (16 texels high, scaled by the font's scale), in the font's
// colour.
void __stdcall Object_001E1248::func_00151840(unsigned long x, unsigned long y, const char *text)
{
    data_002650D8->slot81(0, texture);
    func_00190490(0x1c4);
    func_001996A0(8);
    func_00199640(3, color[0], color[1], color[2], color[3]);
    func_00199640(4, 0.0f, 0.0f, 0.0f, 0.0f);
    float left = (float)(long)x;
    float top = (float)(long)y;
    float bottom = scale * 16.0f + top;
    while (*text) {
        const Glyph *glyph = &glyphs[*text - 0x20];
        float u0 = glyph->u;
        float v0 = glyph->v;
        float right = glyph->width * scale + left;
        text++;
        float u1 = glyph->width * (1.0f / 127.0f) + u0;
        float v1 = v0 + 16.0f / 127.0f;
        func_00199600(9, u0, v0);
        func_00199640(-1, left, top, 0.01f, 100.0f);
        func_00199600(9, u1, v0);
        func_00199640(-1, right, top, 0.01f, 100.0f);
        func_00199600(9, u1, v1);
        func_00199640(-1, right, bottom, 0.01f, 100.0f);
        func_00199600(9, u0, v1);
        func_00199640(-1, left, bottom, 0.01f, 100.0f);
        left = right;
    }
    func_001996E0();
}
