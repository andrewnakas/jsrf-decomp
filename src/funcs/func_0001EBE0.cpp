// The ranges of an entry: three lists of key ranges (count, low ends, high ends).
struct Ranges_0001EBE0 {
    char unknown_00[0x14];
    unsigned int count;
    char unknown_18[4];
    unsigned int *lows;
    unsigned int *highs;
    char unknown_24[0x34];
    unsigned int otherCount;
    char unknown_5c[4];
    unsigned int *otherLows;
    unsigned int *otherHighs;
    char unknown_68[0x18];
    unsigned int holdCount;
    unsigned int *holdLows;
    unsigned int *holdHighs;
};

struct Entry_0001EBE0 {
    char unknown_00[8];
    Ranges_0001EBE0 *ranges;
};

// Node child with the table at 0x1C4BA8 (destructor 0x22990).
struct Object_00022990 {
    char unknown_00[0xe0];
    Entry_0001EBE0 **entries;

    int func_0001EBE0(unsigned int index, int key, int extra, int *kind);
};

// Called by func_0001F340: the range of entry `index` that holds the key, from the hold list (+0x80, kind 1), the
// other list (+0x58, kind 2, only with `extra`) or the main list (+0x14, kind 0). Without one, the hold or main
// range that ended last before the key (a later hold range wins ties; kind 1 or 0), or main range 0.
int Object_00022990::func_0001EBE0(unsigned int index, int key, int extra, int *kind)
{
    Ranges_0001EBE0 *ranges = entries[index]->ranges;
    unsigned int i;
    for (i = 0; i < ranges->holdCount; i++) {
        if (ranges->holdLows[i] <= key && key <= ranges->holdHighs[i]) {
            *kind = 1;
            return i;
        }
    }
    if (extra) {
        for (i = 0; i < ranges->otherCount; i++) {
            if (ranges->otherLows[i] <= key && key <= ranges->otherHighs[i]) {
                *kind = 2;
                return i;
            }
        }
    }
    for (i = 0; i < ranges->count; i++) {
        if (ranges->lows[i] <= key && key <= ranges->highs[i]) {
            *kind = 0;
            return i;
        }
    }
    unsigned int holdEnd = 0;
    int hold = -1;
    for (i = 0; i < ranges->holdCount; i++) {
        int high = ranges->holdHighs[i];
        if (holdEnd < high && high <= key) {
            holdEnd = high;
            hold = i;
        }
    }
    int main = -1;
    unsigned int mainEnd = 0;
    for (i = 0; i < ranges->count; i++) {
        int high = ranges->highs[i];
        if (mainEnd < high && high <= key) {
            mainEnd = high;
            main = i;
        }
    }
    // FAKEMATCH: the one-pass loop emits no code; it makes the returns below leave a loop, so they are laid out after
    // the end of the function. Retail keeps the last `return main` first, with its own epilogue that the `jge` at
    // 0x1ECEE goes to (0x1ECF2), and the last of the returns below has a second copy (0x1ED4D). Without the loop the
    // `jge` goes to 0x1ED53, into one shared epilogue.
    for (int pass = 0; pass < 1; pass++) {
        if (hold < 0) {
            *kind = 0;
            break;
        }
        if (main < 0) {
            *kind = 1;
            return hold;
        }
        if (holdEnd >= mainEnd) {
            *kind = 1;
            return hold;
        }
        *kind = 0;
        return main;
    }
    if (main < 0) {
        main = 0;
    }
    return main;
}
