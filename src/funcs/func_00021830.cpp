extern "C" char *strcpy(char *destination, const char *source);
extern "C" char *strcat(char *destination, const char *source);

int func_0002ABC0(int id);
void func_000FE5E0(int line);
int func_000FE620(int line);
void func_000FEA80(int line, int text, int voice, int name, int flags);

// The line of each kind of message.
extern int data_001C4B90[];

// Per stage (20 bytes each): whether its messages show text.
struct Stage_00021830 {
    int text;
    char unknown_04[0x10];
};

extern Stage_00021830 data_001EC6A0[];

// The texts of the messages, 45 per set.
extern const char *data_0020C808[][0x2d];

// The block at +0xdc: per set (+0x8) the messages' count, kinds, flags, delays and waits.
struct State_00021830 {
    char unknown_000[0x8];
    int set;
    char unknown_00c[0xdc];
    unsigned int counts[5];
    int *texts;
    char unknown_100[0x10];
    int *kinds[5];
    int *alternates[5];
    int *delays[5];
    int **waits[5];
    char unknown_160[0x14];
    int voice;
    char unknown_178[0xc];
    char **names;
};

// Node child with the table at 0x1C4BA8.
struct Object_00022990 {
    char unknown_00[0x8c];
    int id;
    char unknown_90[0x20];
    int line;
    int repeat;
    char unknown_b8[0x24];
    State_00021830 *state;
    char unknown_e0[0x1c];
    int wait;
    int delay;
    int current;

    int func_00021830();
};

// Called by func_00023790: plays the stage's messages in turn (+0x104): waits out the delay (+0x100), shows the
// current one (func_000FEA80, with its text between "$n" and "$r$e$r" when the stage shows text) once the line is
// free (func_000FE620), and repeats it (func_000FE5E0) as often as it asks. Returns 1 once every message is done
// (or one is named "$e..."), else 0.
int Object_00022990::func_00021830()
{
    State_00021830 *block = state;
    char text[0x100];
    if (block->counts[block->set] <= 0)
        return 1;
    if (current >= (int)block->counts[block->set])
        return 1;
    if (delay) {
        delay--;
        return 0;
    }
    int index = current;
    if (index < 0)
        index = 0;
    if (index >= (int)block->counts[block->set])
        index = block->counts[block->set] - 1;
    line = data_001C4B90[block->kinds[block->set][index]];
    if (line == 4 && block->alternates[block->set][index])
        line = 5;
    int status = func_000FE620(line);
    switch (status) {
    case 1:
    case 3:
        if (wait <= 0) {
            wait = block->waits[block->set][current][repeat] - 1;
            if (wait < 0)
                wait = 0;
        }
        if (--wait > 0)
            break;
        func_000FE5E0(line);
        repeat++;
        if (status != 3)
            break;
        if (current + 1 < (int)block->counts[block->set])
            delay = state->delays[state->set][current + 1] - 1;
        else
            delay = 0;
        if (delay < 0)
            delay = 0;
        break;
    case 0: {
        current++;
        if (current >= (int)block->counts[block->set])
            return 1;
        repeat = 0;
        line = data_001C4B90[block->kinds[block->set][current]];
        if (line == 4 && block->alternates[block->set][current])
            line = 5;
        char *name = block->names[current];
        if (name[0] == '$' && name[1] == 'e')
            return 1;
        int message = block->texts[current];
        func_000FEA80(line, message, block->voice, (int)name, 0);
        if (data_001EC6A0[func_0002ABC0(id)].text) {
            strcpy(text, "$n");
            strcat(text, data_0020C808[block->set][message]);
            strcat(text, "$r$e$r");
            func_000FEA80(5, message, 0, (int)text, 0);
        }
        break;
    }
    }
    return 0;
}

