/* fuzzy: 91.0 */
extern "C" void *__cdecl memcpy(void *destination, const void *source, unsigned int size);
extern "C" char *strcpy(char *destination, const char *source);
extern "C" char *strcat(char *destination, const char *source);

struct Motion_0006EB20;

void __stdcall func_0006EB20(Motion_0006EB20 *motion);
int __stdcall func_00145A5D(void *address, unsigned long size, unsigned long type);
int func_00038860(int id);

// A loaded talk event of the list at +0x1584 (next at +0xd0, previous at +0xd4).
struct Talk_00038B90 {
    int key;
    int kind;
    int unknown_08;
    unsigned int counts[5];
    int *first[5];
    int *second[5];
    int *third[5];
    unsigned int *fourth[5];
    int *fifth[5];
    int **tables[5];
    int unknown_98;
    int unknown_9c;
    int unknown_a0;
    char **entries;
    Motion_0006EB20 *motions[4];
    char *scenes[4];
    int unknown_c8;
    int changed;
    Talk_00038B90 *next;
    Talk_00038B90 *previous;
    char *buffer;
};

// func_00038530's only caller is func_00038890 below (xbx callsites 0x38530: one call, at 0x38984); no data holds
// its address. Written static with its caller in view, VC7 passes `data` in eax as retail does, and its body
// compiles byte for byte (xbx diff 0x38530 on this source: MATCH). It stays out of src/funcs until
// func_00038890 matches too (one family, one PR).
static void func_00038530(void *data, Talk_00038B90 *talk, unsigned int kind);

// The table at 0x1EEB68: an id, a file name under D:\Media\Event\TalkEvent\ and a value (12 bytes each).
struct Entry_38860 {
    int id;
    const char *name;
    int value;
};

extern Entry_38860 data_001EEB68[];

// Object 7.
struct Object_000265A0 {
    char unknown_0000[0x74c];
    int unknown_74c;
    void *file;
    char unknown_0754[0xe18];
    int step;
    char unknown_1570[0x8];
    int current;
    int unknown_157c;
    int unknown_1580;
    Talk_00038B90 *talks;

    int func_00025400();
    int func_00025DD0(const char *path, void **data);
    int func_00038890();
};

// Reads a talk event file into `talk` for `kind`: two words (+0x9c, +0xa0), a word stored at +0x98 and then
// replaced by 4 for kind 0 or 2 otherwise, a word (+0x08) and the five counts (+0x0c); then for each count k the
// arrays +0x5c, +0x20, +0x34, +0x48 and +0x70 of counts[k] words, and the tables +0x84 (counts[k] arrays of
// +0x5c[k][j] words). The strings follow, each ended by "$r": the groups of the kinds before `kind` are skipped,
// and the entries of `kind` (+0xa4) are copied out with a terminating zero.
static void func_00038530(void *data, Talk_00038B90 *talk, unsigned int kind)
{
    int *p = (int *)data;
    talk->kind = kind;
    talk->unknown_9c = *p++;
    talk->unknown_a0 = *p++;
    talk->unknown_98 = *p++;
    if (kind == 0)
        talk->unknown_98 = 4;
    else
        talk->unknown_98 = 2;
    talk->unknown_08 = *p++;
    int k;
    for (k = 0; k < 5; k++)
        talk->counts[k] = *p++;
    unsigned int j;
    for (k = 0; k < 5; k++) {
        if (talk->counts[k] > 0) {
            talk->fourth[k] = (unsigned int *)operator new(talk->counts[k] * 4);
            for (j = 0; j < talk->counts[k]; j++)
                talk->fourth[k][j] = *p++;
        }
    }
    for (k = 0; k < 5; k++) {
        if (talk->counts[k] > 0) {
            talk->first[k] = (int *)operator new(talk->counts[k] * 4);
            for (j = 0; j < talk->counts[k]; j++)
                talk->first[k][j] = *p++;
        }
    }
    for (k = 0; k < 5; k++) {
        if (talk->counts[k] > 0) {
            talk->second[k] = (int *)operator new(talk->counts[k] * 4);
            for (j = 0; j < talk->counts[k]; j++)
                talk->second[k][j] = *p++;
        }
    }
    for (k = 0; k < 5; k++) {
        if (talk->counts[k] > 0) {
            talk->third[k] = (int *)operator new(talk->counts[k] * 4);
            for (j = 0; j < talk->counts[k]; j++)
                talk->third[k][j] = *p++;
        }
    }
    for (k = 0; k < 5; k++) {
        if (talk->counts[k] > 0) {
            talk->fifth[k] = (int *)operator new(talk->counts[k] * 4);
            for (j = 0; j < talk->counts[k]; j++)
                talk->fifth[k][j] = *p++;
        }
    }
    for (k = 0; k < 5; k++) {
        if (talk->counts[k] > 0) {
            talk->tables[k] = (int **)operator new(talk->counts[k] * 4);
            for (j = 0; j < talk->counts[k]; j++) {
                talk->tables[k][j] = (int *)operator new(talk->fourth[k][j] * 4);
                for (unsigned int m = 0; m < talk->fourth[k][j]; m++)
                    talk->tables[k][j][m] = *p++;
            }
        }
    }
    char *start = (char *)p;
    for (unsigned int group = 0; group < kind; group++) {
        for (j = 0; j < talk->counts[group]; j++) {
            for (unsigned int m = 0; m < talk->fourth[group][j]; m++) {
                while (start[0] != '$' || start[1] != 'r')
                    start++;
                start += 2;
            }
        }
    }
    char *end = start;
    talk->entries = (char **)operator new(talk->counts[kind] * 4);
    for (j = 0; j < talk->counts[kind]; j++) {
        unsigned int m = 0;
        for (;; end++) {
            if (end[0] == '$' && end[1] == 'r') {
                end += 2;
                if (++m >= talk->fourth[kind][j])
                    break;
            }
        }
        unsigned int size = end - start + 1;
        talk->entries[j] = (char *)operator new(size);
        memcpy(talk->entries[j], start, size);
        talk->entries[j][size - 1] = 0;
        start = end;
    }
}

// Loads the current talk event (+0x1578) a step at a time (+0x156c): its file from the table at 0x1EEB68 (read
// into the talk record by func_00038530 and freed), then TalkCam.bin into the record's buffer (+0xd8), whose four
// headers give the record its motions (+0xa8, each handed to func_0006EB20) and scenes (+0xb8). Step 9 stores the
// table value in +0xc8, clears +0xcc and returns 1; every other step returns 0.
// Left: one byte in the camera loop, retail loads the motion back as `mov ecx, [eax + edi]` (0x38A45), ours
// `[edi + eax]`. With a byte-offset loop variable (`*(int **)((char *)*link + off)`) the load takes retail's
// order but both stores turn to `[ecx + edi]`.
int Object_000265A0::func_00038890()
{
    Talk_00038B90 **link = &talks;
    while (*link && (*link)->key != current)
        link = &(*link)->next;
    switch (step) {
    case 0: {
        const char *name = data_001EEB68[func_00038860(current)].name;
        if (!name) {
            step = 2;
            return 0;
        }
        char path[0x104];
        strcpy(path, "D:\\Media\\Event\\TalkEvent\\");
        strcat(path, name);
        if (func_00025DD0(path, &file))
            step = 1;
        break;
    }
    case 1:
        if (func_00025400()) {
            func_00038530(file, *link, unknown_74c);
            func_00145A5D(file, 0, 0x8000);
            file = 0;
            step = 2;
            return 0;
        }
        break;
    case 2:
        unknown_1580 = 0;
        unknown_157c = 2;
        step = 3;
        return 0;
    case 3:
        if (func_00025DD0("D:\\Media\\Event\\TalkEvent\\TalkCam.bin", (void **)&(*link)->buffer)) {
            step = 4;
            return 0;
        }
        break;
    case 4:
        if (func_00025400()) {
            int *header = (int *)((*link)->buffer + 0x10);
            for (int i = 0; i < 4; i++) {
                int *base = header;
                header += 8;
                (*link)->motions[i] = (Motion_0006EB20 *)(header + 6);
                func_0006EB20((*link)->motions[i]);
                int *scene = (int *)((*link)->buffer + header[1] + *base);
                (*link)->scenes[i] = (char *)(scene + 6);
                header = (int *)((*link)->buffer + scene[1] + *base);
            }
            step = 9;
            return 0;
        }
        break;
    case 9:
        (*link)->unknown_c8 = data_001EEB68[func_00038860(current)].value;
        (*link)->changed = 0;
        return 1;
    }
    return 0;
}
