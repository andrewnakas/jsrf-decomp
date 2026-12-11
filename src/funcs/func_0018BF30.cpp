struct Node {
    virtual ~Node();
};

struct Desc_000E5380;

// The second base (table 0x1CE1B8).
struct Object_000C60C0 {
    virtual void func_000C6090(Object_000C60C0 *previous, Desc_000E5380 *owner, int index);
};

struct Object_000E45D0 : Node, Object_000C60C0 {
    void func_000E4A00();
    void func_000E3D80();
    void func_000E4AB0();
    void func_000E3E00();
    void func_000E3E80();
    void func_00011C90_10();
};

// The handlers of Object_000E45D0's state (filled in here).
extern void (Object_000E45D0::*data_00258470[])();

// Fills in the state handlers of Object_000E45D0 (func_000E4910 runs them); the last one does nothing.
void func_0018BF30()
{
    data_00258470[0] = &Object_000E45D0::func_000E4A00;
    data_00258470[1] = &Object_000E45D0::func_000E3D80;
    data_00258470[2] = &Object_000E45D0::func_000E4AB0;
    data_00258470[3] = &Object_000E45D0::func_000E3E00;
    data_00258470[4] = &Object_000E45D0::func_000E3E80;
    data_00258470[5] = &Object_000E45D0::func_00011C90_10;
}
