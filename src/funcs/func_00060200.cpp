struct Object_00060200 {
    virtual ~Object_00060200();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3(int argument);

    char unknown_04[0x160];
    int unknown_164;

    void func_00060200(int argument);
};

// Runs slot 3 unless the field at +0x164 is 1.
void Object_00060200::func_00060200(int argument)
{
    if (unknown_164 != 1) {
        slot3(argument);
    }
}
