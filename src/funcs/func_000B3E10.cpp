unsigned int func_0014C690(float value);

struct Key_000B45A0 {
    unsigned int time;
    float x;
    float y;
    float z;
};

struct Object_000B45A0 {
    int func_000B3E10(Key_000B45A0 *keys, float time, unsigned int lo, unsigned int hi);
};

// Recursively binary-searches keys[lo..hi] for the interval containing `time`, returning its lower key index or -1.
int Object_000B45A0::func_000B3E10(Key_000B45A0 *keys, float time, unsigned int lo, unsigned int hi)
{
    int result = -1;
    if ((float)keys[lo].time <= time && time <= (float)keys[hi].time) {
        if ((float)keys[lo].time <= time && time < (float)keys[lo + 1].time) {
            result = lo;
        } else if (time >= (float)keys[hi].time) {
            result = hi;
        } else {
            unsigned int mid = func_0014C690((float)(hi - lo) * 0.5f + (float)lo);
            result = func_000B3E10(keys, time, lo + 1, mid);
            if (result == -1) {
                result = func_000B3E10(keys, time, mid, hi);
            }
        }
    }
    return result;
}
