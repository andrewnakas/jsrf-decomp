double func_0017C61D(double value);
double func_0017C54F(double value);
unsigned int func_0014C690(float value);

struct Key_0005F060;

// A motion: its frame count at +0x2 and its keys at +0x4.
struct Motion_0005F060 {
    short unknown_00;
    short frames;
    Key_0005F060 *keys;
};

// A motion sampled at a time: its keys, the frames on either side of the time and how far between them.
struct Sample_0005F060 {
    Key_0005F060 *keys;
    int first;
    int second;
    float blend;
    int unknown_10;
};

int func_0005E7B0(void *target, int first, int second, int third, int fourth);

// func_0005E7B0 reads its last argument as a float.
typedef int (*Pose_0005EC20)(void *target, int first, int second, int third, float time);
void func_0005E480(void *target, Key_0005F060 **keys, int frame, Sample_0005F060 *sample, Sample_0005F060 *other,
                   float weight);

int func_0005EC20(void *target, int first, int second, int third, int fourth, Motion_0005F060 *blend, float blendTime,
                  float weight)
{
    for (;;)
    {
        if (weight == 0.0f)
        {
            float rest = *(float *)&fourth - (float)(int)func_0014C690((float)func_0017C61D(*(float *)&fourth));
            if (rest > 0.0f)
            {
                weight = rest;
                blendTime = (float)(int)func_0014C690((float)func_0017C54F(*(float *)&fourth));
                blend = (Motion_0005F060 *)third;
                *(float *)&fourth = (float)(int)func_0014C690((float)func_0017C61D(*(float *)&fourth));
            }
            else
            {
                return ((Pose_0005EC20)func_0005E7B0)(target, first, second, third,
                    (float)(int)func_0014C690((float)func_0017C61D(*(float *)&fourth)));
            }
        }
        else if (weight == 1.0f)
        {
            float rest = blendTime - (float)(int)func_0014C690((float)func_0017C61D(blendTime));
            if (rest > 0.0f)
            {
                weight = rest;
                float last = (float)(int)func_0014C690((float)func_0017C54F(blendTime));
                *(float *)&fourth = (float)(int)func_0014C690((float)func_0017C61D(blendTime));
                third = (int)blend;
                blendTime = last;
            }
            else
            {
                return ((Pose_0005EC20)func_0005E7B0)(target, first, second, (int)blend,
                    (float)(int)func_0014C690((float)func_0017C61D(blendTime)));
            }
        }
        else
        {
            Motion_0005F060 *motion = (Motion_0005F060 *)third;
            float time = *(float *)&fourth;
            Key_0005F060 *keys;
            Sample_0005F060 sample;
            Sample_0005F060 other;
            int low = func_0014C690((float)func_0017C61D(time));
            int high = func_0014C690((float)func_0017C54F(time));
            int frames = motion->frames;
            if (low >= frames)
            {
                low = 0;
            }
            if (high >= frames)
            {
                high = 0;
            }
            sample.keys = motion->keys;
            sample.first = low;
            sample.second = high;
            sample.blend = time - (float)(int)func_0014C690((float)func_0017C61D(time));
            low = func_0014C690((float)func_0017C61D(blendTime));
            high = func_0014C690((float)func_0017C54F(blendTime));
            frames = blend->frames;
            if (low >= frames)
            {
                low = 0;
            }
            if (high >= frames)
            {
                high = 0;
            }
            other.keys = blend->keys;
            other.first = low;
            other.second = high;
            other.blend = (blendTime - (float)(int)func_0014C690((float)func_0017C61D(blendTime)));
            keys = ((Motion_0005F060 *)first)->keys;
            func_0005E480(target, &keys, second, &sample, &other, weight);
            return 1;
        }
    }
}