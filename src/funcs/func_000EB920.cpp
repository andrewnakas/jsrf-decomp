struct Object_00016200 {
    void func_0001B400(int id);
};

extern Object_00016200 data_0022FCE8;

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

// Hands each used model id at +0x4 to func_0001B400 of the object at 0x22FCE8.
void Part_000EB830::func_000EB920()
{
    for (int i = 0; i < 6; i++) {
        if (models[i] != -1) {
            data_0022FCE8.func_0001B400(models[i]);
        }
    }
}
