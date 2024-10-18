#include <iostream>

#include <UI/Window.h>

int main() {
    Window w("Video player", 1024, 768);
    w.Poll();

    return 0;
}
