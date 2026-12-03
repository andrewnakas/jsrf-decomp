int __stdcall func_00145A5D(void *address, unsigned long size, unsigned long type);
int func_00118BA0(unsigned int id);

struct Object_0006E130 {
    void func_0006E7B0(int texture);
};

extern Object_0006E130 data_00252790;

// Something a set owns with a virtual (deleting) destructor.
struct Part_000332F0 {
    virtual ~Part_000332F0();
};

// A file block several sets share (list at +0x1f0): its key, how many sets hold it, the data, its links.
struct Shared_000332F0 {
    int key;
    int count;
    void *data;
    char unknown_0c[0x53c];
    Shared_000332F0 **link;
    Shared_000332F0 *next;
};

// A loaded set (the entries of the list at +0x1e4 and the one at +0x1ec): whether it is kept, whether it is in
// use, its key and id, its shared block, two counters it takes part in, its textures, buffers and parts, a file.
struct Entry_000332F0 {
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
    Part_000332F0 *parts[13];
    void *buffer;
    Part_000332F0 *part;
    void *otherBuffer;
    Part_000332F0 *otherPart;
    void *moreBuffers[10];
    Part_000332F0 *moreParts[10];
    void *file;
    char unknown_11c[0x53c];
    Entry_000332F0 **link;
    Entry_000332F0 *next;
};

// What +0x1f8 points at: a file block at +0x8.
struct Block_000332F0 {
    char unknown_00[8];
    void *data;
};

// Object 7.
struct Object_000265A0 {
    char unknown_0000[0x1e4];
    Entry_000332F0 *entries;
    Entry_000332F0 **tail;
    Entry_000332F0 *current;
    Shared_000332F0 *shareds;
    Shared_000332F0 **sharedTail;
    Block_000332F0 *block;
    int groups[0x1b];
    void *currentFile;
    char unknown_026c[8];
    int counted;

    void func_000332F0(int id);
};

// Entry 0 of the table at 0x1EC290: frees the block at +0x1f8 and the set at +0x1ec (its shared block when no other
// set holds it, its file, textures, buffers and parts; the counters at +0x274 and +0x1fc of its id run
// func_00118BA0 when they reach 0) and the file at +0x268. Then the entry with `id` in use in the list at +0x1e4: a
// kept one is only marked unused, any other is freed the same way and unlinked.
void Object_000265A0::func_000332F0(int id)
{
    if (block) {
        if (block->data)
            func_00145A5D(block->data, 0, 0x8000);
        delete block;
        block = 0;
    }
    if (current) {
        if (current->shareKey) {
            Shared_000332F0 *shared;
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
            groups[current->id & 0xff]--;
            if (groups[current->id & 0xff] == 0)
                func_00118BA0(current->sound);
        }
        delete current;
        current = 0;
    }
    if (currentFile) {
        func_00145A5D(currentFile, 0, 0x8000);
        currentFile = 0;
    }
    Entry_000332F0 *next;
    for (Entry_000332F0 *entry = entries; entry; entry = next) {
        next = entry->next;
        if (entry->id != id || !entry->used)
            continue;
        if (entry->kept) {
            entry->used = 0;
            return;
        }
        if (entry->shareKey) {
            Shared_000332F0 *shared;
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
            groups[entry->id & 0xff]--;
            if (groups[entry->id & 0xff] == 0)
                func_00118BA0(entry->sound);
        }
        *entry->link = entry->next;
        if (entry->next)
            entry->next->link = entry->link;
        else
            tail = entry->link;
        delete entry;
        return;
    }
}
