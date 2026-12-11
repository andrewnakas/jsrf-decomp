/* fuzzy: 99.1 */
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
    virtual void __stdcall slot30(const void *settings);
    virtual void __stdcall slot31(unsigned int value, float first, float second);
};

struct Cell_00123460 {
    int id;
    unsigned char layer;
    char unknown_05;
    unsigned short group;
    unsigned short colour;
    char unknown_0a[2];
    float x;
    float y;
    float z;
    int pitch;
    int yaw;
    int roll;
    float scaleX;
    float scaleY;
    float scaleZ;
};

struct Pose_00123460 {
    int tilt;
    int turn;
    int angle;
    int kind;
};

struct Settings_00123460 {
    int kind;
    int first;
    int second;
};

struct Mesh_00123460 {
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
    virtual long __stdcall slot12(int first, int second);
    virtual long __stdcall slot13(int value);
};

struct Model_00123460 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(int first, int second);

    Mesh_00123460 *mesh;
    char unknown_08[0x58];
    Settings_00123460 *settings;
};

struct Object_00120420 {
    char unknown_0000[0x49c];
    int seconds[80];
    int firsts[80];
    char unknown_071c[0x9c4];
    float originX;
    float originY;
    float originZ;
    char unknown_10ec[0x61c];
    Model_00123460 *models[0x100];

    void func_00123460(Cell_00123460 *cell, Pose_00123460 *pose);
};

extern Device_00251D6C *data_00251D6C;
extern unsigned int data_002266F8[];
extern float data_00226718[];

float func_0014CD80(float first, float second);
int func_0014C7D0(float x, float z);
float __fastcall func_0014C620(int angle);
float __fastcall func_0014C640(int angle);
void func_001BAA60(float x, float y, float z);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_001BB380(int angle);
void func_001BB960(float value);
void func_001BB980(float value);
void func_001BB9A0(float value);

// The model group of a piece id: 0 below 0x24, 1 below 0x5e, 2 below 0x84, else -1.
static inline int pieceGroup(int id)
{
    if (id < 0x84 && id >= 0) {
        if (id >= 0x5e) {
            return 2;
        }
        return id >= 0x24;
    }
    return -1;
}

// Member of object 0x1de2's class: draws one cell of a player's piece set. Sets render state data_002266F8[kind]
// of the pose (0.005, 10000), places the cell's point (z less 10) turned by the pose's turn and tilt about the origin
// at +0x10e0 (raised by data_00226718[kind] + 9), turns and scales it, then draws the model of its id (group base
// 36 x +6, 0xb4 + 58 x +6 or 0xee, models at +0x1708) and, for layer 1 or 2, the group's extra model 91 or 92 after
// the base, all with the colour pair of +8 (+0x5dc and +0x49c tables).
void Object_00120420::func_00123460(Cell_00123460 *cell, Pose_00123460 *pose)
{
    Settings_00123460 settings = {2, 0, 0};
    data_00251D6C->slot31(data_002266F8[pose->kind], 0.005f, 10000.0f);
    float z = cell->z - 10.0f;
    float x = cell->x;
    float y = cell->y;
    float distance = func_0014CD80(z, x);
    int angle = func_0014C7D0(x, z);
    angle += (int)(pose->turn * 182.04445f);
    z = func_0014C640(angle) * distance;
    x = func_0014C620(angle) * distance;
    distance = func_0014CD80(y, z);
    angle = func_0014C7D0(z, y);
    angle += (int)(pose->tilt * 182.04445f);
    y = func_0014C640(angle) * distance;
    z = func_0014C620(angle) * distance;
    func_001BAA60(x + originX, y + originY, data_00226718[pose->kind] + originZ + z + 9.0f);
    func_001BB380(cell->roll);
    func_001BB330(cell->yaw - (int)(pose->turn * -182.04445f));
    func_001BB2E0(cell->pitch - (int)(pose->tilt * -182.04445f));
    func_001BB960(cell->scaleX);
    func_001BB980(cell->scaleY);
    func_001BB9A0(cell->scaleZ);
    int id = cell->id;
    if (0 <= id) {
        int index;
        switch (pieceGroup(id)) {
        case 0:
            index = cell->group * 36;
            break;
        case 1:
            index = cell->group * 58 + 0xb4;
            break;
        default:
            index = 0xee;
            break;
        }
        int base = index;
        index += id;
        models[index]->mesh->slot12(0, 0);
        settings.first = firsts[cell->colour];
        settings.second = seconds[cell->colour];
        models[index]->settings = &settings;
        models[index]->slot5(0, 0);
        models[index]->mesh->slot13(0);
        if (cell->layer == 1) {
            models[base + 91]->mesh->slot12(0, 0);
            models[base + 91]->settings = &settings;
            models[base + 91]->slot5(0, 0);
            models[base + 91]->mesh->slot13(0);
        } else if (cell->layer == 2) {
            models[base + 92]->mesh->slot12(0, 0);
            models[base + 92]->settings = &settings;
            models[base + 92]->slot5(0, 0);
            models[base + 92]->mesh->slot13(0);
        }
    }
}
