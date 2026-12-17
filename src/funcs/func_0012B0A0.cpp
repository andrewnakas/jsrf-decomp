// The Direct3D device.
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
    virtual void __stdcall slot81(int stage, int value);
    virtual void __stdcall slot82();
    virtual void __stdcall slot83();
    virtual void __stdcall slot84();
    virtual void __stdcall slot85(int state, int value);
};

// Object 0x1de2.
struct Scene_0012B0A0 {
    char unknown_000[0x1c8];
    int mode;
};

struct Game {
    void *func_000128C0(int id);
};

struct Object_00127E60 {
    void func_00128820();
    void func_00128C00();
    void func_00128DA0();
    void func_0012B0A0();
};

extern Game *data_0022FCE0;
extern Device_00251D6C *data_00251D6C;
extern int data_00251D54;

// Draws by object 0x1de2's mode: 2 runs func_00128C00 and 3 runs func_00128DA0, both between device slot 85 calls
// that switch states 0 and 1 off and back on (resetting the cached value at data_00251D54 to -1 through slot 81
// first); 4 runs func_00128820 alone.
void Object_00127E60::func_0012B0A0()
{
    Scene_0012B0A0 *scene = (Scene_0012B0A0 *)data_0022FCE0->func_000128C0(0x1de2);
    switch (scene->mode) {
    case 2:
        data_00251D6C->slot85(0, 0);
        data_00251D6C->slot85(1, 0);
        func_00128C00();
        if (data_00251D54 != -1) {
            data_00251D54 = -1;
            data_00251D6C->slot81(0, -1);
        }
        data_00251D6C->slot85(0, 1);
        data_00251D6C->slot85(1, 1);
        break;
    case 3:
        data_00251D6C->slot85(0, 0);
        data_00251D6C->slot85(1, 0);
        func_00128DA0();
        if (data_00251D54 != -1) {
            data_00251D54 = -1;
            data_00251D6C->slot81(0, -1);
        }
        data_00251D6C->slot85(0, 1);
        data_00251D6C->slot85(1, 1);
        break;
    case 4:
        func_00128820();
        break;
    }
}
