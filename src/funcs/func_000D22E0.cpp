struct Vector3 {
    float x;
    float y;
    float z;
};

struct Matrix_001BA950 {
    float m[4][4];
};

// An axis and an angle (func_001BAC70 reads the angle at 0xc).
struct Rotation_000D2B90 {
    Vector3 axis;
    int angle;
};

// A frame of a model (0x6c bytes): its matrix at 0x14.
struct Frame_000D22E0 {
    char unknown_00[0x14];
    float matrix[22];
};

// A model: its frames at 0x8, matrices at 0x20 and a value at 0x5c.
struct Object_00047470 {
    virtual ~Object_00047470();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(void *data, int argument);
    virtual void slot6(Object_00047470 *model);

    char unknown_04[4];
    Frame_000D22E0 *frames;
    char unknown_0c[0x14];
    Matrix_001BA950 *matrices;
    char unknown_24[0x38];
    int value_5c;

    void func_00048000();
    void func_000480C0(unsigned int index);
};

void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAAE0(float *matrix);
void __fastcall func_001BA950(Matrix_001BA950 *matrix);
void __fastcall func_001BAC70(Rotation_000D2B90 *rotation);
void func_001BB650(float distance);
void __fastcall func_0014C3B0(Vector3 *out, const Vector3 *a, const Vector3 *b);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
void __fastcall func_0014C4C0(Vector3 *out, const Vector3 *from, const Vector3 *to);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);
float func_0014C7F0(float value);
int func_0014C7A0(float cosine);

extern Vector3 data_002168E8;
extern Vector3 data_002168F4;
extern Vector3 data_00216900;

// The class whose table is at 0x1CE450 (constructor func_000D27F0): the path's points from 0x90, the last direction
// at 0xea0, the first at 0xeac, the point count at 0xeb8 and the next point at 0xebc; its models at 0xef4.
struct Object_000D27F0 {
    char unknown_000[0x2c];
    int value_2c;
    char unknown_030[0x50];
    unsigned int frame;
    char unknown_084[0xc];
    Vector3 points[300];
    Vector3 point_ea0;
    Vector3 point_eac;
    int count_eb8;
    int next_ebc;
    char unknown_ec0[0x34];
    Object_00047470 **models;

    void func_000D22E0();
};

// Drawn by slot 2 with the owner's flag 0x8000000: poses the 20 frames of model 4 along the path, each frame at its
// point turned from the up axis (data_002168E8) to the way to the next point (the direction at 0xea0 for the last
// two; a half turn about x when the way is straight down), wrapping to a new pass of model 4 every 20 frames; then
// draws models 3 or 5, 1 (part 0xe or 0x12, by frame 0x12 at 0x80) and, at data_00216900, model 2 and the other of
// 3 or 5 scaled by -1.271.
void Object_000D27F0::func_000D22E0()
{
    Object_00047470 *model = models[4];
    unsigned int index = next_ebc + 1;
    int span = count_eb8 - next_ebc - 1;
    model->value_5c = value_2c;
    float cosine = func_0014C800(&point_eac, &data_002168E8);
    Rotation_000D2B90 rotation;
    func_001BA9C0();
    func_001BAAA0(&points[0].x);
    if (func_0014C7F0(cosine) < 0.999f) {
        func_0014C3B0(&rotation.axis, &data_002168E8, &point_eac);
        func_0014C410(&rotation.axis, &rotation.axis);
        rotation.angle = func_0014C7A0(cosine);
        func_001BAC70(&rotation);
    } else if (cosine < 0.0f) {
        rotation.axis = data_002168F4;
        rotation.angle = 0x8000;
        func_001BAC70(&rotation);
    }
    int part = 0;
    int frames = 20 - span % 19;
    for (; part < frames; part++) {
        func_001BA9C0();
        func_001BAAE0(model->frames[part].matrix);
        func_001BA950(&model->matrices[part]);
        func_001BAA50();
    }
    func_001BAA50();
    while (index < count_eb8) {
        for (; part < 20; part++) {
            Vector3 way;
            if (index < count_eb8 - 2) {
                func_0014C4C0(&way, &points[index + 1], &points[index]);
            } else {
                way.x = point_ea0.x;
                way.y = point_ea0.y;
                way.z = point_ea0.z;
            }
            func_0014C410(&way, &way);
            cosine = func_0014C800(&way, &data_002168E8);
            func_001BA9C0();
            func_001BAAA0(&points[index].x);
            if (func_0014C7F0(cosine) < 0.999f) {
                func_0014C3B0(&rotation.axis, &data_002168E8, &way);
                func_0014C410(&rotation.axis, &rotation.axis);
                rotation.angle = func_0014C7A0(cosine);
                func_001BAC70(&rotation);
            } else if (cosine < 0.0f) {
                Rotation_000D2B90 half;
                half.axis = data_002168F4;
                half.angle = 0x8000;
                func_001BAC70(&half);
            }
            func_001BAAE0(model->frames[part].matrix);
            func_001BA950(&model->matrices[part]);
            func_001BAA50();
            index++;
        }
        model->func_00048000();
        model->slot6(model);
        func_001BA9C0();
        model->func_000480C0(0x13);
        func_001BA950(model->matrices);
        func_001BAA50();
        part = 1;
    }
    func_001BA9C0();
    model->func_000480C0(0x13);
    if (frame == 0x12) {
        models[3]->value_5c = value_2c;
        models[3]->slot5(0, 0);
    } else {
        models[5]->value_5c = value_2c;
        models[5]->slot5(0, 0);
    }
    Object_00047470 *other;
    if (frame == 0x12) {
        models[1]->func_000480C0(0xe);
        other = models[5];
    } else {
        models[1]->func_000480C0(0x12);
        other = models[3];
    }
    func_001BAAA0(&data_00216900.x);
    models[2]->value_5c = value_2c;
    models[2]->slot5(0, 0);
    func_001BB650(-1.271f);
    other->slot5(0, 0);
    func_001BAA50();
}
