#ifndef INCLUDE_GAME_PROXIES_GAMELOGICPROXY_H_
#define INCLUDE_GAME_PROXIES_GAMELOGICPROXY_H_
// C system headers
#include <cstdint>
// C++ system headers
// Third-party headers
// Own headers
// Forward Declarations


// NOTE: GameLogicProxy.h is NOT added by Zhivko

class GameLogicProxy {
public:
    virtual ~GameLogicProxy()=default;
    virtual void updateTurnCapTimer(const int64_t time)=0;
private:
};


#endif // INCLUDE_GAME_PROXIES_GAMELOGICPROXY_H_