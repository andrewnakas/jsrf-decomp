int __stdcall func_00145A5D(void *address, unsigned long size, unsigned long type);
int func_00118BA0(unsigned int id);

struct Object_0006E130 {
    void func_0006E7B0(int texture);
};

extern Object_0006E130 data_00252790;

// An object of a block, deleted through its virtual destructor.
struct Object_0002B340 {
    virtual ~Object_0002B340();
};

// A node of a list of a block (0x66c bytes): an object, a texture (0x252790) and the next node.
struct Node_0002B340 {
    char unknown_000[0x658];
    int texture;
    Object_0002B340 *object;
    char unknown_660[8];
    Node_0002B340 *next;
};

// A list of a block.
struct List_0002B340 {
    Node_0002B340 *first;
    int unknown_04;
};

// An item of a block (0x12c bytes): many allocated arrays.
struct Item_0002B340 {
    char unknown_000[0x18];
    int * unknown_018;
    int * unknown_01c;
    int * unknown_020;
    char unknown_024[0x4];
    int * unknown_028;
    int * unknown_02c;
    int * unknown_030;
    char unknown_034[0x4];
    int * unknown_038;
    int * unknown_03c;
    int * unknown_040;
    int * unknown_044;
    int * unknown_048;
    int * unknown_04c;
    int * unknown_050;
    int * unknown_054;
    char unknown_058[0x4];
    int * unknown_05c;
    int * unknown_060;
    int * unknown_064;
    int * unknown_068;
    int * unknown_06c;
    int * unknown_070;
    int * unknown_074;
    int * unknown_078;
    int * unknown_07c;
    char unknown_080[0x4];
    int * unknown_084;
    int * unknown_088;
    int * unknown_08c;
    int * unknown_090;
    char unknown_094[0x4];
    int * unknown_098;
    int * unknown_09c;
    int * unknown_0a0;
    char unknown_0a4[0x4];
    int * unknown_0a8;
    int * unknown_0ac;
    int * unknown_0b0;
    char unknown_0b4[0x4];
    int * unknown_0b8;
    int * unknown_0bc;
    int * unknown_0c0;
    char unknown_0c4[0x4];
    int * unknown_0c8;
    int * unknown_0cc;
    int * unknown_0d0;
    int * unknown_0d4;
    int * unknown_0d8;
    int * unknown_0dc;
    int * unknown_0e0;
    int * unknown_0e4;
    char unknown_0e8[0x4];
    int * unknown_0ec;
    int * unknown_0f0;
    int * unknown_0f4;
    char unknown_0f8[0x4];
    int * unknown_0fc;
    int * unknown_100;
    int * unknown_104;
    int * unknown_108;
    int * unknown_10c;
    int * unknown_110;
    int * unknown_114;
    int * unknown_118;
    char unknown_11c[0x4];
    int * unknown_120;
    int * unknown_124;
    int * unknown_128;
};

// A 0x1b0-byte block of the table at +0xc0c of object 7; its first word is its index.
struct Block_0002B340 {
    int index;
    char unknown_004[0x4];
    int kind;
    char unknown_00c[0xc];
    unsigned int itemCount;
    Item_0002B340 * items;
    unsigned int count_020;
    int * unknown_024;
    int * unknown_028;
    int * unknown_02c;
    int ** unknown_030;
    int ** unknown_034;
    int ** unknown_038;
    char unknown_03c[0x4];
    int * unknown_040;
    unsigned int count_044;
    char unknown_048[0x4];
    int ** unknown_04c;
    int * unknown_050;
    int * unknown_054;
    int * unknown_058;
    int ** unknown_05c;
    int * unknown_060;
    unsigned int count_064;
    int * unknown_068;
    int * unknown_06c;
    int * unknown_070;
    int * unknown_074;
    int * unknown_078;
    int * unknown_07c;
    int * unknown_080;
    int * unknown_084;
    int * flags;
    int * unknown_08c;
    int * unknown_090;
    int ** unknown_094;
    unsigned int * counts_098;
    Object_0002B340 *** unknown_09c;
    Object_0002B340 ** unknown_0a0;
    unsigned int count_0a4;
    Object_0002B340 ** unknown_0a8;
    Object_0002B340 ** unknown_0ac;
    unsigned int count_0b0;
    unsigned int count_0b4;
    unsigned int count_0b8;
    Object_0002B340 ** unknown_0bc;
    Object_0002B340 ** unknown_0c0;
    Object_0002B340 ** unknown_0c4;
    unsigned int count_0c8;
    int ** unknown_0cc;
    int * unknown_0d0;
    unsigned int count_0d4;
    int * textures;
    char unknown_0dc[0x4];
    int * unknown_0e0;
    char unknown_0e4[0x4];
    unsigned int counts[5];
    int * unknown_0fc[5];
    int * unknown_110[5];
    int * unknown_124[5];
    int * unknown_138[5];
    int ** unknown_14c[5];
    int * unknown_160[5];
    char unknown_174[0x10];
    int ** unknown_184;
    char unknown_188[0x4];
    int * unknown_18c;
    int * unknown_190;
    int * unknown_194;
    int * unknown_198;
    char unknown_19c[0x4];
    int * unknown_1a0;
    int * unknown_1a4;
    unsigned int listCount;
    List_0002B340 * lists;
};

// Object 7.
struct Object_000265A0 {
    char unknown_0000[0x754];
    void *files[0x12e];
    Block_0002B340 *blocks[0x12c];
    int values[1];

    void func_0002B340(int index);
};

// Frees block `index` of the table at +0xc0c: its objects, arrays and lists, its file at +0x754 (func_00145A5D with
// 0x8000), its id (func_00118BA0 of index + 0x64) and its textures (0x252790), then the block; clears its words at
// +0xc0c and +0x10bc.
void Object_000265A0::func_0002B340(int index)
{
    Block_0002B340 *block = blocks[index];
    if (!block)
        return;
    unsigned int i;
    if (block->unknown_0ac) {
        for (i = 0; i < block->count_0a4; i++)
            delete block->unknown_0ac[i];
        delete block->unknown_0ac;
    }
    if (block->unknown_0d0)
        delete block->unknown_0d0;
    if (block->unknown_060)
        delete block->unknown_060;
    if (block->unknown_0e0)
        delete block->unknown_0e0;
    func_00145A5D(files[index], 0, 0x8000);
    files[index] = 0;
    func_00118BA0(block->index + 0x64);
    if (block->listCount > 0) {
        for (i = 0; i < block->listCount; i++) {
            Node_0002B340 *node = block->lists[i].first;
            while (node) {
                delete node->object;
                data_00252790.func_0006E7B0(node->texture);
                Node_0002B340 *next = node->next;
                delete node;
                node = next;
            }
        }
        delete block->lists;
    }
    for (i = 0; i < block->count_0d4; i++)
        data_00252790.func_0006E7B0(block->textures[i]);
    if (block->textures)
        delete block->textures;
    if (block->unknown_0a0) {
        for (i = 0; i < block->count_064; i++) {
            if (block->unknown_0a0[i] && block->flags[i] == 1)
                delete block->unknown_0a0[i];
        }
        delete block->unknown_0a0;
    }
    if (block->unknown_0a8) {
        for (i = 0; i < block->count_0a4; i++)
            delete block->unknown_0a8[i];
        delete block->unknown_0a8;
    }
    if (block->unknown_0c4) {
        for (i = 0; i < block->count_0b8; i++)
            delete block->unknown_0c4[i];
        delete block->unknown_0c4;
    }
    if (block->unknown_0c0) {
        for (i = 0; i < block->count_0b4; i++)
            delete block->unknown_0c0[i];
        delete block->unknown_0c0;
    }
    if (block->unknown_0bc) {
        for (i = 0; i < block->count_0b0; i++)
            delete block->unknown_0bc[i];
        delete block->unknown_0bc;
    }
    if (block->unknown_09c) {
        for (i = 0; i < block->count_064; i++) {
            if (block->unknown_09c[i]) {
                if (block->flags[i] == 1) {
                    for (unsigned int j = 0; j < block->counts_098[i]; j++)
                        delete block->unknown_09c[i][j];
                }
                delete block->unknown_09c[i];
            }
        }
        delete block->unknown_09c;
    }
    if (block->counts_098)
        delete block->counts_098;
    if (block->unknown_184) {
        for (i = 0; i < block->counts[block->kind]; i++) {
            if (block->unknown_184[i])
                delete block->unknown_184[i];
        }
        delete block->unknown_184;
    }
    for (i = 0; i < 5; i++) {
        if (block->unknown_14c[i]) {
            for (unsigned int j = 0; j < block->counts[i]; j++) {
                if (block->unknown_14c[i][j])
                    delete block->unknown_14c[i][j];
            }
            delete block->unknown_14c[i];
        }
    }
    for (i = 0; i < 5; i++) {
        if (block->unknown_138[i])
            delete block->unknown_138[i];
    }
    for (i = 0; i < 5; i++) {
        if (block->unknown_124[i])
            delete block->unknown_124[i];
    }
    for (i = 0; i < 5; i++) {
        if (block->unknown_110[i])
            delete block->unknown_110[i];
    }
    for (i = 0; i < 5; i++) {
        if (block->unknown_0fc[i])
            delete block->unknown_0fc[i];
    }
    for (i = 0; i < 5; i++) {
        if (block->unknown_160[i])
            delete block->unknown_160[i];
    }
    if (block->unknown_0cc) {
        for (i = 0; i < block->count_0c8; i++) {
            if (block->unknown_0cc[i])
                delete block->unknown_0cc[i];
        }
    }
    if (block->unknown_0cc)
        delete block->unknown_0cc;
    if (block->unknown_094) {
        for (i = 0; i < block->count_064; i++) {
            if (block->unknown_094[i])
                delete block->unknown_094[i];
        }
    }
    if (block->unknown_068)
        delete block->unknown_068;
    if (block->unknown_090)
        delete block->unknown_090;
    if (block->unknown_08c)
        delete block->unknown_08c;
    if (block->flags)
        delete block->flags;
    if (block->unknown_084)
        delete block->unknown_084;
    if (block->unknown_080)
        delete block->unknown_080;
    if (block->unknown_07c)
        delete block->unknown_07c;
    if (block->unknown_078)
        delete block->unknown_078;
    if (block->unknown_074)
        delete block->unknown_074;
    if (block->unknown_070)
        delete block->unknown_070;
    if (block->unknown_06c)
        delete block->unknown_06c;
    if (block->unknown_094)
        delete block->unknown_094;
    if (block->unknown_04c) {
        for (i = 0; i < block->count_044; i++) {
            if (block->unknown_04c[i])
                delete block->unknown_04c[i];
        }
        delete block->unknown_04c;
    }
    for (i = 0; i < block->count_044; i++) {
        if (block->unknown_05c[i])
            delete block->unknown_05c[i];
    }
    if (block->unknown_05c)
        delete block->unknown_05c;
    if (block->unknown_058)
        delete block->unknown_058;
    if (block->unknown_054)
        delete block->unknown_054;
    if (block->unknown_050)
        delete block->unknown_050;
    if (block->unknown_040)
        delete block->unknown_040;
    for (i = 0; i < block->count_020; i++) {
        if (block->unknown_038[i])
            delete block->unknown_038[i];
    }
    if (block->unknown_038)
        delete block->unknown_038;
    if (block->unknown_034) {
        for (i = 0; i < block->count_020; i++) {
            if (block->unknown_034[i])
                delete block->unknown_034[i];
        }
        delete block->unknown_034;
    }
    if (block->unknown_030) {
        for (i = 0; i < block->count_020; i++) {
            if (block->unknown_030[i])
                delete block->unknown_030[i];
        }
        delete block->unknown_030;
    }
    if (block->unknown_02c)
        delete block->unknown_02c;
    if (block->unknown_028)
        delete block->unknown_028;
    if (block->unknown_024)
        delete block->unknown_024;
    if (block->unknown_1a4)
        delete block->unknown_1a4;
    if (block->unknown_1a0)
        delete block->unknown_1a0;
    if (block->unknown_198)
        delete block->unknown_198;
    if (block->unknown_194)
        delete block->unknown_194;
    if (block->unknown_190)
        delete block->unknown_190;
    if (block->unknown_18c)
        delete block->unknown_18c;
    for (i = 0; i < block->itemCount; i++) {
        Item_0002B340 *item = &block->items[i];
        if (item) {
            if (item->unknown_128)
                delete item->unknown_128;
            if (item->unknown_124)
                delete item->unknown_124;
            if (item->unknown_120)
                delete item->unknown_120;
            if (item->unknown_118)
                delete item->unknown_118;
            if (item->unknown_114)
                delete item->unknown_114;
            if (item->unknown_110)
                delete item->unknown_110;
            if (item->unknown_10c)
                delete item->unknown_10c;
            if (item->unknown_108)
                delete item->unknown_108;
            if (item->unknown_104)
                delete item->unknown_104;
            if (item->unknown_100)
                delete item->unknown_100;
            if (item->unknown_0fc)
                delete item->unknown_0fc;
            if (item->unknown_0f4)
                delete item->unknown_0f4;
            if (item->unknown_0f0)
                delete item->unknown_0f0;
            if (item->unknown_0ec)
                delete item->unknown_0ec;
            if (item->unknown_0e4)
                delete item->unknown_0e4;
            if (item->unknown_0e0)
                delete item->unknown_0e0;
            if (item->unknown_0dc)
                delete item->unknown_0dc;
            if (item->unknown_0d8)
                delete item->unknown_0d8;
            if (item->unknown_0d4)
                delete item->unknown_0d4;
            if (item->unknown_0d0)
                delete item->unknown_0d0;
            if (item->unknown_0cc)
                delete item->unknown_0cc;
            if (item->unknown_0c8)
                delete item->unknown_0c8;
            if (item->unknown_0c0)
                delete item->unknown_0c0;
            if (item->unknown_0bc)
                delete item->unknown_0bc;
            if (item->unknown_0b8)
                delete item->unknown_0b8;
            if (item->unknown_0b0)
                delete item->unknown_0b0;
            if (item->unknown_0ac)
                delete item->unknown_0ac;
            if (item->unknown_0a8)
                delete item->unknown_0a8;
            if (item->unknown_0a0)
                delete item->unknown_0a0;
            if (item->unknown_09c)
                delete item->unknown_09c;
            if (item->unknown_098)
                delete item->unknown_098;
            if (item->unknown_084)
                delete item->unknown_084;
            if (item->unknown_088)
                delete item->unknown_088;
            if (item->unknown_08c)
                delete item->unknown_08c;
            if (item->unknown_090)
                delete item->unknown_090;
            if (item->unknown_07c)
                delete item->unknown_07c;
            if (item->unknown_078)
                delete item->unknown_078;
            if (item->unknown_074)
                delete item->unknown_074;
            if (item->unknown_070)
                delete item->unknown_070;
            if (item->unknown_060)
                delete item->unknown_060;
            if (item->unknown_068)
                delete item->unknown_068;
            if (item->unknown_064)
                delete item->unknown_064;
            if (item->unknown_06c)
                delete item->unknown_06c;
            if (item->unknown_05c)
                delete item->unknown_05c;
            if (item->unknown_054)
                delete item->unknown_054;
            if (item->unknown_050)
                delete item->unknown_050;
            if (item->unknown_04c)
                delete item->unknown_04c;
            if (item->unknown_048)
                delete item->unknown_048;
            if (item->unknown_044)
                delete item->unknown_044;
            if (item->unknown_040)
                delete item->unknown_040;
            if (item->unknown_03c)
                delete item->unknown_03c;
            if (item->unknown_038)
                delete item->unknown_038;
            if (item->unknown_030)
                delete item->unknown_030;
            if (item->unknown_02c)
                delete item->unknown_02c;
            if (item->unknown_028)
                delete item->unknown_028;
            if (item->unknown_020)
                delete item->unknown_020;
            if (item->unknown_01c)
                delete item->unknown_01c;
            if (item->unknown_018)
                delete item->unknown_018;
        }
    }
    delete block->items;
    delete blocks[index];
    blocks[index] = 0;
    values[index] = 0;
}
