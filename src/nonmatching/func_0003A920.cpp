/* fuzzy: 79.4 */
// Not matching: the aligned scratch block gives retail's ebp frame, but retail also shifts it (lea ebp, [esp - 0x74]),
// which the pinned compiler does not do in a function that uses aligned data. That shift is the only difference left:
// it changes the offset in every access to a local.
// The header of a scrambled save (0x50 bytes): the expected number of set bits for each of the eight byte lanes,
// a rotation for each of 32 places, the lane order and the bit order.
struct Header_0003A920 {
    int counts[8];
    signed char rotations[0x20];
    unsigned char order[8];
    unsigned char bits[8];
};

// A scrambled save: the header and 0x3510 bytes.
struct File_0003A920 {
    Header_0003A920 header;
    unsigned char data[0x3510];
};

extern __declspec(align(16)) unsigned char data_00231D40[];

// The saved state: 0x3508 bytes from +0x4; two small tables at +0x34a0 and +0x34b4 of it.
struct Save_0003A920 {
    char unknown_0000[0x34a0];
    int first[5];
    int second[5];
    char unknown_34c8[0x40];
};

struct Object_00039BE0 {
    virtual ~Object_00039BE0();

    Save_0003A920 save;
    char unknown_350c[0x3a4c];
    int first[5];
    char unknown_6f6c[0x8c];
    int second[5];

    int func_0003A920(File_0003A920 *file);
};

// Called by func_00067940: unscrambles a save into 0x231D40. Byte i goes to lane order[i & 7] of group i / 8, rotated
// by the place's rotation (left when negative) and its bits reordered; the set bits of each lane are counted. When the
// counts differ from the header's, returns 1; otherwise takes the state from 0x231D40 (and copies its two small
// tables to +0x6f58 / +0x6ff8) and returns 0.
int Object_00039BE0::func_0003A920(File_0003A920 *file)
{
    unsigned char *data = file->data;
    Header_0003A920 header = file->header;
    int counts[8];
    unsigned int i;
    for (i = 0; i < 8; i++)
        counts[i] = 0;
    for (i = 0; i < 0x3510; i++) {
        unsigned int lane = i & 7;
        unsigned int place = header.order[lane] + (i >> 3) * 8;
        unsigned int value = data[i];
        for (unsigned int bit = 0; bit < 8; bit++) {
            if (value & (1 << bit))
                counts[lane]++;
        }
        signed char rotation = header.rotations[place & 0x1f];
        int shift = (rotation < 0 ? -rotation : rotation) & 7;
        unsigned int rotated;
        if (rotation < 0)
            rotated = (value >> (8 - shift)) | ((value << shift) & 0xff);
        else
            rotated = ((value << (8 - shift)) & 0xff) | (value >> shift);
        unsigned int result = 0;
        for (unsigned int bit = 0; bit < 8; bit++)
            result = (result << 1) | ((rotated >> header.bits[7 - bit]) & 1);
        if (place < 0x3510)
            data_00231D40[place] = result;
    }
    for (i = 0; i < 8; i++) {
        if (counts[i] != header.counts[i])
            return 1;
    }
    save = *(Save_0003A920 *)data_00231D40;
    for (i = 0; i < 5; i++) {
        first[i] = save.first[i];
        second[i] = save.second[i];
    }
    return 0;
}
