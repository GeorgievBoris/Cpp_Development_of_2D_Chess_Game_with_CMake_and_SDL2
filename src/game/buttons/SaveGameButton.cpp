// Corresponding header
#include "game/buttons/SaveGameButton.h"
// C system headers
#include <cstdlib>
// C++ system headers
#include <iostream>
#include <fstream>
// Third-party headers
// Own headers
#include "game/defines/ChessDefines.h"
#include "sdl_utils/InputEvent.h"
#include "game/proxies/PieceHandlerProxy.h"
#include "utils/time/Time.h"
#include "game/proxies/GameLogicProxy.h"

int32_t SaveGameButton::init(int32_t rsrcId, PieceHandlerProxy* pieceHandlerProxy,
                                const std::function<void(std::ofstream&)>& funcCallback,GameLogicProxy* gameLogicProxy){
    if(INVALID_RSRC_ID==rsrcId){
        std::cerr<<"Error, received invalid rsrcId!\n";
        return EXIT_FAILURE;
    }

    if(nullptr==pieceHandlerProxy){
        std::cerr<<"Error, received nullptr!\n";
        return EXIT_FAILURE;
    }

    _pieceHandlerProxy=pieceHandlerProxy;

    const Point pos (1225,0);
    ButtonBase::Image::create(rsrcId,pos);
    ButtonBase::Widget::show();

    _funcCallback=funcCallback;
    _gameLogicProxy=gameLogicProxy;

    return EXIT_SUCCESS;
}

void SaveGameButton::handleEvent(const InputEvent& e){
    if(TouchEvent::TOUCH_RELEASE!=e.type){
        return;
    }

    if(ButtonBase::containsEvent(e)){
        ButtonBase::lockInput();
        Time time;
        std::string fileName="";
        std::cerr<<"Enter filename to save the game:\n";
        std::cin>>fileName;
        fileName.append(".txt");
        std::ofstream outputFile(fileName,std::fstream::app);
        _pieceHandlerProxy->savePiecesState(outputFile);
        _funcCallback(outputFile);
        outputFile.close();
        
        const int64_t elapsedTime=time.getElapsed().toMilliseconds();
        _gameLogicProxy->updateTurnCapTimer(elapsedTime);
        ButtonBase::unlockInput();
    }
}