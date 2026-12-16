#ifndef INCLUDE_STARTSCREEN_DEFINES_STARTSCREENDEFINES_H_
#define INCLUDE_STARTSCREEN_DEFINES_STARTSCREENDEFINES_H_

// C system headers
#include <cstdint>
// C++ system headers
// Third-party headers
// Own headers
// Forward Declarations

// NOTE: "StartScreenDefines.h" is NOT created by Zhivko!

namespace startScreenDefines{

enum InternalDefines{
    START_GAME_BUTTON,
    CONTINUE_GAME_BUTTON,
    CONTINUE_SAVED_GAME_BUTTON,
    EXIT_BUTTON,
    BUTTONS_COUNT
};

} // end of startScreenDefines

enum class StartScreenButtonsType{
    START_CHESS,
    CONTINUE_CHESS,
    CONTINUE_SAVED_CHESS,
    EXIT,
    UNKNOWN
};

#endif // INCLUDE_STARTSCREEN_DEFINES_STARTSCREENDEFINES_H_