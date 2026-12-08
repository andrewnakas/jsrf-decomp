struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_00118CB0 {
    int func_001192E0(int group, int index, void *position);
};

struct Object_001379E0 {
    char unknown_000[0x44];
    int state;
    unsigned int buttons;
    int mode;
    int first;
    unsigned int second;
    unsigned int count;
    int kind;
    char unknown_060[0x238];
    unsigned int ports[4];
    char unknown_2a8[0x110];
    int joined[4];
    int leader;
    int partner;

    // Plays sound `index` of group 8 on object 4, when it exists.
    void playSound(int index)
    {
        Object_00118CB0 *sound = (Object_00118CB0 *)data_0022FCE0->func_000128C0(4);
        if (sound) {
            sound->func_001192E0(8, index, 0);
        }
    }

    void func_00139F40();
};

// Join screen: per port, drops a player whose controller went away, leaves on button 0xa
// (or resets everyone when that port had not joined), joins on button 5.
void Object_001379E0::func_00139F40()
{
    for (unsigned int port = 0; port < 4; port++) {
        if (joined[port] && !ports[port]) {
            joined[port] = 0;
            unsigned int left = --count;
            if ((mode == 0 && left < 2) || (mode == 1 && first == 1 && left < 1)) {
                state = 3;
            }
            playSound(2);
        } else {
            char pressed = buttons >> (port * 8);
            if (pressed & 0xa) {
                if (!joined[port]) {
                    state = 2;
                    for (int i = 0; i < 4; i++) {
                        joined[i] = 0;
                    }
                    leader = -1;
                    partner = -1;
                    count = 0;
                    kind = 0;
                    playSound(2);
                    return;
                }
                joined[port] = 0;
                unsigned int left = --count;
                if ((mode == 0 && left < 2) || (mode == 1 && first == 1 && left < 1)) {
                    state = 3;
                }
                if (leader == port) {
                    leader = partner;
                }
                partner = -1;
                playSound(2);
            } else if ((pressed & 5) && !joined[port]) {
                if (mode != 0 || second >= 6) {
                    if (count == 2) {
                        playSound(5);
                        continue;
                    }
                    if (leader == -1) {
                        leader = port;
                    } else {
                        partner = port;
                    }
                }
                joined[port] = 1;
                unsigned int total = ++count;
                if ((mode == 0 && total >= 2) || (mode == 1 && first == 1)) {
                    state = 4;
                }
                playSound(4);
            }
        }
    }
}
