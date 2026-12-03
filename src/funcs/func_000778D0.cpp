extern "C" void *memset(void *destination, int value, unsigned int size);

struct Object_00039BE0 {
    int func_00039DB0(int type, int index);
};

extern Object_00039BE0 data_001EFFB0;

struct Info_0021C274 {
    int id0;
    int id1;
    int id2;
    int id3;
    int unknown_10;
};

extern Info_0021C274 data_0021C274[23];

struct Entry_000778D0 {
    int index;
    int unknown_04;
    int active;
    unsigned int flags;
    char unknown_10[0x10];
};

struct Owner_000778D0 {
    char unknown_00[0x48];
    int unknown_48;
};

struct Object_000780F0 {
    char unknown_00[0xa4];
    Owner_000778D0 *owner_a4;
    char unknown_a8[0x8];
    Entry_000778D0 *entries;

    void func_000778D0();
};

void Object_000780F0::func_000778D0()
{
    int any = 0;
    entries = new Entry_000778D0[23];
    memset(entries, 0, sizeof(Entry_000778D0) * 23);

    for (int i = 0; i < 23; i++) {
        entries[i].index = i;
        if (i == 11 || (i > 13 && i <= 22)) {
            entries[i].active = 0;
        } else if (data_001EFFB0.func_00039DB0(3, data_0021C274[i].id0)) {
            entries[i].active = 1;
            any = 1;
            entries[i].flags = 0;
            if (data_001EFFB0.func_00039DB0(3, data_0021C274[i].id2)) {
                entries[i].flags |= 0x02000000;
            }
            if (data_0021C274[i].id1 != -1 && data_001EFFB0.func_00039DB0(3, data_0021C274[i].id1)) {
                entries[i].flags |= 0x80000000;
                if (data_001EFFB0.func_00039DB0(3, data_0021C274[i].id3)) {
                    entries[i].flags |= 0x40000000;
                }
                if (data_001EFFB0.func_00039DB0(3, data_0021C274[i].id3 + 1)) {
                    entries[i].flags |= 0x20000000;
                }
                if (data_001EFFB0.func_00039DB0(3, data_0021C274[i].id3 + 2)) {
                    entries[i].flags |= 0x10000000;
                }
                if (data_001EFFB0.func_00039DB0(3, data_0021C274[i].id3 + 3)) {
                    entries[i].flags |= 0x08000000;
                }
                if (data_001EFFB0.func_00039DB0(3, data_0021C274[i].id3 + 4)) {
                    entries[i].flags |= 0x04000000;
                }
            }
        }
    }

    if (!any) {
        owner_a4->unknown_48 = 0;
    }
}
