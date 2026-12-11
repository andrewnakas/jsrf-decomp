struct Node {
    virtual ~Node();
};

struct Desc_000E5380;

// The second base (table 0x1CE1B8).
struct Object_000C60C0 {
    virtual void func_000C6090(Object_000C60C0 *previous, Desc_000E5380 *owner, int index);
};

struct Object_000E7770 : Node, Object_000C60C0 {
    void func_000E7890();
    void func_000E7CF0();
    void func_000E78F0();
    void func_000E79C0();
    void func_000E79D0();
};

// The handlers of Object_000E7770's state (filled in here).
extern void (Object_000E7770::*data_002584A0[])();

// Fills in the state handlers of Object_000E7770 (func_000E7770 runs them).
void func_0018BFA0()
{
    data_002584A0[0] = &Object_000E7770::func_000E7890;
    data_002584A0[1] = &Object_000E7770::func_000E7CF0;
    data_002584A0[2] = &Object_000E7770::func_000E78F0;
    data_002584A0[3] = &Object_000E7770::func_000E79C0;
    data_002584A0[4] = &Object_000E7770::func_000E79D0;
}
