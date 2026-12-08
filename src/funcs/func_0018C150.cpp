// The base with a pure slot 0 (table 0x1CE304).
struct Object_000CC600 {
    virtual void func_000CD1E0() = 0;
};

struct Link_000ED010 {
    void *next;
};

struct Object_000E7F50 : Object_000CC600, Link_000ED010 {
    void func_000ED190();
    void func_000ED1E0();
    void func_000ED230();
    void func_000ED2A0();
    void func_000ED2F0();
    void func_000ED360();
    void func_000ED3C0();
};

// The handlers run by the mode at 0x144 (func_000ED010).
extern void (Object_000E7F50::*data_00258560[])();

// Fills in the mode handlers of Object_000E7F50.
void func_0018C150()
{
    data_00258560[0] = &Object_000E7F50::func_000ED190;
    data_00258560[1] = &Object_000E7F50::func_000ED1E0;
    data_00258560[2] = &Object_000E7F50::func_000ED230;
    data_00258560[3] = &Object_000E7F50::func_000ED2A0;
    data_00258560[4] = &Object_000E7F50::func_000ED2F0;
    data_00258560[5] = &Object_000E7F50::func_000ED360;
    data_00258560[6] = &Object_000E7F50::func_000ED3C0;
}
