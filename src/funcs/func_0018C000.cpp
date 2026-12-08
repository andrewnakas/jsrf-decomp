// The base with a pure slot 0 (table 0x1CE304).
struct Object_000CC600 {
    virtual void func_000CD1E0() = 0;
};

struct Link_000ED010 {
    void *next;
};

struct Object_000E7F50 : Object_000CC600, Link_000ED010 {
    void func_000E9C30();
    void func_000EACD0();
    void func_000EA780();
    void func_000EA7A0();
    void func_000EA8C0();
    void func_000EAA30();
    void func_000E9D80();
    void func_000EAD00();
    void func_000E9E20();
    void func_000E9E90();
    void func_00011C90_10();
};

// The handlers of Object_000E7F50's state (filled in here).
extern void (Object_000E7F50::*data_002584C8[])();

// Fills in the state handlers of Object_000E7F50 (func_000EA6A0 runs them); the last one does nothing.
void func_0018C000()
{
    data_002584C8[0] = &Object_000E7F50::func_000E9C30;
    data_002584C8[1] = &Object_000E7F50::func_000EACD0;
    data_002584C8[2] = &Object_000E7F50::func_000EA780;
    data_002584C8[3] = &Object_000E7F50::func_000EA7A0;
    data_002584C8[4] = &Object_000E7F50::func_000EA8C0;
    data_002584C8[5] = &Object_000E7F50::func_000EAA30;
    data_002584C8[6] = &Object_000E7F50::func_000E9D80;
    data_002584C8[7] = &Object_000E7F50::func_000EAD00;
    data_002584C8[8] = &Object_000E7F50::func_000E9E20;
    data_002584C8[9] = &Object_000E7F50::func_000E9E90;
    data_002584C8[10] = &Object_000E7F50::func_00011C90_10;
}
