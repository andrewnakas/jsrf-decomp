int __stdcall func_00145A5D(void *address, unsigned long size, unsigned long type);

struct Object_0006E130 {
    void func_0006E7B0(int texture);
};

extern Object_0006E130 data_00252790;

// Something an entry owns with a virtual (deleting) destructor.
struct Part_00038090 {
    virtual ~Part_00038090();
};

// A resource an entry holds: slot 2 releases it.
struct Resource_00038090 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual unsigned long __stdcall slot2();
};

// A loaded set (the entries of the list at +0x15c8 and the one at +0x15d0): its key, two lists of textures given
// back to data_00252790, six buffers, its parts, a file, a resource and its links.
struct Entry_00038090 {
    char unknown_00[4];
    int key;
    int *textures;
    unsigned int textureCount;
    int *others;
    unsigned int otherCount;
    void *first;
    char unknown_1c[4];
    Part_00038090 **parts;
    unsigned int partCount;
    void *second;
    char unknown_2c[4];
    void *third;
    char unknown_34[4];
    void *fourth;
    char unknown_3c[4];
    void *fifth;
    char unknown_44[4];
    void *sixth;
    char unknown_4c[4];
    void *file;
    Resource_00038090 *resource;
    Entry_00038090 **link;
    Entry_00038090 *next;
};

// Object 7.
struct Object_000265A0 {
    char unknown_0000[0x15c8];
    Entry_00038090 *entries;
    Entry_00038090 **tail;
    Entry_00038090 *current;
    char unknown_15d4[0x10];
    void *currentFile;

    void func_00038090(int key);
};

// Entry 4 of the table at 0x1EC290 (the counterpart of func_0002CC90 for the lists at +0x15c8): frees the set at
// +0x15d0 (and the file at +0x15e4), then the entry with `key` in the list at +0x15c8: its buffers, parts, textures,
// file and resource (slot 2), and unlinks it.
void Object_000265A0::func_00038090(int key)
{
    if (current) {
        if (current->sixth) {
            delete current->sixth;
            current->sixth = 0;
        }
        if (current->fifth) {
            delete current->fifth;
            current->fifth = 0;
        }
        if (current->fourth) {
            delete current->fourth;
            current->fourth = 0;
        }
        if (current->third) {
            delete current->third;
            current->third = 0;
        }
        if (current->second) {
            delete current->second;
            current->second = 0;
        }
        if (current->parts) {
            for (unsigned int i = 0; i < current->partCount; i++) {
                delete current->parts[i];
            }
            delete current->parts;
            current->parts = 0;
        }
        if (current->first) {
            delete current->first;
            current->first = 0;
        }
        if (current->others) {
            for (unsigned int i = 0; i < current->otherCount; i++) {
                data_00252790.func_0006E7B0(current->others[i]);
            }
            delete current->others;
            current->others = 0;
        }
        if (current->textures) {
            for (unsigned int i = 0; i < current->textureCount; i++) {
                data_00252790.func_0006E7B0(current->textures[i]);
            }
            delete current->textures;
            current->textures = 0;
        }
        if (current->file) {
            func_00145A5D(current->file, 0, 0x8000);
            current->file = 0;
        }
        if (current->resource)
            current->resource->slot2();
        delete current;
        current = 0;
        if (currentFile) {
            func_00145A5D(currentFile, 0, 0x8000);
            currentFile = 0;
        }
    }
    Entry_00038090 *entry;
    for (entry = entries; entry; entry = entry->next) {
        if (entry->key == key)
            break;
    }
    if (!entry)
        return;
    if (entry->sixth) {
        delete entry->sixth;
        entry->sixth = 0;
    }
    if (entry->fifth) {
        delete entry->fifth;
        entry->fifth = 0;
    }
    if (entry->fourth) {
        delete entry->fourth;
        entry->fourth = 0;
    }
    if (entry->third) {
        delete entry->third;
        entry->third = 0;
    }
    if (entry->second) {
        delete entry->second;
        entry->second = 0;
    }
    if (entry->parts) {
        for (unsigned int i = 0; i < entry->partCount; i++) {
            delete entry->parts[i];
        }
        delete entry->parts;
        entry->parts = 0;
    }
    if (entry->first) {
        delete entry->first;
        entry->first = 0;
    }
    if (entry->others) {
        for (unsigned int i = 0; i < entry->otherCount; i++) {
            data_00252790.func_0006E7B0(entry->others[i]);
        }
        delete entry->others;
        entry->others = 0;
    }
    if (entry->textures) {
        for (unsigned int i = 0; i < entry->textureCount; i++) {
            data_00252790.func_0006E7B0(entry->textures[i]);
        }
        delete entry->textures;
        entry->textures = 0;
    }
    if (entry->file) {
        func_00145A5D(entry->file, 0, 0x8000);
        entry->file = 0;
    }
    if (entry->resource)
        entry->resource->slot2();
    *entry->link = entry->next;
    if (entry->next)
        entry->next->link = entry->link;
    else
        tail = entry->link;
    delete entry;
}
