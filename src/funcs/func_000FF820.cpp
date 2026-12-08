struct Game {
    int func_000127E0(int kind);
};

extern Game *data_0022FCE0;

// Object 0x1163.
struct Object_000FEDB0 {
    char unknown_000[0x9c];
    int value_9c;

    void func_000FF390(unsigned int mask, int value, int flag);
    void func_000FF820();
};

// func_000FF390(0xfff80001, 0, 0), unless func_000127E0(0xc) counts more than one and the field at 0x9c is
// clear.
void Object_000FEDB0::func_000FF820()
{
    if (data_0022FCE0->func_000127E0(0xc) <= 1u) {
        func_000FF390(0xfff80001, 0, 0);
    } else if (value_9c) {
        func_000FF390(0xfff80001, 0, 0);
    }
}
