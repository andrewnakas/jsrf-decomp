struct Device_00251D6C {
    virtual void __stdcall slot00();
    virtual void __stdcall slot01();
    virtual void __stdcall slot02();
    virtual void __stdcall slot03();
    virtual void __stdcall slot04();
    virtual void __stdcall slot05();
    virtual void __stdcall slot06();
    virtual void __stdcall slot07();
    virtual void __stdcall slot08();
    virtual void __stdcall slot09();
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
    virtual long __stdcall slot55(unsigned int fvf, void *code, int flags, void **out);
    virtual long __stdcall slot56(void *code, int flags, void **out);
};

extern Device_00251D6C *data_00251D6C;

extern int data_0020C39C[4];
extern unsigned int data_0020C3AC[2];
extern unsigned int data_0020C3BC[4];
extern unsigned int data_0020C3CC[4];
extern void *data_0020C3DC[9];
extern void *data_0020C400[2][9];
extern void *data_0020C448[4];
extern void *data_0020C458[4];
extern void *data_0020C468[4];
extern void *data_0020C478[4][9];
extern void *data_0020C508[4][9];
extern void *data_0020C598[4][9];

extern int data_00201B00;
extern int data_0020B7E0;
extern int data_0020B8F8;
extern int data_0020B9F0;
extern int data_0020BAE8;
extern int data_0020BBE0;
extern int data_0020BCD8;
extern int data_0020BDD0;
extern int data_0020BEC8;
extern int data_0020BFC0;
extern int data_0020C0B8;
extern int data_0020C1B0;
extern int data_0020C2A8;

struct Context_00251D7C {
    char unknown_000[0x2d8];
    void *shaders_2d8[4][9];
    void *shaders_368[4];
    void *shaders_378[2][9];
    void *shaders_3c0[4][9];
    void *shaders_450[4];
    void *shaders_460[4][9];
    void *shaders_4f0[4];
    void *shaders_500[4];
    char unknown_510[0x10];
    void *shaders_520[9];
    void *shader_544;
    void *shader_548;
    void *shader_54c;
    void *shader_550;
    void *shader_554;
    void *shader_558;
    void *shader_55c;
    void *shader_560;
    void *shader_564;
    void *shader_568;
    void *shader_56c;
    void *shader_570;
    void *shader_574;

    void func_000696B0();
};

// Creates all vertex shaders (device slot 55) and pixel shaders (device slot 56) into Context_00251D7C's shader tables.
void Context_00251D7C::func_000696B0()
{
    for (unsigned int i = 0; i < 4; i++) {
        for (unsigned int j = 0; j < 9; j++) {
            data_00251D6C->slot55(data_0020C39C[i], data_0020C598[i][j], 1, &shaders_2d8[i][j]);
            data_00251D6C->slot55(data_0020C3BC[i], data_0020C508[i][j], 1, &shaders_3c0[i][j]);
            data_00251D6C->slot55(data_0020C3CC[i], data_0020C478[i][j], 1, &shaders_460[i][j]);
        }
        data_00251D6C->slot55(data_0020C39C[i], data_0020C468[i], 1, &shaders_368[i]);
        data_00251D6C->slot55(data_0020C3BC[i], data_0020C458[i], 1, &shaders_450[i]);
        data_00251D6C->slot55(data_0020C3CC[i], data_0020C458[i], 1, &shaders_4f0[i]);
        data_00251D6C->slot55(0x1116, data_0020C448[i], 1, &shaders_500[i]);
    }
    for (unsigned int k = 0; k < 2; k++) {
        for (unsigned int j = 0; j < 9; j++) {
            data_00251D6C->slot55(data_0020C3AC[k], data_0020C400[k][j], 1, &shaders_378[k][j]);
        }
    }
    for (unsigned int m = 0; m < 9; m++) {
        data_00251D6C->slot55(0x112, data_0020C3DC[m], 1, &shaders_520[m]);
    }
    data_00251D6C->slot55(0x1206, &data_00201B00, 1, &shader_544);
    data_00251D6C->slot55(0x112, &data_0020B7E0, 1, &shader_548);
    data_00251D6C->slot56(&data_0020B8F8, 1, &shader_54c);
    data_00251D6C->slot56(&data_0020B9F0, 1, &shader_550);
    data_00251D6C->slot56(&data_0020BAE8, 1, &shader_554);
    data_00251D6C->slot56(&data_0020BBE0, 1, &shader_558);
    data_00251D6C->slot56(&data_0020BCD8, 1, &shader_55c);
    data_00251D6C->slot56(&data_0020BDD0, 1, &shader_560);
    data_00251D6C->slot56(&data_0020BEC8, 1, &shader_564);
    data_00251D6C->slot56(&data_0020BFC0, 1, &shader_568);
    data_00251D6C->slot56(&data_0020C0B8, 1, &shader_56c);
    data_00251D6C->slot56(&data_0020C1B0, 1, &shader_570);
    data_00251D6C->slot56(&data_0020C2A8, 1, &shader_574);
}
