struct Vector3 {
    float x;
    float y;
    float z;
};

struct Point4_00101600 {
    float x;
    float y;
    float z;
    float w;
};

struct Matrix_001BA950 {
    float m[4][4];
};

struct Matrix_00107F40 {
    float m[4][4];
};

struct TableRow_0021FFB8 {
    float x0;
    float y0;
    float x1;
    float y1;
    float x2;
    float y2;
    float x3;
    float y3;
};

extern TableRow_0021FFB8 data_0021FFB8[][4];

struct Game {
    int func_000127E0(int index);
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Device_00251D6C {
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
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
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void __stdcall slot31(int fov, float nearPlane, float farPlane);
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void __stdcall slot36(float *out, Vector3 *in);
};

extern Device_00251D6C *data_00251D6C;

struct Spline_00101600 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void __stdcall slot8(Point4_00101600 *out, float time);
};

struct Object_00107FE0 {
    char unknown_0000[0x16ac];
    unsigned int mask;
    char unknown_16b0[8];
    int cameraId;

    void func_00107F40(int kind, const Matrix_00107F40 *matrix, int id, float value, int extra);
};

struct Camera_00101600 {
    char unknown_000[0x24];
    char *parent;
    char unknown_028[0x1c];
    Vector3 eye;
    char unknown_050[0xc];
    Vector3 target;
    char unknown_068[0x14];
    int roll;
    char unknown_080[0x1ac];
    int fov;
};

struct ModelData_00101600 {
    char unknown_00[0x54];
    Vector3 pivot;
};

struct Model_00101600 {
    char unknown_00[8];
    ModelData_00101600 *data;
};

struct Node {
    virtual ~Node();

    unsigned int flags;
    int id;
    unsigned int mask;
    float depth;
    char unknown_14[0x2c];
};

struct Object_00101180 : Node {
    char unknown_040[8];
    int subState;
    char unknown_04c[0xc];
    Model_00101600 *model;
    char unknown_05c[8];
    int extraModel;
    char unknown_068[8];
    Vector3 basePosition;
    int angleX;
    float phaseDeg;
    char unknown_084[4];
    Spline_00101600 *spline;
    Point4_00101600 *points;
    float time;
    Vector3 worldPos;
    char unknown_0a0[0xc];
    Vector3 scale;
    char unknown_0b8[0x78];
    int slot;
    int ownerId;

    void func_00101600(int event);
};

float __fastcall func_0014C620(int angle);
float __fastcall func_0014C640(int angle);
long __stdcall func_0015F2D0(unsigned long first, unsigned long second, unsigned long third, void **object);
void __fastcall func_001BA950(Matrix_001BA950 *matrix);
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAAE0(float *matrix);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BAF70(Vector3 *eye, Vector3 *target, int roll);
void __fastcall func_001BB270(float *scale);
void __fastcall func_001BB2E0(int angle);

// Event handler in table data_0021FFB0: on events 2/7 sets depth to 0.9; on events 0/3/5/8 initializes the
// 4-point screen spline from the projected player position (subState 0 -> 3) and submits model matrices via func_00107F40.
void Object_00101180::func_00101600(int event)
{
    Object_00107FE0 *owner = (Object_00107FE0 *)data_0022FCE0->func_000128C0(ownerId);
    if (!(owner->mask & 0x400000)) {
        return;
    }
    Camera_00101600 *camera = (Camera_00101600 *)data_0022FCE0->func_000128C0(owner->cameraId);
    float screen[2];
    float wave[2];
    Vector3 offset;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    switch (event) {
    case 0:
    case 3:
    case 5:
    case 8:
        switch (subState) {
        case 0: {
            Camera_00101600 *cam = (Camera_00101600 *)data_0022FCE0->func_000128C0(owner->cameraId);
            char *parent = cam->parent;
            if (!parent) {
                subState = 6;
                return;
            }
            func_001BAA00();
            data_00251D6C->slot31(camera->fov, 1.0f, 4000.0f);
            func_001BAF70(&camera->eye, &camera->target, camera->roll);
            func_001BAAA0((float *)(parent + 0xd04));
            func_001BAB20(&worldPos, &offset);
            data_00251D6C->slot36(screen, &worldPos);
            func_001BAA50();
            data_00251D6C->slot31(0x222, 1.0f, 4000.0f);

            wave[0] = func_0014C640((int)(phaseDeg * 182.04444885253906f)) * 50.0f;
            wave[1] = func_0014C620((int)(phaseDeg * 182.04444885253906f)) * 50.0f;

            points[0].x = screen[0] + data_0021FFB8[data_0022FCE0->func_000127E0(0xc)][slot].x0;
            points[0].y = screen[1] + data_0021FFB8[data_0022FCE0->func_000127E0(0xc)][slot].y0;
            points[0].z = 80.0f;

            points[1].x = wave[0] + data_0021FFB8[data_0022FCE0->func_000127E0(0xc)][slot].x1;
            points[1].y = wave[1] + data_0021FFB8[data_0022FCE0->func_000127E0(0xc)][slot].y1;
            points[1].z = 100.0f;

            points[2].x = wave[0] + data_0021FFB8[data_0022FCE0->func_000127E0(0xc)][slot].x2;
            points[2].y = wave[1] + data_0021FFB8[data_0022FCE0->func_000127E0(0xc)][slot].y2;
            points[2].z = 80.0f;

            points[3].x = wave[0] + data_0021FFB8[data_0022FCE0->func_000127E0(0xc)][slot].x3;
            points[3].y = wave[1] + data_0021FFB8[data_0022FCE0->func_000127E0(0xc)][slot].y3;
            points[3].z = 0.0f;

            if (func_0015F2D0((unsigned long)points, 0x10, 4, (void **)&spline) < 0) {
                subState = 6;
                return;
            }
            subState = 3;
        }
        case 3:
            if (model) {
                __declspec(align(16)) Point4_00101600 interpPos;
                spline->slot8(&interpPos, time);
                data_00251D6C->slot31(0x2aaa, 1.0f, 4000.0f);
                func_001BAA00();
                func_001BAAA0(&basePosition.x);
                offset.x = interpPos.x * 0.1f;
                offset.y = interpPos.y * -0.1f;
                offset.z = interpPos.z;
                func_001BAAA0(&offset.x);
                func_001BAAA0(&model->data->pivot.x);
                func_001BB2E0(angleX);
                func_001BAAE0(&model->data->pivot.x);
                func_001BB270(&scale.x);
                Matrix_001BA950 matrix;
                func_001BA950(&matrix);
                owner->func_00107F40((int)model, (const Matrix_00107F40 *)&matrix, 0, -23.0f, -1);
                if (extraModel) {
                    owner->func_00107F40(extraModel, (const Matrix_00107F40 *)&matrix, 0, -23.0f, -1);
                }
                data_00251D6C->slot31(0x222, 1.0f, 4000.0f);
                func_001BAA50();
            }
            break;
        }
        break;
    case 2:
    case 7:
        depth = 0.9f;
        break;
    }
}
