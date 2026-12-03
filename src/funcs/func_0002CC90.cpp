int __stdcall func_00145A5D(void *address, unsigned long size, unsigned long type);
int func_00118BA0(unsigned int id);

struct Object_0006E130 {
    void func_0006E7B0(int texture);
};

extern Object_0006E130 data_00252790;

// Something an entry owns with a virtual (deleting) destructor.
struct Part_0002CC90 {
    virtual ~Part_0002CC90();
};

// A loaded set (the entries of the list at +0x1724 and the one at +0x172c): its key, two lists of textures given
// back to data_00252790, three buffers, its parts, a file and its links.
struct Entry_0002C2D0 {
    int key;
    int *textures;
    unsigned int textureCount;
    int *others;
    unsigned int otherCount;
    void *first;
    char unknown_18[4];
    Part_0002CC90 **parts;
    unsigned int partCount;
    void *second;
    char unknown_28[4];
    void *third;
    char unknown_30[4];
    void *file;
    Entry_0002C2D0 **link;
    Entry_0002C2D0 *next;
};

// Object 7.
struct Object_000265A0 {
    char unknown_0000[0x1724];
    Entry_0002C2D0 *entries;
    Entry_0002C2D0 **tail;
    Entry_0002C2D0 *current;
    char unknown_1730[0xc];
    void *currentFile;

    void func_0002CC90(int key);
};

// Entry 8 of the table at 0x1EC2B0: frees the set at +0x172c (and the file at +0x173c), then the entry with `key`
// in the list at +0x1724: its buffers, parts, textures and file, runs func_00118BA0 (0x38) for key 1 and unlinks it.
void Object_000265A0::func_0002CC90(int key)
{
    if (current) {
        if (current->third) {
            delete current->third;
            current->third = 0;
        }
        if (current->second) {
            delete current->second;
            current->second = 0;
        }
        if (current->first) {
            delete current->first;
            current->first = 0;
        }
        if (current->parts) {
            for (unsigned int i = 0; i < current->partCount; i++) {
                delete current->parts[i];
            }
            delete current->parts;
            current->parts = 0;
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
        delete current;
        current = 0;
        if (currentFile) {
            func_00145A5D(currentFile, 0, 0x8000);
            currentFile = 0;
        }
    }
    Entry_0002C2D0 *entry;
    for (entry = entries; entry; entry = entry->next) {
        if (entry->key == key)
            break;
    }
    if (!entry)
        return;
    if (entry->third) {
        delete entry->third;
        entry->third = 0;
    }
    if (entry->second) {
        delete entry->second;
        entry->second = 0;
    }
    if (entry->first) {
        delete entry->first;
        entry->first = 0;
    }
    if (entry->parts) {
        for (unsigned int i = 0; i < entry->partCount; i++) {
            delete entry->parts[i];
        }
        delete entry->parts;
        entry->parts = 0;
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
    if (entry->key == 1)
        func_00118BA0(0x38);
    *entry->link = entry->next;
    if (entry->next)
        entry->next->link = entry->link;
    else
        tail = entry->link;
    delete entry;
}
