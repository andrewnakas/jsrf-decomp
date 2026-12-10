/* cflags: /Oy- */
/* sym: ?func_00157F30@Object_001E14B8@@UAGXKK@Z = 0x0015B240 */
struct Interface {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4();
    virtual long __stdcall slot5(unsigned long reg, const void *data, unsigned long count);
    virtual void __stdcall slot6();
    virtual void __stdcall slot7();
    virtual long __stdcall slot8(unsigned long value);
    virtual void __stdcall slot9();
    virtual void __stdcall slot10();
    virtual void __stdcall slot11();
    virtual long __stdcall slot12();
    virtual void __stdcall slot13();
    virtual void __stdcall slot14();
    virtual void __stdcall slot15();
    virtual void __stdcall slot16();
    virtual void __stdcall slot17();
    virtual void __stdcall slot18();
    virtual void __stdcall slot19();
    virtual void __stdcall slot20();
    virtual void __stdcall slot21();
    virtual long __stdcall slot22();
};

struct ShaderConst {
    float value_00;
    float value_04;
};

struct Holder {
    Interface *object;
    unsigned long flags;
    unsigned long value_08;
};

extern Interface *data_0026514C;
extern ShaderConst data_0022EA00;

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
};

// The class whose table is at 0x1E14B8 (created by 0x158490).
struct Object_001E14B8 : Object_001E1478 {
    virtual void __stdcall func_00157F30(unsigned long first, unsigned long second);  // slot 5, at 0x15B240
};

// Slot 5: binds the vertex shader in data_0026514C, uploads shader constants, renders the holder's object, and unbinds.
void __stdcall Object_001E14B8::func_00157F30(unsigned long first, unsigned long second)
{
    if (data_0026514C->slot3() < 0)
        return;

    data_0026514C->slot5(0, 0, 1);
    data_0026514C->slot5(4, 0, 0x50);
    data_0022EA00.value_04 = *(float *)&second;
    data_0026514C->slot5(5, &data_0022EA00, 1);

    Holder *holder = (Holder *)first;
    Interface *object = holder->object;
    holder->value_08 = second;
    if (holder->flags & 1) {
        object->slot8(0);
        object->slot22();
    } else {
        object->slot8(0);
        object->slot12();
    }
    data_0026514C->slot4();
}
