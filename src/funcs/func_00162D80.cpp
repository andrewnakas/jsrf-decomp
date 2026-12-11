struct Entry {
    virtual void slot0();
    virtual unsigned long __stdcall slot1();

    char unknown_04[0x28];
    union {
        unsigned long type;
        struct {
            unsigned long kind : 8;
            unsigned long instance : 16;
        };
    };
    char unknown_30[0x116];
    unsigned short offset;
};

struct EntryList {
    char allocator;
    Entry **first;
    Entry **last;
    Entry **end;

    unsigned int func_00162A00() const;
};

struct Object_001E1968 {
    virtual void slot0();
    virtual long __stdcall func_00162D80(void *argument1, void *argument2, void *argument3);

    char unknown_04[0x270];
    unsigned char deviceType;
    char unknown_275[0x13b];
    void *device;
    char unknown_3b4[0x24];
    EntryList list;
};

// Finds an input object in `list` (+0x3d8) by index (mode 0), type+instance (mode 1), offset
// (mode 2), or logical control id mapped through `deviceType` (mode 3), AddRefs it and stores it
// in `*argument3`.
long __stdcall Object_001E1968::func_00162D80(void *argument1, void *argument2, void *argument3)
{
    long result;
    if (device) {
        Entry **output = (Entry **)argument3;
        if (output) {
            unsigned long key = (unsigned long)argument1;
            unsigned long mode = (unsigned long)argument2;
            Entry *found = 0;
            switch (mode) {
            case 2:
                for (Entry **it = list.first; it != list.last; ++it) {
                    Entry *entry = *it;
                    if (entry && entry->offset == key) {
                        found = entry;
                        break;
                    }
                }
                break;
            case 1:
                for (Entry **it = list.first; it != list.last; ++it) {
                    Entry *entry = *it;
                    if (entry && ((unsigned char)entry->type & (unsigned char)key) &&
                        entry->instance == (unsigned short)(key >> 8)) {
                        found = entry;
                        break;
                    }
                }
                break;
            case 0:
                if (key < list.func_00162A00())
                    found = list.first[key];
                break;
            case 3:
                switch (deviceType) {
                default:
                    if (key > 0x100 && key < 0x200) {
                        unsigned long mask;
                        unsigned long inst;
                        if (key >= 0x101 && key <= 0x120) {
                            mask = 0xc;
                            inst = key - 0x101;
                        } else if (key >= 0x121 && key <= 0x126) {
                            mask = 3;
                            inst = key - 0x121;
                        } else if (key >= 0x127 && key <= 0x128) {
                            mask = 3;
                            inst = key - 0x125;
                        } else if (key >= 0x129 && key <= 0x12c) {
                            mask = 0x10;
                            inst = key - 0x129;
                        } else if (key >= 0x12d && key <= 0x14c) {
                            mask = 0xc;
                            inst = key - 0x12d;
                        } else if (key >= 0x14d && key <= 0x158) {
                            mask = 3;
                            inst = (key - 0x14d) >> 1;
                        } else if (key >= 0x159 && key <= 0x168) {
                            mask = 0x10;
                            inst = (key - 0x159) >> 2;
                        } else {
                            break;
                        }
                        for (Entry **it = list.first; it != list.last; ++it) {
                            Entry *entry = *it;
                            if (entry && ((unsigned char)entry->type & (unsigned char)mask) &&
                                (unsigned short)(entry->type >> 8) == inst) {
                                found = entry;
                                break;
                            }
                        }
                    }
                    break;
                case 0x13:
                    if (key > 0 && key < 0x100) {
                        for (Entry **it = list.first; it != list.last; ++it) {
                            Entry *entry = *it;
                            if (entry && (unsigned short)(entry->type >> 8) == key) {
                                found = entry;
                                break;
                            }
                        }
                    }
                    break;
                case 0x12:
                    if (key > 0x200 && key < 0x300) {
                        unsigned long mask;
                        unsigned long inst;
                        if (key >= 0x101 && key <= 0x104) {
                            mask = 0xc;
                            inst = key - 0x101;
                        } else if (key >= 0x121 && key <= 0x123) {
                            mask = 3;
                            inst = key - 0x121;
                        } else if (key >= 0x12d && key <= 0x130) {
                            mask = 0xc;
                            inst = key - 0x12d;
                        } else {
                            break;
                        }
                        for (Entry **it = list.first; it != list.last; ++it) {
                            Entry *entry = *it;
                            if (entry && ((unsigned char)entry->type & (unsigned char)mask) &&
                                (unsigned short)(entry->type >> 8) == inst) {
                                found = entry;
                                break;
                            }
                        }
                    }
                    break;
                }
                break;
            }
            if (found) {
                found->slot1();
                *output = found;
                result = 0;
            } else {
                result = 0x80070057;
            }
        } else {
            result = 0x80070057;
        }
    } else {
        result = 0x800401f0;
    }
    return result;
}
