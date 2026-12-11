struct Object_0003E750 {
    void func_0003F280(int id);
};

extern Object_0003E750 data_002314B0;

// A part (0x6c bytes): six model ids at +0x4 and four sound ids at +0x3c, -1 when unused.
struct Part_000EB830 {
    int unknown_00;
    int models[6];
    char unknown_1c[0x20];
    int sounds[4];
    char unknown_4c[0x20];

    void func_000EB920();
    void func_000EBB50();
};

// Hands each used sound id at +0x3c to func_0003F280 of the object at 0x2314B0.
void Part_000EB830::func_000EBB50()
{
    for (int i = 0; i < 4; i++) {
        if (sounds[i] != -1) {
            data_002314B0.func_0003F280(sounds[i]);
        }
    }
}
