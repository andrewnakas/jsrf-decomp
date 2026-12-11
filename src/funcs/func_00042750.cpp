/* sym: ?func_00047690@Object_000416C0@@UAEXHH@Z = 0x00042750 */
void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();

struct Matrix_001BA950;
struct Frame_000479D0;
struct Surface_000476F0;

void __fastcall func_001BA8F0(Matrix_001BA950 *matrix);
int func_0005BCE0(unsigned int count, Frame_000479D0 *frames);

// The base of the tables at 0x1CA490, 0x1CAA8C and 0x1CC12C.
struct Object_00047470 {
    virtual ~Object_00047470();
    virtual void slot1();
    virtual void func_00047470(void *first, void *second, Frame_000479D0 *frame);
    virtual void slot3();
    virtual void func_00047540();
    virtual void func_00047690(int first, int second);
    virtual void func_00047820(int argument);

    Surface_000476F0 *surface;
    char unknown_08[0x4];
    Frame_000479D0 *frames;
    int mode;
    char unknown_14[0xc];
    Matrix_001BA950 *matrices;
    unsigned int count;

    void func_00047970(void *data, int argument);
};

// The class whose table is at 0x1CA5CC (constructor 0x416C0).
struct Object_000416C0 : Object_00047470 {
    virtual void func_00047690(int first, int second);
    virtual void func_00047820(int argument);

    void func_00041700(Matrix_001BA950 *matrices, Object_00047470 *model);
    void func_00041BF0(Matrix_001BA950 *matrices, Object_00047470 *model);
};

// Slot 5 of the table at 0x1CA5CC: with a surface, poses its frames (func_00047970), loads its matrix
// (func_001BA8F0) and, when func_0005BCE0 accepts its frames, draws itself with func_00041BF0 (mode 5) or
// func_00041700, all between func_001BA9C0 and func_001BAA50.
void Object_000416C0::func_00047690(int first, int second)
{
    if (surface) {
        func_001BA9C0();
        func_00047970((void *)first, second);
        func_001BA8F0(matrices);
        if (func_0005BCE0(count, frames)) {
            if (mode == 5) {
                func_00041BF0(matrices, this);
            } else {
                func_00041700(matrices, this);
            }
        }
        func_001BAA50();
    }
}
