struct Object_00081860 {
    char unknown_00[0xe50];
    int unknown_e50;

    void func_00081860(int argument);
    void func_00082790(int argument);
};

void Object_00081860::func_00082790(int argument)
{
    if (unknown_e50 == 0x1b) {
        func_00081860(argument);
    }
}
