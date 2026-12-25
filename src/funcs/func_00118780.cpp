struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Interface_002589F4 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4();
    virtual long __stdcall slot5();
    virtual long __stdcall slot6();
    virtual long __stdcall slot7();
    virtual long __stdcall slot8();
    virtual long __stdcall slot9();
    virtual long __stdcall slot10();
    virtual long __stdcall slot11();
    virtual long __stdcall slot12();
    virtual long __stdcall slot13();
    virtual long __stdcall slot14();
    virtual long __stdcall slot15();
    virtual long __stdcall slot16();
    virtual long __stdcall slot17();
    virtual long __stdcall slot18();
    virtual long __stdcall slot19();
    virtual long __stdcall slot20();
    virtual long __stdcall slot21();
    virtual long __stdcall slot22();
    virtual long __stdcall slot23(unsigned int id, unsigned int voice, int value);
};

extern Interface_002589F4 *data_002589F4;

// A bank id as a type of its own (inferred: retail handles the id as a value apart from the round of scratch registers).
struct BankId_00118780 {
    unsigned int value;
};

// A loaded sample bank (0x3c bytes, built by 0x117BA0): its id and sample count.
struct SampleBank_00117BA0 {
    BankId_00118780 id;
    unsigned int count;
};

struct Object_00118CB0 {
    char unknown_0000[0x3f18];
    unsigned int count;
    SampleBank_00117BA0 *banks[1];
};

// Passes `value` to slot 23 of data_002589F4 for every sample voice of every bank the sound object (object 4)
// has loaded; 0 when there is no sound object, else 1.
int func_00118780(int value)
{
    Object_00118CB0 *sound = (Object_00118CB0 *)data_0022FCE0->func_000128C0(4);
    if (!sound) {
        return 0;
    }
    for (unsigned int i = 0; i < sound->count; i++) {
        // Retail loads the slot again for the id (0x1187C2) after the loop test has read it (0x1187B7, 0x1187D5).
        SampleBank_00117BA0 *&bank = sound->banks[i];
        for (unsigned int j = 0; j < sound->banks[i]->count; j++) {
            BankId_00118780 id = bank->id;
            data_002589F4->slot23(id.value, j, value);
        }
    }
    return 1;
}
