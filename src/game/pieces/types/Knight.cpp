// Corresponding header
#include "game/pieces/types/Knight.h"
// C system headers
// C++ system headers
#include <unordered_map>
#include <algorithm>
// Third-party headers
// Own headers
#include "game/utils/BoardUtils.h"

std::vector<MoveDirection> Knight::getBoardMoves() const {
    constexpr int32_t allowedDirs=4;
    constexpr int32_t pairSize=2;
    std::vector<MoveDirection> boardMoves(allowedDirs);

    std::array<std::pair<Defines::Directions,std::array<Defines::Directions,pairSize>>,allowedDirs> knightDirs {
        std::make_pair(Defines::UP, std::array<Defines::Directions,pairSize> {Defines::LEFT, Defines::RIGHT}),
        std::make_pair(Defines::RIGHT, std::array<Defines::Directions,pairSize>{Defines::UP, Defines::DOWN}),
        std::make_pair(Defines::DOWN, std::array<Defines::Directions,pairSize>{Defines::LEFT, Defines::RIGHT}),
        std::make_pair(Defines::LEFT, std::array<Defines::Directions,pairSize>{Defines::DOWN, Defines::UP})
    };

    BoardPos currPos;
    
    for(int32_t i=0;i<allowedDirs;++i){
        currPos=_boardPos;
        bool isNotInsideBoard=false;
        
        for(int32_t j=0;j<pairSize;++j){
            currPos=BoardUtils::getAdjacentPos(knightDirs[i].first,currPos);
            if(!BoardUtils::isInsideBoard(currPos)){
                isNotInsideBoard=true;
                break;
            }
        }

        if(isNotInsideBoard){
            continue;
        }

        const std::array<BoardPos,pairSize> arrayCurrPos {currPos, currPos};
        boardMoves[i].reserve(pairSize);
        
        for(int32_t j=0;j<pairSize;++j){
            currPos=BoardUtils::getAdjacentPos(knightDirs[i].second[j],arrayCurrPos[j]);
            if(BoardUtils::isInsideBoard(currPos)){
                boardMoves[i].push_back(currPos);
            }             
        }         
    }

    return boardMoves;
}

void Knight::clearVecBoardPos(){
    if(_vecBoardPos.empty()){
        return;
    }
    ChessPiece::setBoardPos(_vecBoardPos.front());
    _vecBoardPos.clear();
}

std::vector<TileData> Knight::getMoveTiles(const std::array<ChessPiece::PlayerPieces,Defines::PLAYERS_COUNT>& activePlayers) const {

    if(_isTaken){
        return std::vector<TileData>();
    }
    
    constexpr int32_t maxKnightMoves=8;

    std::vector<TileData> moveTiles;
    moveTiles.reserve(maxKnightMoves);

    const std::vector<MoveDirection> boardMoves=getBoardMoves();

    int32_t activePlayerId=getPlayerId();
    int32_t opponentId=BoardUtils::getOpponentId(activePlayerId);

    const bool isAnotherPieceGetMoveTilesCalled=ChessPiece::isGetMoveTilesCalled(activePlayers);
    BoardPos kingBoardPos;
    if(!isAnotherPieceGetMoveTilesCalled){
        kingBoardPos=BoardUtils::getKingBoardPos(activePlayers[_playerId]);
        _isFncGetMoveTilesCalled=true;
    }    

    TileType tileType;
    for(const MoveDirection& movDir:boardMoves){
        if(movDir.empty()){
            continue;
        }
        for(const BoardPos& pos:movDir){
            tileType=BoardUtils::getTileType(pos,activePlayers[activePlayerId],activePlayers[opponentId]);

            if(TileType::GUARD==tileType){
                moveTiles.emplace_back(pos,tileType);
                continue;
            }

            if(isAnotherPieceGetMoveTilesCalled){
                if(TileType::TAKE==tileType){
                    moveTiles.emplace_back(pos,tileType);
                }         
                continue;
            }            

            if(TileType::TAKE==tileType){
                if(ChessPiece::isTakeTileValid(pos,kingBoardPos,activePlayers)){
                    moveTiles.emplace_back(pos,tileType);
                }
                continue;      
            }        

            if(TileType::MOVE==tileType){
                if(ChessPiece::isMoveTileValid(pos,kingBoardPos,activePlayers)){
                    moveTiles.emplace_back(pos,tileType);
                }
            }
        }
    }
    _isFncGetMoveTilesCalled=false;
    return moveTiles;
}

bool Knight::isDeadPosition(const std::array<ChessPiece::PlayerPieces,Defines::PLAYERS_COUNT>& activePlayers, int32_t& idx){
    if(_vecBoardPos.empty()){
        _vecBoardPos.push_back(_boardPos);
    }
    const std::vector<TileData> moveTiles=Knight::getMoveTiles(activePlayers);
    std::vector<BoardPos>::iterator cIter;
    for(const TileData& tileData:moveTiles){
        if(TileType::TAKE==tileData.tileType){
            Knight::clearVecBoardPos();
            return false;
        }
        if(TileType::GUARD==tileData.tileType){
            continue;
        }
        cIter=std::find(_vecBoardPos.begin(),_vecBoardPos.end(),tileData.boardPos);
        if(_vecBoardPos.end()!=cIter){
            continue;
        }
        _vecBoardPos.push_back(tileData.boardPos);
    }
    
    const size_t sizeVec=_vecBoardPos.size();
    ++idx;
    if(static_cast<int32_t>(sizeVec)<=idx){
        Knight::clearVecBoardPos();
        return true;
    }

    ChessPiece::setBoardPos(_vecBoardPos[idx]);
    if(Knight::isDeadPosition(activePlayers,idx)){
        Knight::clearVecBoardPos();
        return true;
    }
    Knight::clearVecBoardPos();
    return false; 
}

void Knight::deinit(){
    _isTaken=false;
    _isFncGetMoveTilesCalled=false;
}