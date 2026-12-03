int __stdcall func_00145A5D(void *address, unsigned long size, unsigned long type);

struct Object_0006E130 {
    void func_0006E7B0(int texture);
};

extern Object_0006E130 data_00252790;

// Something an entry owns with a virtual (deleting) destructor.
struct Part_000273C0 {
    virtual ~Part_000273C0();
};

// A loaded set (the entries of the list at +0x161c and the one at +0x1624): its key, a buffer, two lists of textures
// given back to data_00252790, two buffers, two lists of parts, five buffers, a file and its links.
struct Entry_000273C0 {
    int key;
    void *first;
    char unknown_08[4];
    int *others;
    unsigned int otherCount;
    int *textures;
    unsigned int textureCount;
    void *second;
    char unknown_20[4];
    void *third;
    char unknown_28[4];
    Part_000273C0 **pieces;
    unsigned int pieceCount;
    Part_000273C0 **parts;
    unsigned int partCount;
    void *fourth;
    char unknown_40[4];
    void *fifth;
    char unknown_48[4];
    void *sixth;
    char unknown_50[4];
    void *seventh;
    char unknown_58[4];
    void *eighth;
    char unknown_60[4];
    void *file;
    Entry_000273C0 **link;
    Entry_000273C0 *next;
};

// Object 7.
struct Object_000265A0 {
    char unknown_0000[0x161c];
    Entry_000273C0 *entries;
    Entry_000273C0 **tail;
    Entry_000273C0 *current;
    char unknown_1628[0xc];
    void *currentFile;

    void func_000273C0(int key);
};

// Entry 5 of the table at 0x1EC290 (the counterpart of func_0002CC90 for the lists at +0x161c): frees the set at
// +0x1624 (and the file at +0x1634), then the entry with `key` in the list at +0x161c and unlinks it. The search never
// steps to the next entry (retail spins on the first one when its key differs), so the loop below keeps that.
void Object_000265A0::func_000273C0(int key)
{
    if (current) {
        if (current->eighth) {
            delete current->eighth;
            current->eighth = 0;
        }
        if (current->seventh) {
            delete current->seventh;
            current->seventh = 0;
        }
        if (current->sixth) {
            delete current->sixth;
            current->sixth = 0;
        }
        if (current->fifth) {
            delete current->fifth;
            current->fifth = 0;
        }
        if (current->parts) {
            for (unsigned int i = 0; i < current->partCount; i++) {
                delete current->parts[i];
            }
            delete current->parts;
            current->parts = 0;
        }
        if (current->pieces) {
            for (unsigned int i = 0; i < current->pieceCount; i++) {
                delete current->pieces[i];
            }
            delete current->pieces;
            current->pieces = 0;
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
        if (current->textures) {
            for (unsigned int i = 0; i < current->textureCount; i++) {
                data_00252790.func_0006E7B0(current->textures[i]);
            }
            delete current->textures;
            current->textures = 0;
        }
        if (current->others) {
            for (unsigned int i = 0; i < current->otherCount; i++) {
                data_00252790.func_0006E7B0(current->others[i]);
            }
            delete current->others;
            current->others = 0;
        }
        if (current->first) {
            delete current->first;
            current->first = 0;
        }
        if (current->file) {
            func_00145A5D(current->file, 0, 0x8000);
            current->file = 0;
        }
        delete current;
        current = 0;
        if (currentFile) {
            func_00145A5D(currentFile, 0, 0x8000);
            currentFile = 0;
        }
    }
    Entry_000273C0 *entry;
    for (entry = entries; entry; entry->next) {
        if (entry->key == key)
            break;
    }
    if (!entry)
        return;
    if (entry->eighth) {
        delete entry->eighth;
        entry->eighth = 0;
    }
    if (entry->seventh) {
        delete entry->seventh;
        entry->seventh = 0;
    }
    if (entry->sixth) {
        delete entry->sixth;
        entry->sixth = 0;
    }
    if (entry->fifth) {
        delete entry->fifth;
        entry->fifth = 0;
    }
    if (entry->parts) {
        for (unsigned int i = 0; i < entry->partCount; i++) {
            delete entry->parts[i];
        }
        delete entry->parts;
        entry->parts = 0;
    }
    if (entry->pieces) {
        for (unsigned int i = 0; i < entry->pieceCount; i++) {
            delete entry->pieces[i];
        }
        delete entry->pieces;
        entry->pieces = 0;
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
    if (entry->textures) {
        for (unsigned int i = 0; i < entry->textureCount; i++) {
            data_00252790.func_0006E7B0(entry->textures[i]);
        }
        delete entry->textures;
        entry->textures = 0;
    }
    if (entry->others) {
        for (unsigned int i = 0; i < entry->otherCount; i++) {
            data_00252790.func_0006E7B0(entry->others[i]);
        }
        delete entry->others;
        entry->others = 0;
    }
    if (entry->first) {
        delete entry->first;
        entry->first = 0;
    }
    if (entry->file) {
        func_00145A5D(entry->file, 0, 0x8000);
        entry->file = 0;
    }
    *entry->link = entry->next;
    if (entry->next)
        entry->next->link = entry->link;
    else
        tail = entry->link;
    delete entry;
}
