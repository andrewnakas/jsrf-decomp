struct Rect_002588A0 {
    int left;
    int top;
    int right;
    int bottom;
};

extern float data_0022174C[2];
extern float data_00221754[4];
extern Rect_002588A0 data_002588A0[4];

// Builds four rectangles in a column: left at data_0022174C[0], right 24 past data_0022174C[1], each 26 high from
// its top in data_00221754.
void func_0018C810()
{
    data_002588A0[0].left = (int)data_0022174C[0];
    data_002588A0[0].top = (int)data_00221754[0];
    data_002588A0[0].right = (int)(data_0022174C[1] + 24.0f);
    data_002588A0[0].bottom = (int)(data_00221754[0] + 26.0f);
    data_002588A0[1].left = (int)data_0022174C[0];
    data_002588A0[1].top = (int)data_00221754[1];
    data_002588A0[1].right = (int)(data_0022174C[1] + 24.0f);
    data_002588A0[1].bottom = (int)(data_00221754[1] + 26.0f);
    data_002588A0[2].left = (int)data_0022174C[0];
    data_002588A0[2].top = (int)data_00221754[2];
    data_002588A0[2].right = (int)(data_0022174C[1] + 24.0f);
    data_002588A0[2].bottom = (int)(data_00221754[2] + 26.0f);
    data_002588A0[3].left = (int)data_0022174C[0];
    data_002588A0[3].top = (int)data_00221754[3];
    data_002588A0[3].right = (int)(data_0022174C[1] + 24.0f);
    data_002588A0[3].bottom = (int)(data_00221754[3] + 26.0f);
}
