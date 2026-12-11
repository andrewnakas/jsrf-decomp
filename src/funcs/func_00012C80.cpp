/* const: 0x200000 */

void __fastcall func_001BA9C0();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAA50();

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
    virtual void __stdcall slot25(int value);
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
    virtual void __stdcall slot68(int value);
    virtual void __stdcall slot69();
    virtual void __stdcall slot70();
    virtual void __stdcall slot71(int value);
    virtual void __stdcall slot72();
    virtual void __stdcall slot73(int value);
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
    virtual void __stdcall slot85();
    virtual void __stdcall slot86();
    virtual void __stdcall slot87();
    virtual void __stdcall slot88();
    virtual void __stdcall slot89();
    virtual void __stdcall slot90();
    virtual void __stdcall slot91();
    virtual void __stdcall slot92();
    virtual void __stdcall slot93();
    virtual void __stdcall slot94(int value);
    virtual void __stdcall slot95(int first, int second, int third);
    virtual void __stdcall slot96(void *surface);
    virtual int __stdcall slot97(int value);
    virtual void __stdcall slot98(void *rect);
    virtual void __stdcall slot99();
    virtual int __stdcall slot100();
};

extern Device_00251D6C *data_00251D6C;
extern int data_00251D80;
extern int data_001FA1D0;
extern int data_001FA1CC;
extern int data_00251D54;
extern int data_00251D58;

struct Target_00012C80 {
    char unknown_00[0x40];
    void *surface_40;
    int unknown_44;
    void *surface_48;
    int unknown_4c;
};

extern Target_00012C80 *data_001F9640;

struct Pass_00012C80 {
    unsigned int mask;
    int argument;
    int sortedArgument;
};

extern Pass_00012C80 data_001EB880[14];

struct Camera_00012C80 {
    char unknown_00[0xc];
    unsigned int maskBits;
    char unknown_10[8];
    float offset[3];
};

struct Node {
    void func_000110A0(unsigned int include, int argument, int sortedArgument, unsigned int required, unsigned int maskBits,
                       unsigned int exclude, unsigned int twice);
    void func_000112D0(unsigned int include, int argument, int sortedArgument, unsigned int required, unsigned int maskBits,
                       unsigned int exclude, unsigned int twice);
    void func_00011500(unsigned int include, int argument, int sortedArgument, unsigned int required, unsigned int maskBits,
                       unsigned int exclude, unsigned int twice);
    void func_00011730(unsigned int include, int argument, int sortedArgument, unsigned int required, unsigned int maskBits,
                       unsigned int exclude, unsigned int twice);
    void func_00011960(unsigned int include, int argument, int sortedArgument, unsigned int required, unsigned int maskBits,
                       unsigned int exclude, unsigned int twice);
};

struct Game;
extern Game *data_0022FCE0;

struct Game {
    virtual ~Game();

    char unknown_0004[0x18];
    int unknown_001c;
    char unknown_0020[0x20];
    int unknown_0040;
    int unknown_0044;
    int unknown_0048;
    int unknown_004c;
    char unknown_0050[0x28];
    int unknown_0078;
    char unknown_007c[0x24];
    int unknown_00a0;
    char unknown_00a4[0x7f00];
    Node *scene;
    int unknown_7fa8;
    int unknown_7fac;
    int *unknown_7fb0;
    char unknown_7fb4[0x838];
    Camera_00012C80 *camera;

    __forceinline void drawScene(unsigned int include, int argument, int sortedArgument, unsigned int required,
                                 unsigned int maskBits, unsigned int exclude, unsigned int twice)
    {
        if (scene) {
            if (unknown_0040)
                scene->func_00011500(include, argument, sortedArgument, required, maskBits, exclude, twice);
            else if (unknown_0044)
                scene->func_000112D0(include, argument, sortedArgument, required, maskBits, exclude, twice);
            else if (unknown_0048)
                scene->func_00011730(include, argument, sortedArgument, required, maskBits, exclude, twice);
            else if (unknown_004c)
                scene->func_00011960(include, argument, sortedArgument, required, maskBits, exclude, twice);
            else
                scene->func_000110A0(include, argument, sortedArgument, required, maskBits, exclude, twice);
        }
    }

    void func_000125E0(unsigned int include, int argument, int sortedArgument, unsigned int required,
                       unsigned int maskBits, int masked, int both);
    void func_00012C80(unsigned int required, int split);
};


// Runs the 14 render passes in data_001EB880: configures cached device states, handles stencil/shadow
// target passes (mask & 0xc000) via data_001F9640 and func_000125E0, and draws normal passes through
// the active scene traversal function (optionally in two offset halves when `split` is non-zero).
void Game::func_00012C80(unsigned int required, int split)
{
    unknown_7fac = 0;
    unknown_7fb0 = &data_0022FCE0->unknown_7fac;

    for (unsigned int i = 0; i < 14; i++) {
        if (data_00251D80 != 0) {
            data_00251D80 = 0;
            data_00251D6C->slot68(0);
        }
        if (data_001EB880[i].mask & 0x3bb8) {
            if (data_001FA1D0 != 1) {
                data_001FA1D0 = 1;
                data_00251D6C->slot73(1);
            }
        } else {
            if (data_001FA1D0 != 0) {
                data_001FA1D0 = 0;
                data_00251D6C->slot73(0);
            }
        }

        if (data_001EB880[i].mask & 0xc000) {
            int enabled = 1;
            if (data_0022FCE0->unknown_00a0 == 0) {
                if (!unknown_001c)
                    enabled = 0;
            } else {
                if (!unknown_0078)
                    enabled = 0;
            }
            if (enabled) {
                if (data_001FA1CC != 0) {
                    data_001FA1CC = 0;
                    data_00251D6C->slot71(0);
                }
                if (data_001F9640 == 0)
                    continue;
                if (data_001EB880[i].mask & 0x4000) {
                    data_00251D6C->slot96(data_001F9640->surface_40);
                } else {
                    data_00251D6C->slot96(data_001F9640->surface_48);
                }
                if (data_00251D6C->slot97(1) < 0)
                    continue;
                data_00251D6C->slot99();
                if (split) {
                    func_000125E0(data_001EB880[i].mask, data_001EB880[i].argument, -1, required,
                                  camera->maskBits, 1, 0);
                    func_001BA9C0();
                    func_001BAAA0(camera->offset);
                    func_000125E0(data_001EB880[i].mask, data_001EB880[i].argument, -1, required,
                                  camera->maskBits, 1, 1);
                    func_001BAA50();
                } else {
                    func_000125E0(data_001EB880[i].mask, data_001EB880[i].argument, -1, required,
                                  camera->maskBits, 0, 0);
                }
                if (data_00251D6C->slot100() < 0)
                    continue;
                if (split) {
                    func_000125E0(data_001EB880[i].mask, data_001EB880[i].sortedArgument, -1, required,
                                  camera->maskBits, 1, 0);
                    func_001BA9C0();
                    func_001BAAA0(camera->offset);
                    func_000125E0(data_001EB880[i].mask, data_001EB880[i].sortedArgument, -1, required,
                                  camera->maskBits, 1, 1);
                    func_001BAA50();
                } else {
                    func_000125E0(data_001EB880[i].mask, data_001EB880[i].sortedArgument, -1, required,
                                  camera->maskBits, 0, 0);
                }
                if (data_00251D54 != -1) {
                    data_00251D54 = -1;
                    data_00251D6C->slot81(0, -1);
                }
                if (data_00251D58 != -1) {
                    data_00251D58 = -1;
                    data_00251D6C->slot81(1, -1);
                }
                if (data_001EB880[i].mask & 0x4000) {
                    if (data_001F9640->surface_40 == data_001F9640->surface_48 &&
                        data_001F9640->unknown_44 == data_001F9640->unknown_4c) {
                        int rect[4];
                        rect[0] = -1;
                        rect[2] = -1;
                        rect[1] = -1;
                        rect[3] = -1;
                        data_00251D6C->slot98(rect);
                        data_00251D6C->slot94(1);
                        data_00251D6C->slot95(0, 0x207, 1);
                    } else {
                        data_00251D6C->slot98(0);
                        data_00251D6C->slot25(2);
                    }
                } else {
                    data_00251D6C->slot98(0);
                    data_00251D6C->slot94(0);
                    data_00251D6C->slot95(0x1e00, 0x200, 1);
                }
            }
        } else {
            if (data_001FA1CC != 1) {
                data_001FA1CC = 1;
                data_00251D6C->slot71(1);
            }
            if (data_001FA1D0 != 1) {
                data_001FA1D0 = 1;
                data_00251D6C->slot73(1);
            }
            if (split) {
                drawScene(data_001EB880[i].mask, data_001EB880[i].argument, data_001EB880[i].sortedArgument,
                          required, camera->maskBits, 0, 0);
                func_001BA9C0();
                func_001BAAA0(camera->offset);
                drawScene(data_001EB880[i].mask, data_001EB880[i].argument, data_001EB880[i].sortedArgument,
                          required, camera->maskBits, 0x200000, 0);
                func_001BAA50();
            } else {
                func_000125E0(data_001EB880[i].mask, data_001EB880[i].argument, data_001EB880[i].sortedArgument,
                              required, camera->maskBits, 0, 0);
            }
        }
    }
}
