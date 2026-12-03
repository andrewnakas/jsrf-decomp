extern "C" void *memset(void *destination, int value, unsigned int size);
int func_00145CCB(char *buffer, const char *format, ...);
int __stdcall func_00145A5D(void *address, unsigned long size, unsigned long type);
char *func_00118650(int index);
int func_00119670(int first, int second);
void func_000243B0(void *address);

struct Game {
    int func_000127E0(int id);
};

extern Game *data_0022FCE0;

// The player model of each character (index by the character's low byte), the name of each player model's file
// (D:\Media\Player\<name>.bin), each character's own file name (<name>.bin / <name>.dat) and the file number of
// each character's motion (func_00118650).
extern int data_001EE658[];
extern const char *data_001EE718[];
extern const char *data_001EE5F8[];
extern int data_001EE6B8[];

// A loaded player model (0x550 bytes): its id, its users, its file and its links in the list at +0x1f0 of object 7.
struct Model_00032C70 {
    int id;
    int users;
    void *file;
    char unknown_00c[0x53c];
    Model_00032C70 **link;
    Model_00032C70 *next;
};

// A loaded player (0x660 bytes, from +0x1ec of object 7): in use, its character, whether it uses a shared model and which, whether the
// common motion and its own are loaded (and which), its file and its links in the list at +0x1e4 of object 7.
struct Player_00032C70 {
    int used;
    int unknown_004;
    int character;
    int shared;
    int model;
    int common;
    int motion;
    int motionFile;
    char unknown_020[0xf8];
    void *file;
    char unknown_11c[0x53c];
    Player_00032C70 **link;
    Player_00032C70 *next;
};

// Object 7.
struct Object_000265A0 {
    char unknown_000[0x1e4];
    Player_00032C70 *players;
    Player_00032C70 **tail;
    Player_00032C70 *player;
    Model_00032C70 *models;
    Model_00032C70 **modelTail;
    Model_00032C70 *model;
    unsigned int motionUsers[24];
    int step;
    int character;
    int unknown_264;
    void *file;
    unsigned int index;
    int unknown_270;
    unsigned int commonUsers;

    int func_00025400();
    int func_00025DD0(const char *path, void **data);
    Model_00032C70 *func_00031530(int id);
    void func_00031560(void *data, Model_00032C70 *model);
    void func_00031750(void *data, Player_00032C70 *player);
    void func_00031950(void *data, Player_00032C70 *player);
    int func_000320A0();
    int func_00032C70();
};

// Loads the players of the four player slots (func_000127E0 (0xd + slot) of the game, +0x26c) a step at a time
// (+0x25c), each like func_00032C70 but by the whole character number and freeing <name>.dat with func_000243B0;
// a character already in the list at +0x1e4 is only marked in use. Clears +0x270 and returns 1 once all four are
// done, else 0.
int Object_000265A0::func_000320A0()
{
    char path[0x104];
    switch (step) {
    case 0:
        {
            Model_00032C70 *found = func_00031530(data_001EE658[character]);
            if (found) {
                found->users++;
                player->shared = 1;
                player->model = data_001EE658[character];
                step = 3;
                break;
            }
        }
        model = new Model_00032C70;
        memset(model, 0, sizeof(Model_00032C70));
        step = 1;
    case 1:
        func_00145CCB(path, "D:\\Media\\Player\\%s.bin", data_001EE718[data_001EE658[character]]);
        if (!func_00025DD0(path, &model->file))
            break;
        step = 2;
    case 2:
        if (!func_00025400())
            break;
        func_00031560(model->file, model);
        model->users = 1;
        player->shared = 1;
        player->model = data_001EE658[character];
        model->link = modelTail;
        *modelTail = model;
        modelTail = &model->next;
        model->id = data_001EE658[character];
        model = 0;
        step = 3;
    case 3:
        func_00145CCB(path, "D:\\Media\\Player\\%s.bin", data_001EE5F8[character]);
        if (!func_00025DD0(path, &player->file))
            break;
        step = 4;
    case 4:
        if (!func_00025400())
            break;
        func_00031750(player->file, player);
        step = 5;
    case 5:
        func_00145CCB(path, "D:\\Media\\Player\\%s.dat", data_001EE5F8[character]);
        if (!func_00025DD0(path, &file))
            break;
        step = 6;
    case 6:
        if (!func_00025400())
            break;
        func_00031950(file, player);
        func_000243B0(file);
        file = 0;
        step = 7;
    case 7:
        if (commonUsers > 0) {
            commonUsers++;
            player->common = 1;
            step = 9;
            break;
        }
        if (!func_00025DD0(func_00118650(10), &file))
            break;
        step = 8;
    case 8:
        if (!func_00025400())
            break;
        func_00119670(10, (int)file);
        func_000243B0(file);
        file = 0;
        commonUsers++;
        player->common = 1;
        step = 9;
    case 9:
        if (motionUsers[character] > 0) {
            motionUsers[character]++;
            player->motion = 1;
            step = 11;
            break;
        }
        if (!func_00025DD0(func_00118650(data_001EE6B8[character]), &file))
            break;
        step = 10;
    case 10:
        if (!func_00025400())
            break;
        func_00119670(data_001EE6B8[character], (int)file);
        func_000243B0(file);
        file = 0;
        motionUsers[character]++;
        player->motion = 1;
        player->motionFile = data_001EE6B8[character];
        step = 11;
    case 11:
        player->link = tail;
        *tail = player;
        tail = &player->next;
        player->character = character;
        player = 0;
        step = 12;
        index++;
    case 12:
        for (; index < 4; index++) {
            int next = data_0022FCE0->func_000127E0(index + 0xd);
            if (next == -1)
                continue;
            Player_00032C70 *other;
            for (other = players; other; other = other->next) {
                if (other->character == next)
                    break;
            }
            if (other) {
                other->used = 1;
                continue;
            }
            character = next;
            player = new Player_00032C70;
            memset(player, 0, sizeof(Player_00032C70));
            player->used = 1;
            break;
        }
        if (index < 4) {
            step = 0;
            break;
        }
        step = 13;
    case 13:
        unknown_270 = 0;
        return 1;
    }
    return 0;
}
