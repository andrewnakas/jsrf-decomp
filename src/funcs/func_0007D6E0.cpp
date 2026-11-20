struct Object_0007C250 {
    char unknown_00[0x44];
    int step;
    int state;

    void func_0007D6E0();
};

extern void (Object_0007C250::*data_0020D3B8[])();

// State handler (table at 0x20D2B8): runs the step handler from the table at 0x20D3B8 and goes to the next state.
void Object_0007C250::func_0007D6E0()
{
    (this->*data_0020D3B8[step])();
    state++;
}
