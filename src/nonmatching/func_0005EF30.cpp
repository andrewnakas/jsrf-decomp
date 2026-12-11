/* fuzzy: 99.0 */
double func_0017C61D(double value);
double func_0017C54F(double value);
unsigned int func_0014C690(float value);

struct Key_0005F060;

struct Motion_0005F060 {
    short unknown_00;
    short frames;
    Key_0005F060 *keys;
};

struct Sample_0005F060 {
    Key_0005F060 *keys;
    int first;
    int second;
    float blend;
    int unknown_10;
};

void func_0005E620(void *target, Key_0005F060 **keys, int frame, Sample_0005F060 *sample, Sample_0005F060 *other);

// As func_0005EAF0, but adds the two motions (func_0005E620): samples `second` at `secondTime` and `blend` at
// `blendTime` (the frames below and above the time, the upper one wrapping to 0 past the last frame, and the
// fraction between them) and adds them bone by bone into the keys of `first` (`firstTime` is passed on as its frame
// word).
void func_0005EF30(void *target, Motion_0005F060 *first, float firstTime, Motion_0005F060 *second, float secondTime,
                   Motion_0005F060 *blend, float blendTime)
{
    Sample_0005F060 secondSample;
    Sample_0005F060 blendSample;
    Key_0005F060 *firstKeys;

    int s1 = func_0014C690((float)func_0017C61D(secondTime));
    int s2 = func_0014C690((float)func_0017C54F(secondTime));
    if (s2 >= second->frames) {
        s2 = 0;
    }
    secondSample.keys = second->keys;
    secondSample.first = s1;
    secondSample.second = s2;
    secondSample.blend = secondTime - (float)(int)func_0014C690((float)func_0017C61D(secondTime));

    int b1 = func_0014C690((float)func_0017C61D(blendTime));
    int b2 = func_0014C690((float)func_0017C54F(blendTime));
    if (b2 >= blend->frames) {
        b2 = 0;
    }
    blendSample.keys = blend->keys;
    blendSample.first = b1;
    blendSample.second = b2;
    blendSample.blend = blendTime - (float)(int)func_0014C690((float)func_0017C61D(blendTime));

    firstKeys = first->keys;
    func_0005E620(target, &firstKeys, *(int *)&firstTime, &secondSample, &blendSample);
}
