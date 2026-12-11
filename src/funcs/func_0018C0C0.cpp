struct Node {
    virtual ~Node();
};

struct Desc_000E5380;

// The second base (table 0x1CE1B8).
struct Object_000C60C0 {
    virtual void func_000C6090(Object_000C60C0 *previous, Desc_000E5380 *owner, int index);
};

struct Object_000ECB50 : Node, Object_000C60C0 {
    void func_000EC290();
    void func_000EC350();
    void func_000EC3E0();
    void func_000EC500();
    void func_000EC570();
    void func_000EC650();
    void func_00011C90_10();
    void func_00011C90_11();
};

// The handlers of Object_000ECB50's state (filled in here).
extern void (Object_000ECB50::*data_00258520[])();

// Fills in the state handlers of Object_000ECB50 (func_000ECDB0 runs them); the last two do nothing.
void func_0018C0C0()
{
    data_00258520[0] = &Object_000ECB50::func_000EC290;
    data_00258520[1] = &Object_000ECB50::func_000EC350;
    data_00258520[2] = &Object_000ECB50::func_000EC3E0;
    data_00258520[3] = &Object_000ECB50::func_000EC500;
    data_00258520[4] = &Object_000ECB50::func_000EC570;
    data_00258520[5] = &Object_000ECB50::func_000EC650;
    data_00258520[6] = &Object_000ECB50::func_00011C90_10;
    data_00258520[7] = &Object_000ECB50::func_00011C90_11;
}
