#ifndef GAME_GAME_H_
#define GAME_GAME_H_

// C system headers
#include <cstdint>
// C++ system headers
#include <unordered_map>
#include <functional>
// Third-party headers
// Own headers

#include "game/config/GameCfg.h"
#include "game/board/GameBoard.h"
#include "game/pieces/PieceHandler.h"
#include "game/logic/GameLogic.h"
#include "game/proxies/GameProxy.h"
#include "game/panels/PiecePromotionPanel.h"
#include "game/logic/InputInverter.h"
#include "manager_utils/drawing/Image.h"
#include "manager_utils/drawing/Fbo.h"
#include "game/animator/Animator.h" // NOT added by Zhivko

#include "game/buttons/QuitGameButton.h" // NOT added by Zhivko
#include "game/logScreen/LogScreen.h" // NOT added by Zhivko
#include "game/buttons/SaveGameButton.h" // NOT added by Zhivko

// Forward Declarations
class InputEvent;

class Game : public GameProxy {
public:
    int32_t init(const GameCfg& cfg, const std::function<void()>& showStartScreenCallBack);
    void deinit();
    void draw() const;
    void handleEvent(InputEvent& e);
    void show(); // Game::show() is NOT added by Zhivko
    void hide(); // Game::hide() is NOT added by Zhivko
    void startGame(); // Game::startGame() is NOT added by Zhivko
    void startPlayersTimer(); // Game::startPlayersTimer() is NOT added by Zhivko
    void resumeGame(); // Game::resumeGame() is NOT added by Zhivko
    void loadSavedGame(std::string filename); // Game::loadFile() is NOT added by Zhivko
private:
    // IMPORTANT write this down: "onGameTurnFinished()" can be called ONLY by someone who has the proxy...
    //... because the proxy has the method as a PUBLIC member!!!!
    void onGameTurnFinished() final;
    void onPawnPromotion() final;
    void promotePiece(PieceType pieceType) final;
    void onBoardAnimFinished() final;
    void setWidgetFlip(WidgetFlip flipType) final;

    void regenerateGameFbo();

    void correctInputEvent(InputEvent& e); // Game::correctInputEvent() is NOT added by Zhivko

    void castleTextShow() final; // Game::castleTextShow() is NOT added by Zhivko
    void castleTextHide() final; // Game::castleTextHide() is NOT added by Zhivko
    bool isGameBoardAnimatorActive() const final; // Game::isGameBoardAnimatorActive() method is NOT added by Zhivko
    bool isPromotionActive() const final; // Game::isPromotionActive() method is NOT added by Zhivko
    void setPieceMovementActive(bool isPieceMovementActive) final; // Game::setPieceMovementActive() method is NOT added by Zhivko
    bool isPieceMovementActive() const final; // Game::isPieceMovementActive() method is NOT added by Zhivko
    void setGameEndType(const GameEndType gameEndType) final; // Game::setGameEndType() method is NOT added by Zhivko
    GameEndType getGameEndType() const final; // Game::getGameEndType() method is NOT added by Zhivko
    void regenerateLogFbo(); // Game::regenerateLogFbo() is NOT added by Zhivko
    void showLogFbo(bool isVisible) final; // Game::showLogFbo() is NOT added by Zhivko
    void setPlayerTurn(const int32_t currPlayerId) final; // Game::setPlayerTurn() is NOT added by Zhivko

    // NOTE: think about grouping GameBoardAnimator, WinnerAnimator and PieceAnimator into one Animator classs
    GameBoard _gameBoard;
    PieceHandler _pieceHandler;
    GameLogic _gameLogic;
    PiecePromotionPanel _piecePromotionPanel;
    InputInverter _inputInverter;
    Fbo _gameFbo;
    LogScreen _logScreen;

    QuitGameButton _quitGameBtn; // NOT added by Zhivko
    Animator _animator; // NOT added by Zhivko
    Fbo _logFbo; // NOT added by Zhivko
    SaveGameButton _saveGameBtn; // NOT added by Zhivko

    bool _isPromotionActive=false; // a quick fix by Zhivko done in the last lecture 14
    bool _isGameHidden=true; // NOT added by Zhivko
    bool _isPieceMovementActive=false; // NOT added by Zhivko
    GameEndType _gameEndType=GameEndType::NONE; // NOT added by Zhivko
    std::function<void(std::ifstream&)> _resumeGameClb; //NOT added by Zhivko
    std::function<void(std::ifstream&)>_resumeLog; // NOT added by Zhivko

    // NOTE: write down !!!!
    // Code refactoring means : to distribute functionalities amongst different classes...
    // ... so that eventually we do not get source files that contain many, many lines of code
    
};


#endif // GAME_GAME_H_