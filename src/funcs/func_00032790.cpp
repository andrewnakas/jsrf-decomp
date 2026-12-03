int __stdcall func_00145A5D(void *address, unsigned long size, unsigned long type);
int func_00118BA0(unsigned int id);

struct Object_0006E130 {
    void func_0006E7B0(int texture);
};

extern Object_0006E130 data_00252790;

// Something a set owns with a virtual (deleting) destructor.
struct Part_00032790 {
    virtual ~Part_00032790();
};

// A file block several sets share (list at +0x1f0): its key, how many sets hold it, the data, its links.
struct Shared_00032790 {
    int key;
    int count;
    void *data;
    char unknown_0c[0x53c];
    Shared_00032790 **link;
    Shared_00032790 *next;
};

// A loaded set (the entries of the list at +0x1e4 and the one at +0x1ec): whether it is kept, whether it is in
// use, its key and id, its shared block, two counters it takes part in, its textures, buffers and parts, a file.
struct Entry_00032790 {
    int kept;
    int used;
    int id;
    int shareKey;
    int share;
    int counted;
    int grouped;
    unsigned int sound;
    int texture;
    int textures[10];
    unsigned int textureCount;
    void *buffers[13];
    Part_00032790 *parts[13];
    void *buffer;
    Part_00032790 *part;
    void *otherBuffer;
    Part_00032790 *otherPart;
    void *moreBuffers[10];
    Part_00032790 *moreParts[10];
    void *file;
    char unknown_11c[0x53c];
    Entry_00032790 **link;
    Entry_00032790 *next;
};

// What +0x1f8 points at: a file block at +0x8.
struct Block_00032790 {
    char unknown_00[8];
    void *data;
};

// Object 7.
struct Object_000265A0 {
    char unknown_0000[0x1e4];
    Entry_00032790 *entries;
    Entry_00032790 **tail;
    Entry_00032790 *current;
    Shared_00032790 *shareds;
    Shared_00032790 **sharedTail;
    Block_00032790 *block;
    int groups[0x1b];
    void *currentFile;
    char unknown_026c[4];
    int currentCount;
    int counted;

    void func_00032790(int unused);
};

// The member at 0x1EC28C (the counterpart of func_000332F0 that empties the list): frees the block at +0x1f8, the
// set at +0x1ec (clearing +0x270) and the file at +0x268 as func_000332F0 does, then every marked entry of the list
// at +0x1e4: one still in use only loses its mark, any other is freed and unlinked. The argument is not used.
void Object_000265A0::func_00032790(int unused)
{
    if (block) {
        if (block->data)
            func_00145A5D(block->data, 0, 0x8000);
        delete block;
        block = 0;
    }
    if (current) {
        if (current->shareKey) {
            Shared_00032790 *shared;
            for (shared = shareds; shared; shared = shared->next) {
                if (shared->key == current->share)
                    break;
            }
            if (shared && --shared->count <= 0) {
                func_00145A5D(shared->data, 0, 0x8000);
                *shared->link = shared->next;
                if (shared->next)
                    shared->next->link = shared->link;
                else
                    sharedTail = shared->link;
                delete shared;
            }
        }
        if (current->file)
            func_00145A5D(current->file, 0, 0x8000);
        if (current->texture)
            data_00252790.func_0006E7B0(current->texture);
        unsigned int i;
        for (i = 0; i < current->textureCount; i++) {
            if (current->textures[i])
                data_00252790.func_0006E7B0(current->textures[i]);
        }
        for (i = 0; i < 13; i++) {
            if (current->buffers[i])
                delete current->buffers[i];
            if (current->parts[i])
            delete current->parts[i];
        }
        if (current->buffer)
            delete current->buffer;
        delete current->part;
        if (current->otherBuffer)
            delete current->otherBuffer;
        delete current->otherPart;
        for (i = 0; i < 10; i++) {
            if (current->moreBuffers[i])
                delete current->moreBuffers[i];
            if (current->moreParts[i])
            delete current->moreParts[i];
        }
        if (current->counted && --counted == 0)
            func_00118BA0(10);
        if (current->grouped) {
            groups[current->id]--;
            if (groups[current->id] == 0)
                func_00118BA0(current->sound);
        }
        delete current;
        current = 0;
        currentCount = 0;
    }
    if (currentFile) {
        func_00145A5D(currentFile, 0, 0x8000);
        currentFile = 0;
    }
    Entry_00032790 *next;
    for (Entry_00032790 *entry = entries; entry; entry = next) {
        next = entry->next;
        if (!entry->kept)
            continue;
        if (entry->used) {
            entry->kept = 0;
            continue;
        }
        if (entry->shareKey) {
            Shared_00032790 *shared;
            for (shared = shareds; shared; shared = shared->next) {
                if (shared->key == entry->share)
                    break;
            }
            if (shared && --shared->count <= 0) {
                func_00145A5D(shared->data, 0, 0x8000);
                *shared->link = shared->next;
                if (shared->next)
                    shared->next->link = shared->link;
                else
                    sharedTail = shared->link;
                delete shared;
            }
        }
        if (entry->file)
            func_00145A5D(entry->file, 0, 0x8000);
        if (entry->texture)
            data_00252790.func_0006E7B0(entry->texture);
        unsigned int i;
        for (i = 0; i < entry->textureCount; i++) {
            if (entry->textures[i])
                data_00252790.func_0006E7B0(entry->textures[i]);
        }
        for (i = 0; i < 13; i++) {
            if (entry->buffers[i])
                delete entry->buffers[i];
            if (entry->parts[i])
                delete entry->parts[i];
        }
        if (entry->buffer)
            delete entry->buffer;
        delete entry->part;
        if (entry->otherBuffer)
            delete entry->otherBuffer;
        delete entry->otherPart;
        for (i = 0; i < 10; i++) {
            if (entry->moreBuffers[i])
                delete entry->moreBuffers[i];
            if (entry->moreParts[i])
                delete entry->moreParts[i];
        }
        if (entry->counted && --counted == 0)
            func_00118BA0(10);
        if (entry->grouped) {
            groups[entry->id]--;
            if (groups[entry->id] == 0)
                func_00118BA0(entry->sound);
        }
        *entry->link = entry->next;
        if (entry->next)
            entry->next->link = entry->link;
        else
            tail = entry->link;
        delete entry;
    }
}
