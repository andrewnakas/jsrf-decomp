struct Object_00011CA0 {
    void func_00011CA0();
};

struct Object_00042880 : Object_00011CA0 {
    void func_00042880();
};

// Hands the call on to the base's state copy.
void Object_00042880::func_00042880()
{
    func_00011CA0();
}
