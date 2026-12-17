struct Entry_0003E830 {
    char unknown_000[0x98];
    unsigned int slots;
    char unknown_09c[8];
    unsigned int bits_a4;
    char unknown_0a8[4];
    unsigned int bits_ac;
    char unknown_0b0[0xc];
    unsigned int state;
    char unknown_0c0[4];
    int unknown_c4;
    char unknown_0c8[0x44];
    Entry_0003E830 *next;

    // The 3-bit slot `i` of the word at +0xa4, or of the one at +0xac when `second` is set.
    unsigned int slot(unsigned int i, int second)
    {
        if (second) {
            return bits_ac >> (i * 3) & 7;
        }
        return bits_a4 >> (i * 3) & 7;
    }
};

struct Object_0003E750 {
    char unknown_000[0x808];
    Entry_0003E830 *entries;

    int func_0003E760();
    int func_0003E7A0(int second);
};

// Counts the free entries in state 3 or later none of whose 3-bit slots (in the word at +0xa4, or at +0xac when
// `second` is set) is 7.
int Object_0003E750::func_0003E7A0(int second)
{
    int count = 0;
    for (Entry_0003E830 *entry = entries; entry; entry = entry->next) {
        if (!entry->unknown_c4 && entry->state >= 3) {
            unsigned int i;
            for (i = 0; i < entry->slots; i++) {
                if (entry->slot(i, second) == 7) {
                    break;
                }
            }
            if (i >= entry->slots) {
                count++;
            }
        }
    }
    return count;
}
