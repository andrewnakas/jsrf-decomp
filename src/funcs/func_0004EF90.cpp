struct Object_0004EF90 {
    char unknown_00[0x44];
    unsigned int state;

    void func_0004EF90();
};

extern void (Object_0004EF90::*data_001FA008[])();

// Runs the handler of the current state (21 states, table at 0x1FA008).
void Object_0004EF90::func_0004EF90()
{
    if (state < 0x15) {
        (this->*data_001FA008[state])();
    }
}
