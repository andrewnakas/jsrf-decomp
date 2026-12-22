/* const: 0x30570 */
/* const: 0x34bc0 */
extern "C" void *__cdecl memset(void *destination, int value, unsigned int size);

extern unsigned int data_001EFD78[20];
extern unsigned int data_001EFDC8[40];

void func_00077400();

struct Pair_0003AED0 {
    int first;
    int second;
};

struct Entry_0003A690 {
    union {
        int value;
        float scale;
    };
    unsigned char rank;
    unsigned char bytes[3];
};

struct Save_0003B6F0 {
    int unknown_0000;
    char unknown_0004[8];
    int unknown_000c;
    int unknown_0010;
    int unknown_0014[0x10];
    int unknown_0054[0x10];
    int unknown_0094[0x10];
    unsigned int bitsA[8];
    unsigned int bitsB[8];
    unsigned int bitsC[8];
    int unknown_0134[0x10];
    Pair_0003AED0 pairs[0x10][0x50];
    float unknown_2974;
    float unknown_2978;
    int unknown_297c;
    char unknown_2980[0x74];
    int unknown_29f4;
    char unknown_29f8[0x20];
    int unknown_2a18[0x20];
    Entry_0003A690 entries[0x40][5];
    int unknown_3498;
    int unknown_349c;
    char unknown_34a0[0x68];
};

struct Object_00039BE0 {
    virtual ~Object_00039BE0();

    Save_0003B6F0 save;
    Save_0003B6F0 backup;
    int unknown_6a14[0x10];

    void func_0003AED0();
};

static inline unsigned int cellA(unsigned int row, unsigned int k) { for (int pass = 0; pass < 1; pass++) row += k + row * 4; return row; }
static inline unsigned int cellB(unsigned int row, unsigned int k) { unsigned int at = row; for (int pass = 0; pass < 1; pass++) at += k + row * 4; return at; }
static inline unsigned int cellC(unsigned int row, unsigned int k) { return row + (k + row * 4); }
static inline unsigned int cellD(unsigned int row, unsigned int k) { return row * 5 + k; }
static inline unsigned int cellE(unsigned int row, unsigned int k) { unsigned int at = k + row * 4; row += at; return row; }
// FAKEMATCH: a copy made in a one-pass loop keeps its own register. Retail copies the row and the 5 in the `row == 1`
// arm before it works on them (mov ebx, 5; sub ebx, ecx at 0x3B352, and add edi, ebp on the copy of the row at 0x3B35C,
// both reloaded at 0x3B365). Plain expressions become counters of their own.
static inline unsigned int kept(unsigned int value)
{
    unsigned int copy;
    for (int pass = 0; pass < 1; pass++)
        copy = value;
    return copy;
}

// Resets the save state to its defaults: clears it, sets the bits listed in data_001EFD78 (all three bit sets) and
// data_001EFDC8 (the first), fills the 16 x 80 pair table with -1, sets the options (0.85, 1.0, 1, 30) and the
// 16 x 4 x 5 record table (row 1 of each group counts 5 down, the others 0x30570 up by 0xE10; rank k), and runs
// func_00077400.
void Object_00039BE0::func_0003AED0()
{
    memset(&save, 0, sizeof(save));
    save.unknown_0000 = 0;
    save.unknown_000c = 0;
    save.unknown_0010 = 0x46;

    for (unsigned int i = 0; i < 0x10; i++) {
        unknown_6a14[i] = 0;
        save.unknown_0014[i] = 0;
        save.unknown_0054[i] = 0;
        save.unknown_0094[i] = 0;
    }

    for (unsigned int i = 0; i < 8; i++) {
        save.bitsA[i] = 0;
        save.bitsB[i] = 0;
        save.bitsC[i] = 0;
    }

    for (unsigned int i = 0; i < 20; i++) {
        unsigned int bit = data_001EFD78[i];
        unsigned int word = bit >> 5;
        unsigned int mask = 1u << (bit & 0x1f);
        save.bitsA[word] |= mask;
        save.bitsB[word] |= mask;
        save.bitsC[word] |= mask;
    }

    for (unsigned int i = 0; i < 40; i++) {
        unsigned int bit = data_001EFDC8[i];
        unsigned int word = bit >> 5;
        unsigned int mask = 1u << (bit & 0x1f);
        save.bitsA[word] |= mask;
    }

    for (unsigned int i = 0; i < 0x10; i++) {
        save.unknown_0134[i] = 0;
    }

    for (unsigned int i = 0; i < 0x10; i++) {
        for (unsigned int j = 0; j < 0x50; j++) {
            save.pairs[i][j].first = -1;
            save.pairs[i][j].second = -1;
        }
    }

    // FAKEMATCH: volatile, because retail writes and reads one stack slot for each value (0x3B2D3 to 0x3B2E7) and then
    // stores the two words from eax and ecx. A plain float gives two immediate stores.
    volatile float option = 0.85f;
    save.unknown_2974 = option;
    option = 1.0f;
    save.unknown_2978 = option;
    save.unknown_297c = 1;
    save.unknown_29f4 = 0x1e;
    for (unsigned int i = 0; i < 0x20; i++) {
        save.unknown_2a18[i] = 0;
    }

    for (unsigned int group = 0; group < 0x10; group++) {
        for (unsigned int row = 0; row < 4; row++) {
            for (unsigned int k = 0; k < 5; k++) {
                switch (row) {
                case 1:
                    save.entries[kept(group * 4) + 1][k].value = kept(5) - k;
                    break;
                default:
                    save.entries[group * 4 + row][k].value = 0x30570 + k * 0xe10;
                    break;
                }
                save.entries[group * 4 + row][k].rank = (unsigned char)k;
                save.entries[group * 4 + row][k].bytes[0] = 0;
                save.entries[group * 4 + row][k].bytes[1] = 0;
                save.entries[group * 4 + row][k].bytes[2] = 0;
            }
        }
    }
    func_00077400();
    save.unknown_3498 = 0;
    save.unknown_349c = 0;
}
