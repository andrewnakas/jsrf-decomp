struct Header_0006EA40;
struct Motion_0006EB20;

void __stdcall func_0006EA40(Header_0006EA40 *header);
void __stdcall func_0006EB20(Motion_0006EB20 *motion);

// One entry of a pack: where its block is, where the next entry is, and the block's size.
struct Entry_00031560 {
    int offset;
    int next;
    unsigned int size;
};

// A pack: how many entries, then the first entry at +0x10.
struct Pack_00031560 {
    int unknown_00;
    unsigned int count;
    char unknown_08[8];
    Entry_00031560 first;
};

// The skeleton block of a player model: a pointer at +0xb40 kept as an offset in the file.
struct Skeleton_00031560 {
    char unknown_000[0xb40];
    char *pointer;
};

// One link of the shape block (0x10 bytes): a pointer kept as an offset in the file.
struct Link_00031560 {
    char *pointer;
    char unknown_04[0xc];
};

// The shape block of a player model: its links at +0x904 (count at +0xaf0).
struct Shape_00031560 {
    char unknown_000[0x904];
    Link_00031560 links[0x1e];
    char unknown_ae4[0xc];
    unsigned int count;
};

// A loaded player (0x660 bytes): its file at +0x118 and the parts taken from it, then its links in a list.
struct Player_00032C70 {
    char unknown_000[0x118];
    void *file;
    Header_0006EA40 *headers[0x149];
    Skeleton_00031560 *skeleton;
    Shape_00031560 *shape;
    Motion_0006EB20 *motions[4];
    Player_00032C70 **link;
    Player_00032C70 *next;
};

// Object 7.
struct Object_000265A0 {
    void func_00031750(void *file, Player_00032C70 *player);
};

// Sets up a player from its file's four parts, as func_00031560 does for a player model: the skeleton (its pointer
// at +0xb40 made absolute), up to 0x149 headers (func_0006EA40), up to 4 motions past their 8-byte headers
// (func_0006EB20), and the shape (its links made absolute). Does not use `this`.
void Object_000265A0::func_00031750(void *file, Player_00032C70 *player)
{
    Pack_00031560 *data = (Pack_00031560 *)file;
    Entry_00031560 *entry = &data->first;
    for (unsigned int part = 0; part < data->count; part++) {
        switch (part) {
        case 0:
            if (entry->size) {
                Pack_00031560 *block = (Pack_00031560 *)((char *)data + entry->offset);
                if (block->first.size) {
                    // FAKEMATCH: the volatile read, here and in case 3, makes the offset a load of its own as in
                    // retail (`mov ecx, [eax + 0x10]; add eax, ecx` at 0x317AA and 0x318C4). It steers the registers
                    // of the whole loop: retail keeps the pack in ecx and the part counter in eax, the plain read
                    // swaps them.
                    int offset = *(volatile int *)&block->first.offset;
                    Skeleton_00031560 *skeleton = (Skeleton_00031560 *)((char *)block + offset);
                    player->skeleton = skeleton;
                    if (skeleton->pointer)
                        skeleton->pointer += (int)skeleton;
                }
            }
            break;
        case 1:
            if (entry->size) {
                Pack_00031560 *block = (Pack_00031560 *)((char *)data + entry->offset);
                Entry_00031560 *current = &block->first;
                for (unsigned int i = 0; i < block->count; i++) {
                    if (i >= 0x149)
                        break;
                    if (current->size) {
                        Header_0006EA40 *header = (Header_0006EA40 *)((char *)block + current->offset);
                        func_0006EA40(header);
                        player->headers[i] = header;
                    }
                    current = (Entry_00031560 *)((char *)block + current->next);
                }
            }
            break;
        case 2:
            if (entry->size) {
                Pack_00031560 *block = (Pack_00031560 *)((char *)data + entry->offset);
                Entry_00031560 *current = &block->first;
                for (unsigned int i = 0; i < block->count; i++) {
                    if (i >= 4)
                        break;
                    if (current->size) {
                        Motion_0006EB20 *motion = (Motion_0006EB20 *)((char *)block + current->offset + 8);
                        func_0006EB20(motion);
                        player->motions[i] = motion;
                    }
                    current = (Entry_00031560 *)((char *)block + current->next);
                }
            }
            break;
        case 3:
            if (entry->size) {
                Pack_00031560 *block = (Pack_00031560 *)((char *)data + entry->offset);
                if (block->first.size) {
                    // FAKEMATCH: a volatile read of the offset, as in case 0.
                    int offset = *(volatile int *)&block->first.offset;
                    Shape_00031560 *shape = (Shape_00031560 *)((char *)block + offset);
                    player->shape = shape;
                    if (shape->count) {
                        for (unsigned int i = 0; i < shape->count; i++) {
                            if (shape->links[i].pointer)
                                shape->links[i].pointer += (int)shape;
                        }
                    }
                }
            }
            break;
        }
        entry = (Entry_00031560 *)((char *)data + entry->next);
    }
}
