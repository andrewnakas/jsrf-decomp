extern "C" void *memset(void *destination, int value, unsigned int size);
int func_00145CCB(char *buffer, const char *format, ...);
int __stdcall func_00145A5D(void *address, unsigned long size, unsigned long type);
char *func_00118650(int index);
int func_00119670(int first, int second);
void func_000243B0(void *address);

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

// A loaded player (from +0x1ec of object 7): its character, whether it uses a shared model and which, whether the
// common motion and its own are loaded (and which), its file and its links in the list at +0x1e4 of object 7.
struct Player_00032C70 {
    char unknown_000[8];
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
    char unknown_000[0x1e8];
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
    char unknown_26c[8];
    unsigned int commonUsers;

    int func_00025400();
    int func_00025DD0(const char *path, void **data);
    Model_00032C70 *func_00031530(int id);
    void func_00031560(void *data, Model_00032C70 *model);
    void func_00031750(void *data, Player_00032C70 *player);
    void func_00031950(void *data, Player_00032C70 *player);
    int func_00032C70();
};

// Loads the player of the character at +0x260 a step at a time (+0x25c): its player model (shared with other
// players through the list at +0x1f0 when already loaded; else D:\Media\Player\<model>.bin, func_00031560), its own
// <name>.bin (func_00031750) and <name>.dat (func_00031950, then freed), the common motion (file 10) and the
// character's motion (func_00118650, func_00119670), each loaded once and counted; then appends the player to the
// list at +0x1e4. Returns 1 once done, else 0.
int Object_000265A0::func_00032C70()
{
    char path[0x104];
    switch (step) {
    case 0:
        if (character & 0x100) {
            player->shared = 0;
            player->model = -1;
            step = 3;
            break;
        }
        {
            Model_00032C70 *found = func_00031530(data_001EE658[character & 0xff]);
            if (found) {
                found->users++;
                player->shared = 1;
                player->model = data_001EE658[character & 0xff];
                step = 3;
                break;
            }
        }
        model = new Model_00032C70;
        memset(model, 0, sizeof(Model_00032C70));
        step = 1;
    case 1:
        func_00145CCB(path, "D:\\Media\\Player\\%s.bin", data_001EE718[data_001EE658[character & 0xff]]);
        if (!func_00025DD0(path, &model->file))
            break;
        step = 2;
    case 2:
        if (!func_00025400())
            break;
        func_00031560(model->file, model);
        model->users = 1;
        player->shared = 1;
        player->model = data_001EE658[character & 0xff];
        model->link = modelTail;
        *modelTail = model;
        modelTail = &model->next;
        model->id = data_001EE658[character & 0xff];
        model = 0;
        step = 3;
    case 3:
        func_00145CCB(path, "D:\\Media\\Player\\%s.bin", data_001EE5F8[character & 0xff]);
        if (!func_00025DD0(path, &player->file))
            break;
        step = 4;
    case 4:
        if (!func_00025400())
            break;
        func_00031750(player->file, player);
        step = 5;
    case 5:
        func_00145CCB(path, "D:\\Media\\Player\\%s.dat", data_001EE5F8[character & 0xff]);
        if (!func_00025DD0(path, &file))
            break;
        step = 6;
    case 6:
        if (!func_00025400())
            break;
        func_00031950(file, player);
        func_00145A5D(file, 0, 0x8000);
        step = 8;
    case 8:
        if (commonUsers > 0) {
            commonUsers++;
            player->common = 1;
            step = 10;
            break;
        }
        if (!func_00025DD0(func_00118650(10), &file))
            break;
        step = 9;
    case 9:
        if (!func_00025400())
            break;
        func_00119670(10, (int)file);
        func_000243B0(file);
        commonUsers++;
        file = 0;
        player->common = 1;
        step = 10;
    case 10:
        if (motionUsers[character & 0xff] > 0) {
            motionUsers[character & 0xff]++;
            player->motion = 1;
            step = 7;
            break;
        }
        if (!func_00025DD0(func_00118650(data_001EE6B8[character & 0xff]), &file))
            break;
        step = 11;
    case 11:
        if (!func_00025400())
            break;
        func_00119670(data_001EE6B8[character & 0xff], (int)file);
        func_000243B0(file);
        file = 0;
        motionUsers[character & 0xff]++;
        player->motion = 1;
        player->motionFile = data_001EE6B8[character & 0xff];
        step = 7;
    case 7:
        player->link = tail;
        *tail = player;
        tail = &player->next;
        player->character = character;
        player = 0;
        step = 12;
    case 12:
        return 1;
    }
    return 0;
}
