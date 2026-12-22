unsigned int func_0014C2B0();

// The header of a scrambled save (0x50 bytes): the number of set bits for each of the eight byte lanes, a rotation
// for each of 32 places, the lane order and the bit order.
struct Header_0003AB60 {
    int counts[8];
    signed char rotations[0x20];
    unsigned char order[8];
    unsigned char bits[8];
};

// A scrambled save: the header and 0x3510 bytes.
struct File_0003AB60 {
    Header_0003AB60 header;
    unsigned char data[0x3510];
};

// The saved state: 0x3508 bytes from +0x4; two small tables at +0x34a0 and +0x34b4 of it.
struct Save_0003AB60 {
    char unknown_0000[0x34a0];
    int first[5];
    int second[5];
    char unknown_34c8[0x40];
};

struct Object_00039BE0 {
    virtual ~Object_00039BE0();

    Save_0003AB60 save;
    char unknown_350c[0x3a4c];
    int first[5];
    char unknown_6f6c[0x8c];
    int second[5];

    void func_0003AB60(File_0003AB60 *file);
};

// Scrambles the state into a save (the reverse of func_0003A920): takes the two small tables from +0x6f58 / +0x6ff8,
// draws 32 random rotations and shuffles the lane and bit orders (func_0014C2B0). Byte i of the file is byte
// order[i & 7] of group i / 8 of the state (0 past its end) with its bits reordered and rotated by the place's
// rotation (right when negative); the set bits of each lane are counted into the header.
void Object_00039BE0::func_0003AB60(File_0003AB60 *file)
{
    unsigned int i;
    unsigned char *data = file->data;
    for (i = 0; i < 5; i++) {
        save.first[i] = first[i];
        save.second[i] = second[i];
    }
    Header_0003AB60 header;
    for (i = 0; i < 8; i++)
        header.counts[i] = 0;
    for (i = 0; i < 0x20; i++)
        header.rotations[i] = func_0014C2B0();
    for (i = 0; i < 8; i++) {
        header.order[i] = i;
        header.bits[i] = i;
    }
    for (i = 0; i < 8; i++) {
        unsigned int j = (func_0014C2B0() >> 8) & 7;
        unsigned char swap = header.order[i];
        header.order[i] = header.order[j];
        header.order[j] = swap;
    }
    for (i = 0; i < 8; i++) {
        unsigned int j = (func_0014C2B0() >> 8) & 7;
        unsigned char swap = header.bits[i];
        header.bits[i] = header.bits[j];
        header.bits[j] = swap;
    }
    unsigned char *bytes = (unsigned char *)&save;
    for (i = 0; i < 0x3510; i++) {
        unsigned int lane = i & 7;
        unsigned int place = header.order[lane] + (i >> 3) * 8;
        unsigned int value;
        if (place < 0x3510)
            value = bytes[place];
        else
            value = 0;
        unsigned int result = 0;
        for (unsigned int bit = 0; bit < 8; bit++)
            result |= ((value >> bit) & 1) << header.bits[bit];
        signed char rotation = header.rotations[place & 0x1f];
        int shift = (rotation < 0 ? -rotation : rotation) & 7;
        unsigned int rotated;
        if (rotation < 0)
            rotated = ((result << (8 - shift)) & 0xff) | (result >> shift);
        else
            rotated = (result >> (8 - shift)) | ((result << shift) & 0xff);
        for (unsigned int bit = 0; bit < 8; bit++) {
            if (rotated & (1 << bit))
                header.counts[lane]++;
        }
        data[i] = rotated;
    }
    file->header = header;
}
