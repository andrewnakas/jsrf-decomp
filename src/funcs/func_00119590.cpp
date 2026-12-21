/* sym: ??0Object_00117E10@@QAE@IPAXH@Z = 0x00117BA0 */
// A sound bank (0x3c bytes) that 0x117BA0 builds.
struct Object_00117E10 {
    Object_00117E10(unsigned int id, void *data, int flags);

    int id;
    unsigned int count;
    char unknown_08[0x34];
};

// Object 4, the sound system.
struct Object_00118CB0 {
    char unknown_0000[0x3f18];
    unsigned int count;
    Object_00117E10 *banks[256];

    int find(int id)
    {
        for (unsigned int i = 0; i < count; i++) {
            if (banks[i]->id == id) {
                return i;
            }
        }
        return -1;
    }

    void func_00118D70(int index);
    int func_00119590(int id, int value);
};

// Loads bank `id` unless it is loaded or all 256 places are taken: builds it (0x117BA0, mode 1) in the next place
// and passes that place to func_00118D70. 1 when loaded, 0 otherwise.
int Object_00118CB0::func_00119590(int id, int value)
{
    if (count < 0x100) {
        if (find(id) >= 0) {
            return 0;
        }
        // FAKEMATCH: the dead `if (0)` new takes EH state 0, so the live new gets state 1 as in retail
        // (0x1195F4 `mov [esp+0x10], 1`; FuncInfo 0x1E9C90 has maxState 2 and an empty unwind[0]). Without it
        // ours stores state 0 and the unwind map is one entry short.
        if (0) banks[count] = new Object_00117E10(id, (void *)value, 0);
        banks[count] = new Object_00117E10(id, (void *)value, 1);
        func_00118D70(count);
        count++;
        return 1;
    }
    return 0;
}
