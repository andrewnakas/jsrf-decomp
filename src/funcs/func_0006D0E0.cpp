extern "C" char *strcpy(char *dst, const char *src);
extern "C" char *strcat(char *dst, const char *src);

int func_000FE620(int index);
void func_000FE5E0(int index);
void func_000FEA80(int kind, int first, int second, int sound, int flags);
void func_000FEAC0(int index, int value, int first, const char *text, int second, int third);

extern const int data_001CC300[6];
extern const char *data_0020C808[][0x2d];

struct Node {
    virtual ~Node();

    unsigned int flags;
    int id;
    unsigned int mask;
    float depth;
    int sortKey;
    char unknown_18[0xc];
    Node *parent;
    Node *child;
    Node *previous;
    Node *next;
    char unknown_34[0x10];
};

struct Record_0006D0E0 {
    char unknown_00[4];
    int current;
    unsigned int flags;
    int counts[10];
    int *kinds[5];
    int *altFlags[15];
    int **durations[5];
    const char *text;
};

struct Object_0006CEE0 : Node {
    char unknown_044[0x10];
    int third;
    int step;
    Record_0006D0E0 *record;
    int lineCount;
    const char **lines;
    int lineIndex;
    int pageIndex;
    int *sound;
    int pageTimer;
    int delay;
    char unknown_07c[0x48];
    int first;
    char unknown_0c8[0xa8];
    int active[6];

    int func_0006D0E0();
};

// Steps the dialogue sequence: counts down delay/page timers, advances lines via func_000FE5E0/func_000FEAC0 (and
// shows the speaker name banner via func_000FEA80 when enabled), returning 1 once all lines finish.
int Object_0006CEE0::func_0006D0E0()
{
    Record_0006D0E0 *rec = record;
    if (!sound) {
        return 1;
    }
    if (delay) {
        delay--;
        return 0;
    }
    int idx = lineIndex;
    if (idx < 0) {
        idx = 0;
    }
    if (idx >= rec->counts[rec->current]) {
        idx = rec->counts[rec->current] - 1;
    }
    int channel = data_001CC300[rec->kinds[rec->current][idx]];
    switch (func_000FE620(channel)) {
    case 0: {
        lineIndex++;
        if (lineIndex >= lineCount) {
            return 1;
        }
        pageIndex = 0;
        int nextChannel = data_001CC300[rec->kinds[rec->current][lineIndex]];
        if (nextChannel == 4 && rec->altFlags[rec->current][idx]) {
            nextChannel = 5;
        }
        if (!(record->flags & 2) && first >= 0 && sound[lineIndex] != 0x2c) {
            char buffer[256];
            strcpy(buffer, "$n");
            strcat(buffer, data_0020C808[record->current][sound[lineIndex]]);
            strcat(buffer, "$r$e$r");
            func_000FEA80(5, sound[lineIndex], 0, (int)buffer, 0);
            int i;
            for (i = 0; i < 6; i++) {
                if (data_001CC300[i] == 5) {
                    break;
                }
            }
            if (i < 6) {
                active[i] = 1;
            }
        }
        func_000FEAC0(nextChannel, sound[lineIndex], (int)rec->text, lines[lineIndex], first >= 0, third);
        int i;
        for (i = 0; i < 6; i++) {
            if (data_001CC300[i] == nextChannel) {
                break;
            }
        }
        if (i < 6) {
            active[i] = 1;
        }
        break;
    }
    case 1:
    case 3:
        if (first < 0) {
            if (!pageTimer) {
                pageTimer = record->durations[record->current][lineIndex][pageIndex];
            }
            if (--pageTimer <= 0) {
                func_000FE5E0(channel);
                pageIndex++;
            }
        }
        break;
    }
    return 0;
}
