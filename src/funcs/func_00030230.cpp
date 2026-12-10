int __stdcall func_00145A5D(void *address, unsigned long size, unsigned long type);

struct Object_0006E130 {
    void func_0006E7B0(int texture);
};

extern Object_0006E130 data_00252790;

struct Part_00030230 {
    virtual ~Part_00030230();
};

struct MiscBlock_00030230 {
    void *buffer;
    int texturesA[3];
    int texturesB[10];
    unsigned int textureCount;
    void *blocks[18];
    Part_00030230 *parts[18];
    void *extraBlock1;
    Part_00030230 *extraPart1;
    void *extraBlock2;
    Part_00030230 *extraPart2;
};

struct Object_000265A0 {
    char unknown_0000[0x1588];
    MiscBlock_00030230 *loaded;
    MiscBlock_00030230 *loading;
    int step;
    void *file;

    void func_00030230(int key);
    __forceinline void releaseParts(MiscBlock_00030230 *&slot)
    {
        for (unsigned int i = 0; i < 18; i++) {
            if (slot->blocks[i])
                delete slot->blocks[i];
            if (slot->parts[i])
                delete slot->parts[i];
        }
    }
};

// Handler 11 of the table at 0x1EC288: releases the loading Misc block (+0x158c), any open file buffer (+0x1594),
// and the loaded Misc block (+0x1588) along with their textures, data blocks, and virtual parts.
void Object_000265A0::func_00030230(int key)
{
    if (loading) {
        for (unsigned int i = 0; i < 3; i++) {
            if (loading->texturesA[i])
                data_00252790.func_0006E7B0(loading->texturesA[i]);
        }
        for (unsigned int i = 0; i < loading->textureCount; i++) {
            if (loading->texturesB[i])
                data_00252790.func_0006E7B0(loading->texturesB[i]);
        }
        loading->textureCount = 0;
        releaseParts(loading);
        if (loading->buffer)
            func_00145A5D(loading->buffer, 0, 0x8000);
        delete loading;
        loading = 0;
    }
    if (file) {
        func_00145A5D(file, 0, 0x8000);
        file = 0;
    }
    if (loaded) {
        for (unsigned int i = 0; i < 3; i++) {
            if (loaded->texturesA[i])
                data_00252790.func_0006E7B0(loaded->texturesA[i]);
        }
        for (unsigned int i = 0; i < loaded->textureCount; i++) {
            if (loaded->texturesB[i])
                data_00252790.func_0006E7B0(loaded->texturesB[i]);
        }
        loaded->textureCount = 0;
        releaseParts(loaded);
        if (loaded->extraBlock1)
            delete loaded->extraBlock1;
        if (loaded->extraPart1)
            delete loaded->extraPart1;
        if (loaded->extraBlock2)
            delete loaded->extraBlock2;
        if (loaded->extraPart2)
            delete loaded->extraPart2;
        if (loaded->buffer)
            func_00145A5D(loaded->buffer, 0, 0x8000);
        delete loaded;
        loaded = 0;
    }
}
