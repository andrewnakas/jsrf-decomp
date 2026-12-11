/* fuzzy: 97.6 */
struct Game {
    void func_000127C0(int index, int value);
};

extern Game *data_0022FCE0;

struct Object_00039BE0 {
    void func_0004EAF0();
};

// Resets the game's values: 0x4d + i to i, 0xad + i and 0xed + i to -1 and 0x10d + i to 0 for 32 values, 0x151 to
// 0x170 to -1 and 0x172 to 0.
void Object_00039BE0::func_0004EAF0()
{
    for (int i = 0; i < 0x20; i++) {
        data_0022FCE0->func_000127C0(i + 0x4d, i);
        data_0022FCE0->func_000127C0(i + 0xad, -1);
        data_0022FCE0->func_000127C0(i + 0xed, -1);
        data_0022FCE0->func_000127C0(i + 0x10d, 0);
    }
    for (unsigned int i = 0; i < 0x20; i++) {
        data_0022FCE0->func_000127C0(i + 0x151, -1);
    }
    data_0022FCE0->func_000127C0(0x172, 0);
}
