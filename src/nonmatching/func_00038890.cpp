/* fuzzy: 83.7 */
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
    char unknown_08[0xa0];
    Motion_0006EB20 *motions[4];
    char *scenes[4];
    int unknown_c8;
    int changed;
    Talk_00038B90 *next;
    Talk_00038B90 *previous;
    char *buffer;
};

// Retail passes `data` in eax (custom convention, see the conv column); here it is an ordinary first parameter.
void func_00038530(void *data, Talk_00038B90 *talk, unsigned int kind);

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

// Loads the current talk event (+0x1578) a step at a time (+0x156c): its file from the table at 0x1EEB68 (read
// into the talk record by func_00038530 and freed), then TalkCam.bin into the record's buffer (+0xd8), whose four
// headers give the record its motions (+0xa8, each handed to func_0006EB20) and scenes (+0xb8). Step 9 stores the
// table value in +0xc8, clears +0xcc and returns 1; every other step returns 0.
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
