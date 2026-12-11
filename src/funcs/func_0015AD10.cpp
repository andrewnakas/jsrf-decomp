/* sym: ?func_00157F30@Object_001E1498@@UAGXKK@Z = 0x0015AD10 */
void *__stdcall func_001BA9B0(unsigned long value);
void __fastcall func_0015AC40(void *first, void *second);
void __fastcall func_0015AAC0(void *dst, void *src, unsigned long count);
void __fastcall func_0015AAF0(void *data, unsigned long count);
unsigned long __fastcall func_0015AB50(void *dst, void *src, unsigned long count);
unsigned long __fastcall func_0015ABF0(void *dst, void *src);

struct VertexBuffer {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual unsigned long __stdcall slot3(unsigned long query);
    virtual long __stdcall slot4(void **data, unsigned long flags);
    virtual long __stdcall slot5();
    virtual long __stdcall slot6(void **data, unsigned long flags);
    virtual long __stdcall slot7();
    virtual long __stdcall slot8(unsigned long value);
    virtual long __stdcall slot9();
    virtual void __stdcall slot10();
    virtual void __stdcall slot11();
    virtual void __stdcall slot12();
    virtual void __stdcall slot13();
    virtual void __stdcall slot14();
    virtual long __stdcall slot15(unsigned long count, unsigned long flags);
};

struct ShadowHolder {
    VertexBuffer *buffer;
    void *data_04;
    unsigned long count;
    void *data_0C;
    unsigned long drawn;
};

struct Interface_00265110 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5();
    virtual void __stdcall slot6();
    virtual void __stdcall slot7();
    virtual void __stdcall slot8();
    virtual void *__stdcall slot9(unsigned long index, unsigned long flags);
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
    virtual void __stdcall slot27(unsigned long state, long value);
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
    virtual void __stdcall slot71(unsigned long value);
};

extern Interface_00265110 *data_00265110;

// The base of the classes whose tables are at 0x1E1478, 0x1E1498 and 0x1E14B8 (created by 0x158490).
struct Object_001E1478 {
    virtual long __stdcall func_00157F00(const void *iid, void **object);  // slot 0
    virtual unsigned long __stdcall func_001532F0_2();  // slot 1
    virtual unsigned long __stdcall func_0014D080_5();  // slot 2
    virtual long __stdcall func_00157F10(unsigned long value);  // slot 3
    virtual void __stdcall func_00157F20(unsigned long value);  // slot 4
    virtual void __stdcall func_00157F30(unsigned long first, unsigned long second);  // slot 5
    virtual void __stdcall func_00157F20_1(unsigned long value);  // slot 6
    virtual void __stdcall func_00157F20_2(unsigned long value);  // slot 7

    unsigned long references;
};

// Kind 0 (0x14 bytes): overrides every slot but the AddRef.
struct Object_001E1498 : Object_001E1478 {
    virtual void __stdcall func_00157F30(unsigned long first, unsigned long second);  // slot 5, at 0x15AD10

    unsigned long value_08;
    unsigned long value_0C;
    unsigned long flags;
};

// Slot 5: builds extruded shadow-volume vertices and indices for holder (first) using light (second), then draws.
void __stdcall Object_001E1498::func_00157F30(unsigned long first, unsigned long second)
{
    ShadowHolder *holder = (ShadowHolder *)first;
    VertexBuffer *buffer = holder->buffer;
    void *mat = data_00265110->slot9(7, 0);
    func_0015AC40(mat, func_001BA9B0(second));

    {
        void *locked = 0;
        if (buffer->slot4(&locked, 0) >= 0) {
            func_0015AAC0(locked, holder->data_0C, buffer->slot3(3));
            buffer->slot5();
        }
    }

    func_0015AAF0(holder->data_04, holder->count);

    unsigned long drawn = 0;
    {
        void *indices;
        if (holder->buffer->slot6(&indices, 0) >= 0) {
            drawn = func_0015AB50(indices, holder->data_04, holder->count);
            if (flags & 1)
                drawn += func_0015ABF0((unsigned short *)indices + drawn * 3, indices);
            if (flags & 4)
                drawn += func_0015ABF0((unsigned short *)indices + drawn * 3, (char *)indices + 8);
            holder->buffer->slot7();
        }
    }

    data_00265110->slot27(6, -1);
    data_00265110->slot71(0);
    buffer->slot9();
    buffer->slot8(0);
    buffer->slot15(drawn, 0);
    holder->drawn = drawn;
}
