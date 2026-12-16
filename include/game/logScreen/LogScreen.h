#ifndef INCLUDE_GAME_LOGSCREEN_LOGSCREEN_H_
#define INCLUDE_GAME_LOGSCREEN_LOGSCREEN_H_

#endif // INCLUDE_GAME_LOGSCREEN_LOGSCREEN_H_

// C system headers
#include <cstdint>
// C++ system headers
#include <list>
#include <utility>
#include <functional>
#include <iosfwd>
#include <fstream>
// Third-party headers
// Own headers
#include "manager_utils/drawing/Text.h"
#include "manager_utils/drawing/Image.h"
// Forward declarations
class PieceHandlerProxy;
class GameProxy;
class Fbo;
class InputEvent;

// Note: "LogScreen.h" is NOT added by Zhivko 

class LogScreen {
public:
    int32_t init(PieceHandlerProxy* pieceHandlerProxy, GameProxy* gameProxy,
                    const int32_t fontId,int32_t rsrcId,std::function<void(std::ofstream&)>& funcClb,std::function<void(std::ifstream&)>& resumeLogClb);
    void deinit();
    void draw() const;
    void update(int32_t playerId);
    void drawOnFbo(Fbo& fbo);
    void handleEvent(const InputEvent& e);
private:
    void savePiecesState(std::ofstream& outputFile) const;
    void loadPiecesState(std::ifstream& inputFile);
    Text _logScreenNote;
    std::pair<Text,Text> _logScreenTitle;
    Image _logScreenBckg;
    std::list<Text> _movedPieces;
    const size_t logSizeLimit=10;
    int32_t _fontId;
    PieceHandlerProxy* _pieceHandlerProxy;
    GameProxy* _gameProxy;
    Text _separator;
    static size_t _counter;
    static size_t _counterMissedWhitesTurns;
    static size_t _counterMissedBlacksTurns;
    bool _isLogScreenVisible=false;
};