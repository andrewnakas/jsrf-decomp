// One of the channels at 0x9c (0x44 bytes each).
struct Channel_0010FFD0 {
    int key;
    int number;
    int state;
    unsigned int timer;
    int length;
    int place;
    int digit;
    int carry;
    float fade;
    int digits[2];
    int values[2];
    int next[2];
    char unknown_3c[8];
};

// A direct child of Node (constructor func_0010FD30, table 0x1D2580); slot 1 (func_001101E0) calls this.
struct Object_0010FD30 {
    char unknown_000[0x9c];
    Channel_0010FFD0 channels[5];

    void func_0010FFD0(int index);
};

extern float data_001F8B34;

void func_001087D0(int value, unsigned int count, int *digits, int fill);

// Steps one channel (skipped with key -1 or in state 3): the fade at 0x20 follows the timer at 0xc (0.2 x
// data_001F8B34 per frame); every 5 frames the digit at 0x18 advances (wrapping past 9 into the carry at 0x1c) and
// is written into both value digits at 0x2c, with the next digit at 0x34 (func_001087D0). With a carry and the digit
// equal to the target digit at the place at 0x14, the place moves left (state 3 once past the first); the digits
// right of the place are settled to the target, and next digits equal to their value are hidden (-1).
void Object_0010FD30::func_0010FFD0(int index)
{
    if (channels[index].key == -1 || channels[index].state == 3) {
        return;
    }
    channels[index].timer++;
    channels[index].fade = (channels[index].timer * 0.2f) * data_001F8B34;
    if (channels[index].timer < 5) {
        return;
    }
    channels[index].fade = 0.0f;
    channels[index].timer = 0;
    if (++channels[index].digit > 9) {
        channels[index].digit = 0;
        channels[index].carry++;
    }
    func_001087D0(channels[index].digit, 2, channels[index].values, channels[index].digit);
    int following = (channels[index].digit + 1) % 10;
    func_001087D0(following, 2, channels[index].next, following);
    if (channels[index].carry > 0 && channels[index].digit == channels[index].digits[channels[index].place]) {
        if (channels[index].place < 0) {
            channels[index].place = 0;
            channels[index].state = 3;
        }
        channels[index].carry = 0;
        channels[index].place--;
    }
    for (int i = 1; i >= channels[index].place + 1; i--) {
        channels[index].values[i] = channels[index].digits[i];
        channels[index].next[i] = channels[index].digits[i];
    }
    for (int j = 0; j < 2; j++) {
        if (channels[index].next[j] == channels[index].values[j]) {
            channels[index].next[j] = -1;
        }
    }
}
