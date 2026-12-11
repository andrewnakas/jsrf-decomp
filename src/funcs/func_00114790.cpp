struct Vector3 {
    float x;
    float y;
    float z;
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
    virtual void __stdcall slot31();
    virtual void __stdcall slot32();
    virtual void __stdcall slot33(float value);
    virtual void __stdcall slot34();
    virtual void __stdcall slot35();
    virtual void __stdcall slot36(float *screen, Vector3 *point);
};

struct Model_00114790 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(int first, int second);
};

// A placed piece: its model type and position.
struct Piece_00114790 {
    int type;
    Vector3 position;
};

struct Layout_00114790 {
    char unknown_00[8];
    unsigned int count;
    Piece_00114790 *pieces;
};

// The helper that gives the heading between two points (never reads this; Object_00113C40 calls it too).
struct Object_00111BD0 {
    int func_00111BD0(Vector3 *from, Vector3 *to);
};

struct Game {
    void *func_000128C0(int id);
};

// Object 0x1167: its piece layout.
struct Object_00114790 {
    char unknown_000[0x1c4];
    Layout_00114790 *layout;
};

// The class whose table is at 0x1D2B28.
struct Object_00113C40 {
    char unknown_000[0xa8];
    Model_00114790 *models[46];
    Vector3 offset;
    char unknown_16c[8];

    void func_00114790();
};

extern Game *data_0022FCE0;
extern Device_00251D6C *data_00251D6C;

void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void func_001BB230(float x, float y, float z);
void __fastcall func_001BB330(int angle);
void func_001BB630(float distance);
void func_001BB650(float distance);
void func_001BB670(float angle);

// Draws the placed pieces of the layout at +0x184 with the models at +0x9c by type, each at its position x 0.01:
// types 12-34 and 1-2 as screen-facing pieces at the projected point (offset by +0x150, depth bias -25; 12-34 also
// turned and scaled 1.4); type 3 with depth bias 0, and when the next piece is type 3 too, turned towards it
// (func_00111BD0) and the next piece skipped.
void Object_00113C40::func_00114790()
{
    float screen[2];
    Vector3 origin;
    Vector3 world;
    Vector3 position;
    origin.x = 0.0f;
    origin.y = 0.0f;
    origin.z = 0.0f;
    Object_00114790 *pieces = (Object_00114790 *)data_0022FCE0->func_000128C0(0x1167);
    if (pieces != 0 && pieces->layout != 0) {
        Layout_00114790 *layout = pieces->layout;
        unsigned int i;
        for (i = 0; i < layout->count; i++) {
            func_001BA9C0();
            position.x = layout->pieces[i].position.x;
            position.x *= 0.01f;
            position.y = layout->pieces[i].position.y;
            position.y *= 0.01f;
            position.z = layout->pieces[i].position.z;
            position.z *= 0.01f;
            func_001BAAA0(&position.x);
            switch (layout->pieces[i].type) {
            case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23:
            case 24: case 25: case 26: case 27: case 28: case 29: case 30: case 31: case 32: case 33: case 34:
                func_001BAB20(&world, &origin);
                data_00251D6C->slot36(screen, &world);
                func_001BAA00();
                func_001BAAA0(&offset.x);
                func_001BB630(screen[0] * 0.1f);
                func_001BB650(screen[1] * -0.1f);
                func_001BB670(1.0f);
                data_00251D6C->slot33(-25.0f);
                func_001BB230(1.4f, 1.4f, 0.0f);
                if (models[layout->pieces[i].type] != 0) {
                    models[layout->pieces[i].type]->slot5(0, 0);
                }
                data_00251D6C->slot33(0.0f);
                func_001BAA50();
                break;
            case 1:
            case 2:
                func_001BAB20(&world, &origin);
                data_00251D6C->slot36(screen, &world);
                func_001BAA00();
                func_001BAAA0(&offset.x);
                func_001BB630(screen[0] * 0.1f);
                func_001BB650(screen[1] * -0.1f);
                data_00251D6C->slot33(-25.0f);
                if (models[layout->pieces[i].type] != 0) {
                    models[layout->pieces[i].type]->slot5(0, 0);
                }
                data_00251D6C->slot33(0.0f);
                func_001BAA50();
                break;
            case 3:
                data_00251D6C->slot33(0.0f);
                if (layout->pieces[i + 1].type == 3) {
                    int angle = ((Object_00111BD0 *)this)->func_00111BD0(&layout->pieces[i].position,
                                                                         &layout->pieces[i + 1].position);
                    if (models[layout->pieces[i].type] != 0) {
                        func_001BA9C0();
                        func_001BB330(angle);
                        models[layout->pieces[i].type]->slot5(0, 0);
                        func_001BAA50();
                    }
                    i++;
                } else if (models[layout->pieces[i].type] != 0) {
                    func_001BA9C0();
                    models[layout->pieces[i].type]->slot5(0, 0);
                    func_001BAA50();
                }
                break;
            }
            func_001BAA50();
        }
    }
}
