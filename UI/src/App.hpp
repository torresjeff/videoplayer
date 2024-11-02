#ifndef VIDEODECODING_APP_H
#define VIDEODECODING_APP_H

#include <SDL_events.h>

namespace ui {

// App manages the lifecycle of the SDL app. Polls for event, quits, etc.
class App {
public:
    App();
    virtual ~App();

    virtual void Run();

    void HandleDrawTexture(const SDL_Event &event) const;
};

}


#endif //VIDEODECODING_APP_H
