int func_00106FB0(unsigned int id);
void func_00106F40(unsigned int id, int value);
void func_00106F10(unsigned int id, int value);
void func_00060C90();

struct Game {
    void func_000127C0(int index, unsigned int value);
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

// A racer's place record (0x34 bytes): its kind and the place it starts from (+0xc).
struct Place_00053270 {
    int kind;
    char unknown_04[8];
    int place[6];
    char unknown_24[0x10];
};

// A start entry of the level (0x2c bytes): the place at +0x8.
struct Start_00053270 {
    char unknown_00[8];
    int place[6];
    char unknown_20[0xc];
};

struct Level_00053270 {
    char unknown_00[0x3c];
    Start_00053270 *starts;
};

// Object 0xb: the racers' place records at +0x544.
struct Object_00053270 {
    char unknown_000[0x544];
    Place_00053270 places[1];
};

// What a racer's +0x8d8 names: its sound id at +0x23c.
struct Voice_00053270 {
    char unknown_000[0x23c];
    unsigned int id;
};

// Objects 0xc to 0x2b: their place slot (+0x8a4), mode (+0x8b4), holder (+0x8d4) and voice (+0x8d8).
struct Racer_00053270 {
    char unknown_000[0x8a4];
    int slot;
    char unknown_8a8[0xc];
    int mode;
    char unknown_8b8[0x1c];
    int holder;
    int voice;
};

// The player a racer is held by: its team at +0xca0.
struct Player_00053270 {
    char unknown_000[0xca0];
    int team;
};

// The stage: the first start entry to use (+0x18).
struct Stage_00053270 {
    char unknown_00[0x18];
    int start;
};

struct Object_0004ABA0 {
    char unknown_000[0x5c];
    int state;
    char unknown_060[0x8d8];
    Place_00053270 places[1];
    char unknown_96c[0x64c];
    Stage_00053270 *stage;
    char unknown_fbc[0x10];
    int teams[4];
    unsigned int teamCount;
    char unknown_fe0[0x60];
    Level_00053270 *level;

    void func_00052D10();
};

// State handler (table at 0x1F9888): counts active racers and unique teams, places racers on matching teams onto
// stage start slots (picking voice sounds 0xe/9 when counts match, else 0x14/0xb), and advances to state 0x47.
void Object_0004ABA0::func_00052D10()
{
    int seenTeams[4];
    unsigned int playerCount = 0;
    unsigned int uniqueTeams = 0;
    for (int id = 0xc; id <= 0x2b; id++) {
        Racer_00053270 *racer = (Racer_00053270 *)data_0022FCE0->func_000128C0(id);
        if (!racer)
            continue;
        Player_00053270 *player = (Player_00053270 *)data_0022FCE0->func_000128C0(racer->holder);
        if (!player)
            continue;
        playerCount++;
        unsigned int i;
        for (i = 0; i < uniqueTeams; i++) {
            if (seenTeams[i] == player->team)
                break;
        }
        if (i >= uniqueTeams) {
            seenTeams[uniqueTeams++] = i;
        }
    }
    int next = 0;
    for (int id = 0xc; id <= 0x2b; id++) {
        Racer_00053270 *racer = (Racer_00053270 *)data_0022FCE0->func_000128C0(id);
        if (!racer)
            continue;
        Player_00053270 *player = (Player_00053270 *)data_0022FCE0->func_000128C0(racer->holder);
        if (!player)
            continue;
        if (racer->mode == 0xb) {
            Voice_00053270 *voice = (Voice_00053270 *)data_0022FCE0->func_000128C0(racer->voice);
            if (voice && func_00106FB0(voice->id) >= 0)
                func_00106F40(voice->id, 8);
            continue;
        }
        unsigned int i;
        for (i = 0; i < teamCount; i++) {
            if (teams[i] == player->team)
                break;
        }
        if (i < teamCount) {
            int start = stage->start + next++;
            int slot = racer->slot;
            Object_00053270 *places = (Object_00053270 *)data_0022FCE0->func_000128C0(0xb);
            Place_00053270 *place = &this->places[slot];
            *place = places->places[slot];
            if (start >= 0) {
                Start_00053270 *entry = &level->starts[start];
                place->kind = 0xa;
                place->place[0] = entry->place[0];
                place->place[1] = entry->place[1];
                place->place[2] = entry->place[2];
                place->place[3] = entry->place[3];
                place->place[4] = entry->place[4];
                place->place[5] = entry->place[5];
            }
            data_0022FCE0->func_000127C0(slot + 0x6d, (int)place);
            data_0022FCE0->func_000127C0(slot + 0x8d, 0);
            Voice_00053270 *voice = (Voice_00053270 *)data_0022FCE0->func_000128C0(racer->voice);
            if (voice) {
                if (playerCount == uniqueTeams) {
                    func_00106F10(voice->id, 0xe);
                } else {
                    func_00106F10(voice->id, 0x14);
                }
            }
        } else {
            racer->mode = 0xc;
            Voice_00053270 *voice = (Voice_00053270 *)data_0022FCE0->func_000128C0(racer->voice);
            if (voice) {
                if (playerCount == uniqueTeams) {
                    func_00106F40(voice->id, 9);
                } else {
                    func_00106F40(voice->id, 0xb);
                }
            }
        }
    }
    func_00060C90();
    state = 0x47;
}
