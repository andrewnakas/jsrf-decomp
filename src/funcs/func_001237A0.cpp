struct Matrix_001BA950 {
    float m[4][4];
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
    virtual void __stdcall slot28();
    virtual void __stdcall slot29();
    virtual void __stdcall slot30();
    virtual void __stdcall slot31(unsigned int value, float first, float second);
    virtual void __stdcall slot32();
    virtual void __stdcall slot33(float value);
};

struct Game {
    void *func_000128C0(int id);
};

// The colours a model draws with.
struct Settings_00123460 {
    int kind;
    int first;
    int second;
};

struct Model_00133370 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(int first, int second);

    char unknown_04[0xc];
    int mode;
    char unknown_14[0x10];
    unsigned int flags;
    char unknown_28[0x30];
    float value_58;
    char unknown_5c[4];
    Settings_00123460 *settings;

    void func_00047F40(int value);
};

struct Cell_001209E0 {
    int id;
    char unknown_04[0x2c];
};

// The pose the cells are drawn in.
struct Pose_001209E0 {
    int tilt;
    int turn;
    int angle;
    int kind;
};

struct Object_00120420 {
    char unknown_0000[0x1c8];
    int state;
    int screen;
    char unknown_01d0[0xc];
    int layout;
    char unknown_01e0[0x2bc];
    int colours_49c[80];
    int colours_5dc[80];
    char unknown_071c[0x688];
    int chosen;
    Cell_001209E0 cells[15];
    Pose_001209E0 pose;
    char unknown_1088[0x50];
    int marker;
    char unknown_10dc[0x2c];
    int preview;
    char unknown_110c[0x8];
    int value_1114;
    unsigned char flash;
    char unknown_1119[5];
    unsigned short colour;
    char unknown_1120[0xbb0];
    Model_00133370 *pieces[0x1f2];
    Model_00133370 *models[0x40];

    int func_00123410();
    void func_00123460(Cell_001209E0 *cell, Pose_001209E0 *pose);
    void func_001237A0();
};

extern Game *data_0022FCE0;
extern Device_00251D6C *data_00251D6C;
extern unsigned int data_0022674C;
extern int data_00258F6C;
extern unsigned char data_00258F68;
extern float data_00251F18;
extern int data_00226738[];
extern unsigned int data_002266F8[];

void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_001BA950(Matrix_001BA950 *matrix);
void __fastcall func_001BA8F0(Matrix_001BA950 *matrix);
void __fastcall func_001BB380(int angle);
void func_001BB230(float x, float y, float z);

// Draws the 15 cells of the piece set (func_00123460 with the pose at +0x1078, turned by the angle at +0x1080) and
// the cursor: the pulse at data_0022674C runs between 0x60 and 0xff by 8 and the blink counter data_00258F68 by 1
// to 63. In state 3, while the blink is on, the screen at +0x1cc chooses the marked cell (+0x1108 on screen 8, the
// chosen piece +0xda4 on screens 9 to 12, 14 and 15, else none) and the marker model (0x3f on screens 9 and 14, else
// 0x3e); without a piece +0x10d8 gets the screen's default. data_00251F18 above 0.2 or a cell out of 0..99 drops the
// mark except on screen 8. The marked cell may be empty; it flashes once (+0x1118, while +0x1114 is set) with the
// colour pair of +0x111e and the model func_00123410 picks, and the marker is drawn at its place in the pulse colour.
void Object_00120420::func_001237A0()
{
    Matrix_001BA950 matrix;
    Settings_00123460 settings = {2, 0, 0};
    data_0022FCE0->func_000128C0(0x1de6);
    if (data_00258F6C == 0) {
        data_0022674C -= 8;
        if (data_0022674C <= 0x60) {
            data_00258F6C = 1;
        }
    } else {
        data_0022674C += 8;
        if (data_0022674C >= 0xff) {
            data_00258F6C = 0;
        }
    }
    data_00258F68 = (data_00258F68 + 1) & 0x3f;
    int mark = -1;
    marker = -1;
    int model = 0x3e;
    if (state == 3 && data_00258F68 < 0x30) {
        switch (screen) {
        case 8:
            mark = preview;
            model = 0x3e;
            break;
        case 9:
        case 14:
            mark = chosen;
            model = 0x3f;
            if (mark < 0) {
                marker = 0x5c;
            }
            break;
        case 10:
        case 11:
        case 12:
        case 15:
            mark = chosen;
            model = 0x3e;
            if (mark < 0) {
                marker = data_00226738[layout];
            }
            break;
        case 13:
            marker = 0x5c;
        default:
            mark = 100;
            break;
        }
        if (!(data_00251F18 <= 0.2f && mark >= 0 && mark < 100) && screen != 8) {
            mark = -1;
        }
    }
    func_001BA9C0();
    func_001BB380((int)(pose.angle * 182.04445f));
    for (int i = 0; i < 15; i++) {
        Cell_001209E0 *cell = &cells[i];
        if ((cell->id >= 0 || i == mark) && cell->id < 0x84) {
            func_001BA9C0();
            func_00123460(cell, &pose);
            if (i == mark) {
                if (flash && value_1114 != -1) {
                    if (data_00258F68 < 0x30) {
                        func_001BA9C0();
                        data_00251D6C->slot33(-0.5f);
                        settings.first = colours_5dc[colour];
                        settings.second = colours_49c[colour];
                        int index = func_00123410();
                        pieces[index]->settings = &settings;
                        pieces[index]->mode = 0;
                        pieces[index]->flags &= ~1;
                        pieces[index]->value_58 = 0.7f;
                        pieces[index]->slot5(0, 0);
                        data_00251D6C->slot33(0.0f);
                        func_001BAA50();
                    }
                    flash = 0;
                }
                func_001BA950(&matrix);
            }
            data_00251D6C->slot31(0x18e3, 1.0f, 20000.0f);
            func_001BAA50();
        }
    }
    if (mark >= 0 && mark < 15) {
        func_001BA8F0(&matrix);
        data_00251D6C->slot31(data_002266F8[pose.kind], 0.005f, 10000.0f);
        func_001BB230(0.15f, 0.15f, 0.15f);
        data_00251D6C->slot33(-2.0f);
        models[model]->mode = 0;
        models[model]->flags &= ~1;
        models[model]->func_00047F40((data_0022674C | 0xffffff00) << 16);
        models[model]->slot5(0, 0);
        data_00251D6C->slot33(0.0f);
        data_00251D6C->slot31(0x18e3, 1.0f, 20000.0f);
    }
    func_001BAA50();
}
