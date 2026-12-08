extern "C" int atexit(void (*function)());

unsigned long __stdcall func_00147303();
unsigned long __stdcall func_0014732C();

extern const int data_001CC118[];
extern int data_001FC728;

void func_0018CA90();

// Picks the video mode from the AV pack (data_001CC118), and mode 0 instead of 2 when video flag 0x40 is set.
void func_0018AEB0()
{
    data_001FC728 = data_001CC118[func_00147303()];
    if (data_001FC728 == 2 && (func_0014732C() & 0x40)) {
        data_001FC728 = 0;
    }
    atexit(func_0018CA90);
}
