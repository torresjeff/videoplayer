#include "Decoder/Decoder.h"

Decoder::Decoder() {}

int Decoder::initialize() {
    mState = 1;
    return mState;
}

int Decoder::getState() {
    return mState;
}

