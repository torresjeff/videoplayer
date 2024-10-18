#pragma once
#include <functional>

class Decoder {
public:
    Decoder();
    int initialize();
    int getState();

private:
    int mState = 0;
};