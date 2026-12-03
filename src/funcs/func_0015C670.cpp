struct Buffer {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual long __stdcall slot4(void **, unsigned long);
    virtual long __stdcall slot5();
    virtual void slot6();
    virtual void slot7();
    virtual long __stdcall slot8(unsigned long);
    virtual long __stdcall slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual long __stdcall slot25(unsigned long);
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
    virtual void __stdcall slot27(int, int);
};
extern Interface_00265110 *data_00265110;
void __fastcall func_0015C280(char *, const float *, unsigned long);
struct Object_001E1610 {
    virtual void slot0();
    Buffer *voice;
    unsigned long unknown_08, mode, unknown_10;
    char *destination;
    unsigned long count;
    virtual long __stdcall func_0015C600(unsigned long, unsigned long, unsigned long);
    virtual long __stdcall func_0015C670(unsigned long);
};
// Converts one input record into the locked buffer and submits it through the device interface.
long __stdcall Object_001E1610::func_0015C670(unsigned long value)
{
    destination = 0;
    long result = voice->slot4((void **)&destination, 0);
    if (result >= 0) {
        func_0015C280(destination, (const float *)value, mode);
        voice->slot5();
        data_00265110->slot27(6, 0);
        voice->slot9();
        voice->slot8(0);
        result = voice->slot25(1);
    }
    return result;
}
