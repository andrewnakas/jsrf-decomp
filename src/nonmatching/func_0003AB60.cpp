/* fuzzy: 66.2 */
unsigned int func_0014C2B0();

struct SaveHeader_0003AB60 {
    unsigned int checksums[8];
    signed char shifts[32];
    unsigned char bytePerm[8];
    unsigned char bitPerm[8];
};

struct Object_00039BE0 {
    virtual ~Object_00039BE0();

    unsigned char saveData[0x34a0];
    int blockA[5];
    int blockB[5];
    char unknown_34cc[0x3a8c];
    int srcBlockA[5];
    char unknown_6f6c[0x8c];
    int srcBlockB[5];

    void func_0003AB60(void *buffer);
};

// Packs and scrambles the 0x3510-byte save payload at +4 into `buffer`: copies the two 5-word
// blocks from +0x6f58/+0x6ff8 into +0x34a4/+0x34b8, generates random byte/bit permutations and
// per-slot bit rotations into the 0x50-byte header, scrambles every byte while accumulating
// 8 bit-count checksums, and writes the header at the front of `buffer`.
void Object_00039BE0::func_0003AB60(void *buffer)
{
    for (int j = 0; j < 5; j++) {
        blockA[j] = srcBlockA[j];
        blockB[j] = srcBlockB[j];
    }

    SaveHeader_0003AB60 header;
    for (int k = 0; k < 8; k++)
        header.checksums[k] = 0;

    unsigned int i;
    for (i = 0; i < 32; i++)
        header.shifts[i] = (signed char)func_0014C2B0();

    for (int m = 0; m < 8; m++) {
        header.bytePerm[m] = (unsigned char)m;
        header.bitPerm[m] = (unsigned char)m;
    }

    for (i = 0; i < 8; i++) {
        unsigned int swap = (func_0014C2B0() >> 8) & 7;
        unsigned char temp = header.bytePerm[i];
        header.bytePerm[i] = header.bytePerm[swap];
        header.bytePerm[swap] = temp;
    }

    for (i = 0; i < 8; i++) {
        unsigned int swap = (func_0014C2B0() >> 8) & 7;
        unsigned char temp = header.bitPerm[i];
        header.bitPerm[i] = header.bitPerm[swap];
        header.bitPerm[swap] = temp;
    }

    unsigned char *outBytes = (unsigned char *)buffer;
    for (i = 0; i < 0x3510; i++) {
        unsigned int srcIndex = (i >> 3) * 8 + header.bytePerm[i & 7];
        unsigned int value = srcIndex < 0x3510 ? saveData[srcIndex] : 0;

        unsigned int permuted = 0;
        for (int b = 0; b < 8; b++)
            permuted |= ((value >> b) & 1) << header.bitPerm[b];

        signed char shift = header.shifts[srcIndex & 0x1f];
        unsigned int amount = (shift < 0 ? -shift : shift) & 7;
        unsigned int rotated;
        if (shift < 0)
            rotated = ((permuted << (8 - amount)) & 0xff) | (permuted >> amount);
        else
            rotated = (permuted >> (8 - amount)) | ((permuted << amount) & 0xff);

        for (int b = 0; b < 8; b++) {
            if (rotated & (1 << b))
                header.checksums[i & 7]++;
        }

        outBytes[i + 0x50] = (unsigned char)rotated;
    }

    *(SaveHeader_0003AB60 *)buffer = header;
}
