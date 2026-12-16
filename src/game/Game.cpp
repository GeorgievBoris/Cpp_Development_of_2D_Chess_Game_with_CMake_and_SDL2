// Corresponding header
#include "game/Game.h"
// C system headers
// C++ system headers
#include <iostream>
#include <iosfwd>
// Third-party headers
// Own headers
#include "sdl_utils/InputEvent.h"
#include "utils/drawing/Color.h"
#include "game/defines/ChessDefines.h"

extern const int32_t GAME_X_POS_SHIFT;
extern const int32_t GAME_Y_POS_SHIFT;

int32_t Game::init(const GameCfg& cfg, const std::function<void()>& showStartScreenCb){
    if(EXIT_SUCCESS!=_gameBoard.init(cfg.chessBoardRsrcId, cfg.targetsRsrcId,
                                            cfg.moveTilesRsrcId, cfg.blinkTargetTimerId, cfg.blinkEnPassantTimerId, cfg.blinkTileCastlingTimerId)){
        std::cerr<<"_gameBoard.init() failed"<<std::endl;
        return EXIT_FAILURE;
    }

    if(EXIT_SUCCESS!=_pieceHandler.init(static_cast<GameBoardProxy*>(&_gameBoard), static_cast<GameProxy*>(this),
                                            cfg.whitePiecesRsrcId, cfg.blackPiecesRsrcId,
                                            cfg.whitePiecesHalvesRsrcId,cfg.blackPiecesHalvesRsrcId,
                                            cfg.movePieceTimerId, cfg.movePieceHalvesTimerId,_resumeGameClb)){

        std::cerr<<"_pieceHandler.init() failed"<<std::endl;
        return EXIT_FAILURE;
    }

    if(EXIT_SUCCESS!=_gameLogic.init(static_cast<PieceHandlerProxy*>(&_pieceHandler),cfg.playerTurnCapTimerId, cfg.playerTurnCapTextTimerId, 
                                        cfg.blinkTextCastlingTimerId, cfg.textFontId, cfg.quitGameButtonRsrcId)){

        // this particular if statement is NOT added by Zhivko
        std::cerr<<"_gameLogic.init() failed"<<std::endl;
        return EXIT_FAILURE;
    }

    if(EXIT_SUCCESS!=_piecePromotionPanel.init(cfg.piecePromotionPanelCfg,
                                                                static_cast<GameProxy*>(this))){
        std::cerr<<"_piecePromotionPanel.init() failed"<<std::endl;
        return EXIT_FAILURE;
    }

    if(EXIT_SUCCESS!=_quitGameBtn.init(cfg.quitGameButtonRsrcId,showStartScreenCb,
                                        [&](){_gameLogic.stopPlayersTimer();})){
        // NOT added by Zhivko
        std::cerr<<"_quitGameBtn.init() failed"<<std::endl;
        return EXIT_FAILURE;
    }

    _gameFbo.create(cfg.piecePromotionPanelCfg.gameBoardWidth, cfg.piecePromotionPanelCfg.gameBoardHeight,
                                    Point::ZERO, Colors::FULL_TRANSPARENT);
    _gameFbo.activateAlphaModulation();
    Game::regenerateGameFbo();

    if(EXIT_SUCCESS!=_inputInverter.init(cfg.piecePromotionPanelCfg.gameBoardWidth,
                                            cfg.piecePromotionPanelCfg.gameBoardHeight)){
        std::cerr<<"_inputInverter.init() failed"<<std::endl;
        return EXIT_FAILURE;
    }

    if(EXIT_SUCCESS!=_animator.init(static_cast<PieceHandlerProxy*>(&_pieceHandler),static_cast<GameProxy*>(this),_gameFbo,
                                                showStartScreenCb, cfg.winnerNextAnimTimerId, cfg.winnerAnimEndTimerId,cfg.gameFboRotTimerId,
                                                cfg.winnerStarRsrcId,cfg.fireworksRsrcId, cfg.winnerMedalRsrcId, cfg.targetsRsrcId,
                                                cfg.textFontId,cfg.windowWidth,cfg.windowHeight)){ 
        // NOT added by Zhivko
        std::cerr<<"_winnerAnimator.init() failed"<<std::endl;
        return EXIT_FAILURE;
    }
    
    std::function<void(std::ofstream&)> logScreenClb;
    if(EXIT_SUCCESS!=_logScreen.init(static_cast<PieceHandlerProxy*>(&_pieceHandler),static_cast<GameProxy*>(this),
                                        cfg.textFontId,cfg.logScreenRsrcId,logScreenClb,_resumeLog)){
        std::cerr<<"_logScreen.init() failed"<<std::endl;
        return EXIT_FAILURE;
    }

    _logFbo.create(cfg.logScreenWidth,cfg.logScreenHeight,{1025,80},Colors::FULL_TRANSPARENT);
    _logFbo.activateAlphaModulation();
    Game::regenerateLogFbo();

    if(EXIT_SUCCESS!=_saveGameBtn.init(cfg.saveGameButtonRsrcId,static_cast<PieceHandlerProxy*>(&_pieceHandler),
                                        logScreenClb,static_cast<GameLogicProxy*>(&_gameLogic))){
        std::cerr<<"_saveGameBtn::init() failed"<<std::endl;
        return EXIT_FAILURE;
    }

    Game::hide(); // NOT added by Zhivko

    return EXIT_SUCCESS;
}

void Game::deinit(){
    // _gameFbo.destroy();
}

void Game::draw() const{

    if(_isGameHidden){ // NOT added by Zhivko
        return; // NOT added by Zhivko
    }
    
    if(_animator.isGameBoardAnimatorActive()){
        _gameBoard.drawGameBoardOnly();
    }
    _gameFbo.draw();
    _gameBoard.draw();
    if(_piecePromotionPanel.isActive()){
        _piecePromotionPanel.draw();
    }
    _gameLogic.draw(); // NOT added by Zhivko

    _quitGameBtn.draw(); // NOT added by Zhivko
    _pieceHandler.draw(); // NOT added by Zhivko
    if(GameEndType::NONE!=_gameEndType){ // NOT added by Zhivko
        _animator.draw(); // NOT added by Zhivko
    }
    _logFbo.draw(); // NOT added by Zhivko
    _logScreen.draw(); // NOT added by Zhivko
    _saveGameBtn.draw(); //NOT added by Zhivko
}

void Game::handleEvent(InputEvent& e){    

    if(!_gameLogic.isTimerActive()){ // NOT added by Zhivko
        if(!_piecePromotionPanel.isActive()){ // NOT added by Zhivko
            if(GameEndType::NONE==_gameEndType){
                return;
            }         
        }
    }

    if(!_quitGameBtn.isInputUnlocked()){ // NOT added by Zhivko
        return;
    }

    _quitGameBtn.handleEvent(e); // NOT added by Zhivko
    _saveGameBtn.handleEvent(e); // NOT added by Zhivko

    if(GameEndType::NONE!=_gameEndType){ // NOT added by Zhivko
        return;
    }   
    
    if(_piecePromotionPanel.isActive()){
        _piecePromotionPanel.handleEvent(e);
        return;
    }

    correctInputEvent(e); // NOT added by Zhivko

    _inputInverter.invertEvent(e);

    _pieceHandler.handleEvent(e);
    _logScreen.handleEvent(e); // NOT added by Zhivko
}

void Game::show(){ // Game::show() method is NOT added by Zhivko
    _isGameHidden=false;
    _gameFbo.show();
    _gameBoard.show();
    _quitGameBtn.show();
    _saveGameBtn.show();
    _piecePromotionPanel.show();
}

void Game::hide(){ // Game::hide() method is NOT added by Zhivko
    _isGameHidden=true;
    _gameFbo.hide();
    _gameBoard.hide();
    _quitGameBtn.hide();
    _saveGameBtn.hide();
    _piecePromotionPanel.hide();
    _animator.deactivate();
}


void Game::startGame(){ // Game::start() method is NOT added by Zhivko
    Game::show();

    constexpr int32_t initialTargetRotation=0; // degrees
    if(_animator.getGameBoardTargetRotation()==initialTargetRotation){
        return;
    }    

    if(EXIT_SUCCESS!=_pieceHandler.restart()){
        std::cerr<<"PieceHandler::restart() failed. The game cannot be restarted."<<std::endl;
        return;
    }
    
    _piecePromotionPanel.restart();
    _inputInverter.restart(); 
    _gameLogic.restart();
    _gameBoard.restart();
    _animator.restart();
    _logScreen.deinit();
    _isPromotionActive=false;
    _gameEndType=GameEndType::NONE;
    _isPieceMovementActive=false;
    Game::regenerateLogFbo();
}

void Game::startPlayersTimer(){ // method Game::startPlayersTimer() is NOT added by Zhivko
    _gameLogic.startPlayersTimer();
}

void Game::loadSavedGame(std::string filename){
    std::ifstream inputFile;
    inputFile.open(filename);

    _resumeGameClb(inputFile);
    _resumeLog(inputFile);
    inputFile.close();
    _animator.resume(_gameLogic.getActivePlayerId());

    Game::regenerateLogFbo();
    Game::show();
}

void Game::resumeGame(){
    if(_quitGameBtn.isInputUnlocked()){
        return;
    }
    
    Game::show();
    return;
}

void Game::onGameTurnFinished(){
    if(_isPromotionActive){
        return; // this "if" statement and the "return" are NOT added by Zhivko
    }
    _animator.startGameBoardAnim(_gameLogic.getActivePlayerId());
}

void Game::onPawnPromotion(){
    _isPromotionActive=true; // a quick fix by Zhivko done in the last lecture 14
    _piecePromotionPanel.activate(_gameLogic.getActivePlayerId());
}

void Game::promotePiece(PieceType pieceType){    
    _pieceHandler.promotePiece(pieceType);
    _isPromotionActive=false; // a quick fix by Zhivko done in the last lecture 14
    _animator.startGameBoardAnim(_gameLogic.getActivePlayerId()); // NOT added by Zhivko
}

void Game::onBoardAnimFinished(){
    if(_isPromotionActive){
        // a quick fix by Zhivko done in the last lecture 14
        return;
    }
    
    if(GameEndType::NONE!=_gameEndType){ // NOT added by Zhivko
        _animator.activateGameEndAnims(_gameLogic.getActivePlayerId(),_gameEndType,_gameBoard.getWidgetFlip());
        Game::regenerateGameFbo();
        return;
    }

    _logScreen.update(_gameLogic.getActivePlayerId());   
    Game::regenerateLogFbo();
    _gameLogic.finishTurn();
    _pieceHandler.setCurrentPlayerId(_gameLogic.getActivePlayerId());
    _gameLogic.startPlayersTimer(); // NOT added by Zhivko
}

void Game::setWidgetFlip(WidgetFlip flipType){
    _pieceHandler.setWidgetFlip(flipType);
    _inputInverter.setBoardFlipType(flipType);
    _gameBoard.setWidgetFlip(flipType); // NOT added by Zhivko
    Game::regenerateGameFbo();
}

void Game::regenerateGameFbo() {
    // regenerating the sprite buffer (fbo is also called a sprite buffer)

    _gameFbo.unlock();
    _gameFbo.reset();

    // Zhivko: "Should the _gameBoard be part of the _gameFbo? Both yes and no, but for the moment it should not be."
    _gameBoard.drawGameBoardOnFbo(_gameFbo);
    _pieceHandler.drawOnFbo(_gameFbo);
    
    _gameFbo.update();
    _gameFbo.lock();
}

void Game::correctInputEvent(InputEvent& e){ // Game::correctInputEvent() method is NOT added by Zhivko
    // Game::correctInputEvent() is called only just before the _pieceHandler.handleEvent() method is called
    if(TouchEvent::KEYBOARD_PRESS==e.type){
        return;
    }

    if(TouchEvent::KEYBOARD_RELEASE==e.type){
        return;
    }

    e.pos.x-=GAME_X_POS_SHIFT;
    e.pos.y-=GAME_Y_POS_SHIFT;
}

void Game::castleTextShow() { // Game::castleTextShow() is NOT added by Zhivko
    _gameLogic.startOnCastleTimer();
}

void Game::castleTextHide(){ // Game::castleTextHide() is NOT added by Zhivko
    _gameLogic.stopOnCastleTimer();
}

bool Game::isGameBoardAnimatorActive() const { // Game::isWinnerAnimatorActive() method is NOT added by Zhivko
    return _animator.isGameBoardAnimatorActive();
}; 

bool Game::isPromotionActive() const { // Game::isPromotionActive() method is NOT added by Zhivko
    return _isPromotionActive;
}

void Game::setPieceMovementActive(bool isPieceMovementActive){ // Game::setPieceAnimationActive() method is NOT added by Zhivko
    _isPieceMovementActive=isPieceMovementActive;
    if(_isPieceMovementActive){
        _gameLogic.stopPlayersTimer(); 
        Game::regenerateGameFbo();
    }   
}

bool Game::isPieceMovementActive() const { // Game::isPieceMovementActive() method is NOT added by Zhivko
    return _isPieceMovementActive;
}

void Game::setGameEndType(const GameEndType gameEndType){ // Game::setGameEndType() method is NOT added by Zhivko
    _gameEndType=gameEndType;
}

GameEndType Game::getGameEndType() const { // Game::getGameEndType() method is NOT added by Zhivko
    return _gameEndType;
}

void Game::regenerateLogFbo(){ // Game::regenerateLogFbo() is NOT added by Zhivko
    _logFbo.unlock();
    _logFbo.reset();

    _logScreen.drawOnFbo(_logFbo);

    _logFbo.update();
    _logFbo.lock();
}

void Game::showLogFbo(bool isVisible){
    if(isVisible){
        _logFbo.show();
        return;
    }
    _logFbo.hide();
}

void Game::setPlayerTurn(const int32_t currPlayer){
    _gameLogic.restart();
    if(Defines::WHITE_PLAYER_ID==currPlayer){
        return;
    }
    _gameLogic.finishTurn();
}