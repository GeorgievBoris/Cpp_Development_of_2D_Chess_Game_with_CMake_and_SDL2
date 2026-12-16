// Corresponding header
#include "StartScreen/StartScreen.h"
// C system headers
// C++ system headers
#include <iostream>
#include <array>
#include <fstream>
// Third-party headers
// Own headers
#include "StartScreen/config/StartScreenCfg.h"
#include "StartScreen/buttons/config/StartScreenButtonCfg.h"
#include "utils/input/EventDefines.h"

namespace{
     constexpr int32_t DELTA_OPACITY_INCREASE=5;
     constexpr int32_t DELTA_OPACITY_DECREASE=-5;
}

int32_t StartScreen::init(const StartScreenCfg& cfg, const std::function<void()>& hideGameCallBack,
                                                     const std::function<void()>& restartGameCallBack,
                                                     const std::function<void()>& startPlayersTimerCallBack,
                                                     const std::function<void(std::string)>& loadSavedGameCallBack,
                                                     const std::function<void()>& resumeGameCallBack){
    StartScreenButtonCfg btnCfg;
    constexpr int32_t xDistanceOffsetButts=100;

    const int32_t MAIN_BUTTONS_COUNT=BUTTONS_COUNT-1;

    const int32_t xPosMainButts=(cfg.backgroundWidth - ((MAIN_BUTTONS_COUNT*cfg.btnWidth)+(MAIN_BUTTONS_COUNT-1)*xDistanceOffsetButts))/2;
    const int32_t yPosMainButts=(cfg.gameBoardHeight-cfg.btnHeight)/2;
    const int32_t xPosExitButt=(cfg.backgroundWidth-cfg.btnWidth)/2;
    const int32_t yPosExitButt=cfg.backgroundHeight/2 + (cfg.backgroundHeight/2-cfg.btnHeight)/2; 

    btnCfg.btnWidth=cfg.btnWidth;
    btnCfg.btnHeight=cfg.btnHeight;
    btnCfg.startScreenBtnsRsrcId=cfg.buttonsRsrcId;
    btnCfg.btnPos.y=yPosMainButts;

    _backgroundRsrcId=cfg.backgroundRsrcId;
    _timerId=cfg.timerId;

    _hideGameClb=hideGameCallBack;
    _restartGameClb=restartGameCallBack;
    _startPlayersTimerClb=startPlayersTimerCallBack;
    _loadSavedGameClb=loadSavedGameCallBack;
    _resumeGameClb=resumeGameCallBack;
    _deltaOpacity=DELTA_OPACITY_DECREASE;    
    
    constexpr std::array<StartScreenButtonsType,BUTTONS_COUNT>btnsType{StartScreenButtonsType::START_CHESS,StartScreenButtonsType::CONTINUE_CHESS,
                                                                        StartScreenButtonsType::CONTINUE_SAVED_CHESS, StartScreenButtonsType::EXIT};

    for(int32_t i=0;i<BUTTONS_COUNT;++i){
        btnCfg.btnType=btnsType[i];
        if(MAIN_BUTTONS_COUNT==i){
            btnCfg.btnPos.y=yPosExitButt;
            btnCfg.btnPos.x=xPosExitButt;
        } else {
            btnCfg.btnPos.x=xPosMainButts+i*(xDistanceOffsetButts+btnCfg.btnWidth);
        }

        switch(btnCfg.btnType){
        case StartScreenButtonsType::EXIT:
            btnCfg.btnCallBack=[&](){StartScreen::setShouldExit();};
            break;
        case StartScreenButtonsType::START_CHESS:
            btnCfg.btnCallBack=[&](){_restartGameClb();StartScreen::hide();};
            break;
        case StartScreenButtonsType::CONTINUE_CHESS:
            btnCfg.btnCallBack=[&](){_resumeGameClb(); StartScreen::hide();};
            break; 
        case StartScreenButtonsType::CONTINUE_SAVED_CHESS:
            btnCfg.btnCallBack=[&](){StartScreen::getUserInput();StartScreen::hide();};
        default:
            break;
        }


        if(EXIT_SUCCESS!=_screenBtns[i].init(btnCfg)){
            std::cerr<<"_screenBtns["<<i<<"].init() failed"<<std::endl;
            return EXIT_FAILURE;
        }
    }

    StartScreen::activate();

    return EXIT_SUCCESS;
}

void StartScreen::deinit(){
    _shouldExit=true;
}

void StartScreen::draw() const{
    if(!_background.isCreated()){
        return;
    }

    _background.draw();
    for(const StartScreenButton& btn:_screenBtns){
        btn.draw();
    }
}

void StartScreen::handleEvent(const InputEvent& e){

    if(_maxTotalOpacity!=_currTotalOpacity){
        return;
    }


    for(StartScreenButton& btn:_screenBtns){
        if(btn.isInputUnlocked() && btn.containsEvent(e)){
            btn.handleEvent(e);
        }
    }
}

void StartScreen::activate(){
    for(StartScreenButton& btn:_screenBtns){
        btn.activate();
    }
    _background.create(_backgroundRsrcId);
    _background.activateAlphaModulation();
}

void StartScreen::deactivate(){
    for(StartScreenButton& btn:_screenBtns){
        btn.deactivate();
    }
    _background.deactivateAlphaModulation();
    _background.destroy();
}

bool StartScreen::shouldExit()const{
    return _shouldExit;
}

void StartScreen::setShouldExit(bool shouldExit){
    _shouldExit=shouldExit;
}

void StartScreen::changeOpacity(int32_t opacity){
    const int32_t backgroundOpacity=_background.getOpacity();
    _currTotalOpacity=backgroundOpacity;

    if(0>opacity){
        for(size_t i=0;i<BUTTONS_COUNT;++i){
            _currTotalOpacity+=_screenBtns[i].getOpacity();
        }

        if(FULL_OPACITY<_currTotalOpacity){
            for(size_t i=0;i<BUTTONS_COUNT;++i){
                _screenBtns[i].setOpacity(_screenBtns[i].getOpacity()+opacity);
                _currTotalOpacity+=opacity;
            }
            return;
        }

        _currTotalOpacity+=opacity;
        _background.setOpacity(_currTotalOpacity);
        return;
    }

    
    if(FULL_OPACITY!=backgroundOpacity){
        _currTotalOpacity+=opacity;
        _background.setOpacity(_currTotalOpacity);
        return;
    }

    for(size_t i=0;i<BUTTONS_COUNT;++i){
        const int32_t btnOpacity=_screenBtns[i].getOpacity();
        _screenBtns[i].setOpacity(btnOpacity+opacity);
        _currTotalOpacity+=btnOpacity+opacity;
    }
}

void StartScreen::getUserInput(){
    // NOTE: makes more sense to read user input here, rather than directly inside the button
    std::cerr<<"Enter a file name of a saved game, in order to load that game: \n";
    while(true){
        std::cin>>_fileNameSavedGame;
        if(_fileNameSavedGame.empty()){
            std::cerr<<"Error, enter a valid file name: \n";
            continue;
        }

        _fileNameSavedGame.append(".txt");
        std::ifstream file;
        file.open(_fileNameSavedGame);
        if(file.is_open()){
            file.close();
            break;
        }
        std::cerr<<"Error, cannot load game. File: "<<_fileNameSavedGame<<" is not found. Enter an existing file name: \n";
    }
    _loadSavedGameClb(_fileNameSavedGame);
    _fileNameSavedGame.clear();
}

void StartScreen::onTimeout(int32_t timerId){
    if(timerId!=_timerId){
        std::cerr<<"Error, received unsupported timerId: "<<timerId<<std::endl;
        return;
    }

    changeOpacity(_deltaOpacity);

    if(DELTA_OPACITY_DECREASE==_deltaOpacity){
        if(ZERO_OPACITY==_currTotalOpacity){
            TimerClient::stopTimer(timerId);
            StartScreen::deactivate();
            _startPlayersTimerClb();            
        }
        return;
    }

    if(FULL_OPACITY==_currTotalOpacity){
        _hideGameClb();
    }


    if(_maxTotalOpacity==_currTotalOpacity){
        TimerClient::stopTimer(timerId);
    }
}

void StartScreen::show(){
    TimerClient::startTimer(50,_timerId,TimerType::PULSE);
    _deltaOpacity=DELTA_OPACITY_INCREASE;
    StartScreen::activate();

    while(true){
        changeOpacity(DELTA_OPACITY_DECREASE);
        if(ZERO_OPACITY==_currTotalOpacity){
            break;
        }
        
    }
}

void StartScreen::hide(){
    const int32_t index=static_cast<const int32_t>(StartScreenButtonsType::CONTINUE_CHESS);
    if((!_screenBtns[index].isInputUnlocked())){
        _screenBtns[index].unlockInput(); // if this line is omitted, any game cannot be started
        if(!_isGameAlreadyStarted){
            return;
        }
    }

    if(!_isGameAlreadyStarted){
        _isGameAlreadyStarted=true;
    }

    TimerClient::startTimer(50,_timerId,TimerType::PULSE);
    _deltaOpacity=DELTA_OPACITY_DECREASE;
}