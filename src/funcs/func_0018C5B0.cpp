struct Node {
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C90_3();
    virtual void func_00011C80_1(int argument);
    virtual void func_00011C90_4();
    virtual void func_00011C90_5();
    virtual void func_00011C80_2(int argument);
    virtual void func_00011C90_6();
    virtual void func_00011C90_7();
    virtual void func_00011C80_3(int argument);
    virtual void func_00011C90_8();
    virtual void func_00011C90_9();
    virtual void func_00011C80_4(int argument);
};

struct Desc_000E5380;

// The second base (table 0x1CE1B8), two slots.
struct Object_000C60C0 {
    virtual void func_000C6090(Object_000C60C0 *previous, Desc_000E5380 *owner, int index);
    virtual void func_000C60C0();
};

// The child of Node whose table is at 0x1CF220: its own slots 16-52.
struct Object_000F55E0 : Node, Object_000C60C0 {
    virtual void func_000F51A0();
    virtual void func_000F5310();
    virtual void func_000F5380();
    virtual void func_000F53E0();
    virtual void func_000F63E0();
    virtual void func_000F6480();
    virtual void func_000F6500();
    virtual void func_000F54C0();
    virtual void func_000F5510();
    virtual void func_000F5550();
    virtual void func_000F55A0();
    virtual void func_000F6580();
    virtual void func_000F55E0();
    virtual void func_000F6620();
    virtual void func_000F5600();
    virtual void func_000F5620();
    virtual void func_000F66C0();
    virtual void func_000F6700();
    virtual void func_000F5640();
    virtual void func_000F6770();
    virtual void func_000F6B70();
    virtual void func_000F6BF0();
    virtual void func_000F6C40();
    virtual void func_000F6C90();
    virtual void func_000F6D60();
    virtual void func_000F6DD0();
    virtual void func_000F6E30();
    virtual void func_000F6E90();
    virtual void func_000F6F00();
    virtual void func_000F6F70();
    virtual void func_000F6FE0();
    virtual void func_000F7050();
    virtual void func_000F70E0();
    virtual void func_000F7120();
    virtual void func_000F7180();
    virtual void func_000F71D0();
    virtual void func_000F7230();
};

// The animation handlers of Object_000F55E0 (func_000F61D0): its virtual functions in slots 16-34.
extern void (Object_000F55E0::*data_00258800[])();

// Fills in the state handlers of Object_000F55E0 (slots 16-34).
void func_0018C5B0()
{
    data_00258800[0] = &Object_000F55E0::func_000F51A0;
    data_00258800[1] = &Object_000F55E0::func_000F5310;
    data_00258800[2] = &Object_000F55E0::func_000F5380;
    data_00258800[3] = &Object_000F55E0::func_000F53E0;
    data_00258800[4] = &Object_000F55E0::func_000F63E0;
    data_00258800[5] = &Object_000F55E0::func_000F6480;
    data_00258800[6] = &Object_000F55E0::func_000F6500;
    data_00258800[7] = &Object_000F55E0::func_000F54C0;
    data_00258800[8] = &Object_000F55E0::func_000F5510;
    data_00258800[9] = &Object_000F55E0::func_000F5550;
    data_00258800[10] = &Object_000F55E0::func_000F55A0;
    data_00258800[11] = &Object_000F55E0::func_000F6580;
    data_00258800[12] = &Object_000F55E0::func_000F55E0;
    data_00258800[13] = &Object_000F55E0::func_000F6620;
    data_00258800[14] = &Object_000F55E0::func_000F5600;
    data_00258800[15] = &Object_000F55E0::func_000F5620;
    data_00258800[16] = &Object_000F55E0::func_000F66C0;
    data_00258800[17] = &Object_000F55E0::func_000F6700;
    data_00258800[18] = &Object_000F55E0::func_000F5640;
}
