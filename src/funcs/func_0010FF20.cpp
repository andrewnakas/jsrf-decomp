// One of the channels at 0xa0 (0x44 bytes each).
struct Channel_0010FD30 {
    int number;
    int state;
    int mode;
    int length;
    int value_10;
    int value_14;
    int value_18;
    char unknown_1c[4];
    int digits[2];
    int values[2];
    int ids[2];
    char unknown_38[0xc];
};

// A direct child of Node (constructor func_0010FD30, table 0x1D2580); slot 1 (func_001101E0) calls this.
struct Object_0010FD30 {
    char unknown_000[0x54];
    int count;
    char unknown_058[0x48];
    Channel_0010FD30 channels[5];

    void func_0010FF20();
};

void func_001087D0(int handle, unsigned int count, int *values, int value);

// Resets every channel: 1 at 0x10 and 0 at 0x18, 0x14 and 0xc; the number at 0x0 split into two digits at 0x20
// (func_001087D0), its length (digits from the end until a -1) counted at 0xc; both values (0x28) cleared, both ids
// (0x30) set to 1; mode 0 at 0x8.
void Object_0010FD30::func_0010FF20()
{
    for (int i = 0; i < count; i++) {
        Channel_0010FD30 *channel = &channels[i];
        // FAKEMATCH: a one-pass loop that assigns the first id to itself. It leaves no code but the pointer to
        // channels[i].ids that retail keeps in the frame and never reads for a call: `lea eax, [ebp+0xd0]` at 0x10FF35,
        // stored at 0x10FF42 and advanced by 0x44 for each channel.
        for (int k = 0; k < 1; k++) {
            channels[i].ids[k] = channels[i].ids[k];
        }
        channel->value_10 = 1;
        channel->value_18 = 0;
        channel->value_14 = 0;
        channel->length = 0;
        func_001087D0(channel->number, 2, channel->digits, 0);
        for (int j = 1; j >= 0; j--) {
            if (channel->digits[j] == -1) {
                break;
            }
            channel->length++;
        }
        func_001087D0(0, 2, channel->values, 0);
        func_001087D0(1, 2, channel->ids, 1);
        channels[i].mode = 0;
    }
}
