int func_00145CCB(char *buffer, const char *format, ...);
void func_000243B0(void *address);

// The language setting (data_001FC724).
struct Object_00043700 {
    int func_00043700();
};

extern Object_00043700 data_001FC724;

struct Pack_0002E350;
struct Pack_0002E630;
struct Pack_0002E800;
struct File_0002EC50;

// Object 7.
struct Object_000265A0 {
    char unknown_0000[0x1834];
    void *list;
    void *model;
    void *wall;
    void *keyboard1;
    void *keyboard2;
    void *font;
    int loaded;
    int step;
    void *listData;
    void *modelData;
    void *wallData;
    void *keyboardData;
    void *fontData;
    void *textures;
    void *motion;
    void *camera;

    int func_00025400();
    int func_00025DD0(const char *path, void **data);
    void func_0002E2F0(void *data);
    void func_0002E1C0(Pack_0002E350 *data);
    void func_0002E460(void *data);
    void func_0002E350(Pack_0002E350 *data);
    void func_0002E5D0(void *data);
    void func_0002E4C0(Pack_0002E350 *data);
    void func_0002E740(void *data);
    void func_0002E7A0(void *data);
    void func_0002E630(Pack_0002E630 *data);
    void func_0002E970(void *data);
    void func_0002E800(Pack_0002E800 *data);
    void func_0002E9D0(void *data);
    void func_0002EBE0(void *data);
    void func_0002EC50(File_0002EC50 *data);
    int func_0002ED30();
};

// Loads the files of A:\Media\Mark a step at a time (+0x1850): the mark list (by language), the
// model, the wall, two keyboards, the font, the textures (by language; freed once used), the motion and the camera,
// each read with func_00025DD0, waited for with func_00025400 and handed to its handler. Returns 1 and sets +0x184c
// once everything is in, 0 while a step is still pending.
int Object_000265A0::func_0002ED30()
{
    char path[0x100];
    switch (step) {
    case 0:
        switch (data_001FC724.func_00043700()) {
        case 0:
            func_00145CCB(path, "A:\\Media\\Mark\\List_jpn.bin");
            break;
        case 1:
            func_00145CCB(path, "A:\\Media\\Mark\\List_eng.bin");
            break;
        case 2:
            func_00145CCB(path, "A:\\Media\\Mark\\List_frn.bin");
            break;
        case 3:
            func_00145CCB(path, "A:\\Media\\Mark\\List_ger.bin");
            break;
        case 4:
            func_00145CCB(path, "A:\\Media\\Mark\\List_spa.bin");
            break;
        }
        if (!func_00025DD0(path, &list))
            break;
        step = 1;
    case 1:
        if (!func_00025400())
            break;
        func_0002E2F0(list);
        step = 2;
    case 2:
        switch (data_001FC724.func_00043700()) {
        case 0:
            func_00145CCB(path, "A:\\Media\\Mark\\List_jpn.dat");
            break;
        case 1:
            func_00145CCB(path, "A:\\Media\\Mark\\List_eng.dat");
            break;
        case 2:
            func_00145CCB(path, "A:\\Media\\Mark\\List_frn.dat");
            break;
        case 3:
            func_00145CCB(path, "A:\\Media\\Mark\\List_ger.dat");
            break;
        case 4:
            func_00145CCB(path, "A:\\Media\\Mark\\List_spa.dat");
            break;
        }
        if (!func_00025DD0(path, &listData))
            break;
        step = 3;
    case 3:
        if (!func_00025400())
            break;
        func_0002E1C0((Pack_0002E350 *)listData);
        step = 4;
    case 4:
        func_00145CCB(path, "A:\\Media\\Mark\\model.bin");
        if (!func_00025DD0(path, &model))
            break;
        step = 5;
    case 5:
        if (!func_00025400())
            break;
        func_0002E460(model);
        step = 6;
    case 6:
        func_00145CCB(path, "A:\\Media\\Mark\\model.dat");
        if (!func_00025DD0(path, &modelData))
            break;
        step = 7;
    case 7:
        if (!func_00025400())
            break;
        func_0002E350((Pack_0002E350 *)modelData);
        step = 8;
    case 8:
        func_00145CCB(path, "A:\\Media\\Mark\\Wall.bin");
        if (!func_00025DD0(path, &wall))
            break;
        step = 9;
    case 9:
        if (!func_00025400())
            break;
        func_0002E5D0(wall);
        step = 10;
    case 10:
        func_00145CCB(path, "A:\\Media\\Mark\\Wall.dat");
        if (!func_00025DD0(path, &wallData))
            break;
        step = 11;
    case 11:
        if (!func_00025400())
            break;
        func_0002E4C0((Pack_0002E350 *)wallData);
        step = 12;
    case 12:
        func_00145CCB(path, "A:\\Media\\Mark\\keyboard1.bin");
        if (!func_00025DD0(path, &keyboard1))
            break;
        step = 13;
    case 13:
        if (!func_00025400())
            break;
        func_0002E740(keyboard1);
        step = 14;
    case 14:
        func_00145CCB(path, "A:\\Media\\Mark\\keyboard2.bin");
        if (!func_00025DD0(path, &keyboard2))
            break;
        step = 15;
    case 15:
        if (!func_00025400())
            break;
        func_0002E7A0(keyboard2);
        step = 16;
    case 16:
        func_00145CCB(path, "A:\\Media\\Mark\\keyboard1.dat");
        if (!func_00025DD0(path, &keyboardData))
            break;
        step = 17;
    case 17:
        if (!func_00025400())
            break;
        func_0002E630((Pack_0002E630 *)keyboardData);
        step = 18;
    case 18:
        func_00145CCB(path, "A:\\Media\\Mark\\font1.bin");
        if (!func_00025DD0(path, &font))
            break;
        step = 19;
    case 19:
        if (!func_00025400())
            break;
        func_0002E970(font);
        step = 20;
    case 20:
        func_00145CCB(path, "A:\\Media\\Mark\\font1.dat");
        if (!func_00025DD0(path, &fontData))
            break;
        step = 21;
    case 21:
        if (!func_00025400())
            break;
        func_0002E800((Pack_0002E800 *)fontData);
        step = 22;
    case 22:
        switch (data_001FC724.func_00043700()) {
        case 0:
            func_00145CCB(path, "A:\\Media\\Mark\\tex_jpn.dat");
            break;
        case 1:
            func_00145CCB(path, "A:\\Media\\Mark\\tex_eng.dat");
            break;
        case 2:
            func_00145CCB(path, "A:\\Media\\Mark\\tex_frn.dat");
            break;
        case 3:
            func_00145CCB(path, "A:\\Media\\Mark\\tex_ger.dat");
            break;
        case 4:
            func_00145CCB(path, "A:\\Media\\Mark\\tex_spa.dat");
            break;
        }
        if (!func_00025DD0(path, &textures))
            break;
        step = 23;
    case 23:
        if (!func_00025400())
            break;
        func_0002E9D0(textures);
        if (textures) {
            func_000243B0(textures);
            textures = 0;
        }
        step = 24;
    case 24:
        func_00145CCB(path, "A:\\Media\\Mark\\motion.dat");
        if (!func_00025DD0(path, &motion))
            break;
        step = 25;
    case 25:
        if (!func_00025400())
            break;
        func_0002EBE0(motion);
        step = 26;
    case 26:
        func_00145CCB(path, "A:\\Media\\Mark\\camera.dat");
        if (!func_00025DD0(path, &camera))
            break;
        step = 27;
    case 27:
        if (!func_00025400())
            break;
        func_0002EC50((File_0002EC50 *)camera);
        step = 28;
    case 28:
        loaded = 1;
        return 1;
    }
    return 0;
}
