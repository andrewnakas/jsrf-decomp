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

// The class whose tables are at 0x1CE1C8 (Node, 77 slots) and 0x1CE1C0 (Object_000C60C0 at +0x44); constructor
// func_000C8680, destructor func_000C7240, deleting destructor 0xC87B0.
struct Object_000C7910 : Node, Object_000C60C0 {
    virtual ~Object_000C7910();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);
    virtual void func_00011C80_3(int argument);
    virtual void func_00011C80_4(int argument);
    virtual void func_000C60C0();
    virtual void func_000C7910();
    virtual void func_000D47F0();
    virtual void func_000C7A70();
    virtual void func_000C7AB0();
    virtual void func_000C7B30();
    virtual void func_000C87D0();
    virtual void func_000C7B90();
    virtual void func_000C7BB0();
    virtual void func_000C7C70();
    virtual void func_000C8870();
    virtual void func_000C88E0();
    virtual void func_000C7CD0();
    virtual void func_000C7CF0();
    virtual void func_000C7D40();
    virtual void func_000C8980();
    virtual void func_000C89F0();
    virtual void func_000C7DB0();
    virtual void func_000C7DD0();
    virtual void func_000C7E20();
    virtual void func_000C8A90();
    virtual void func_000C7DB0_1();
    virtual void func_000C8B30();
    virtual void func_000C7CD0_1();
    virtual void func_000C7E90();
    virtual void func_000C8140();
    virtual void func_000C81C0();
    virtual void func_000C8240();
    virtual void func_000C8BD0();
    virtual void func_000C8C10();
    virtual void func_000C8300();
    virtual void func_000C8F30();
    virtual void func_000CAD70();
    virtual void func_000CAED0();
    virtual void func_000CB130();
    virtual void func_000CB1A0();
    virtual void func_000CB200();
    virtual void func_000CB250();
    virtual void func_000CB2A0();
    virtual void func_000CB360();
    virtual void func_000CB3B0();
    virtual void func_000CB410();
    virtual void func_000CB470();
    virtual void func_000CB4D0();
    virtual void func_000CB530();
    virtual void func_000CB590();
    virtual void func_000CB5F0();
    virtual void func_000CB650();
    virtual void func_000CB6B0();
    virtual void func_000CB720();
    virtual void func_000CB790();
    virtual void func_000CB800();
    virtual void func_000CB870();
    virtual void func_000CB950();
    virtual void func_000CB9C0();
    virtual void func_000CBA30();
    virtual void func_000CBAA0();
    virtual void func_000CBB30();
    virtual void func_000CBB70();
    virtual void func_000CBBD0();
    virtual void func_000CBC20();
    virtual void func_000CBC80();
};

// A table of 30 of Object_000C7910's virtual functions (slots 16-45), as pointers to members.
extern void (Object_000C7910::*data_00258380[])();

// Fills in the table of slots 16-45 that func_000E30E0 stores.
void func_0018BB50()
{
    data_00258380[0] = &Object_000C7910::func_000C7910;
    data_00258380[1] = &Object_000C7910::func_000D47F0;
    data_00258380[2] = &Object_000C7910::func_000C7A70;
    data_00258380[3] = &Object_000C7910::func_000C7AB0;
    data_00258380[4] = &Object_000C7910::func_000C7B30;
    data_00258380[5] = &Object_000C7910::func_000C87D0;
    data_00258380[6] = &Object_000C7910::func_000C7B90;
    data_00258380[7] = &Object_000C7910::func_000C7BB0;
    data_00258380[8] = &Object_000C7910::func_000C7C70;
    data_00258380[9] = &Object_000C7910::func_000C8870;
    data_00258380[10] = &Object_000C7910::func_000C88E0;
    data_00258380[11] = &Object_000C7910::func_000C7CD0;
    data_00258380[12] = &Object_000C7910::func_000C7CF0;
    data_00258380[13] = &Object_000C7910::func_000C7D40;
    data_00258380[14] = &Object_000C7910::func_000C8980;
    data_00258380[15] = &Object_000C7910::func_000C89F0;
    data_00258380[16] = &Object_000C7910::func_000C7DB0;
    data_00258380[17] = &Object_000C7910::func_000C7DD0;
    data_00258380[18] = &Object_000C7910::func_000C7E20;
    data_00258380[19] = &Object_000C7910::func_000C8A90;
    data_00258380[20] = &Object_000C7910::func_000C7DB0_1;
    data_00258380[21] = &Object_000C7910::func_000C8B30;
    data_00258380[22] = &Object_000C7910::func_000C7CD0_1;
    data_00258380[23] = &Object_000C7910::func_000C7E90;
    data_00258380[24] = &Object_000C7910::func_000C8140;
    data_00258380[25] = &Object_000C7910::func_000C81C0;
    data_00258380[26] = &Object_000C7910::func_000C8240;
    data_00258380[27] = &Object_000C7910::func_000C8BD0;
    data_00258380[28] = &Object_000C7910::func_000C8C10;
    data_00258380[29] = &Object_000C7910::func_000C8300;
}
