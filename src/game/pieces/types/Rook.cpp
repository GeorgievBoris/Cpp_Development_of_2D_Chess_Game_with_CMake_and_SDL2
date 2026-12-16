// Corresponding header
#include "game/pieces/types/Rook.h"
// C system headers
// C++ system headers
#include <iostream>
#include <algorithm> // NOT added by Zhivko
// Third-party headers
// Own headers
#include "game/utils/BoardUtils.h"
#include "game/pieces/types/King.h" // NOT added by Zhivko

int32_t Rook::init(const ChessPieceCfg& cfg){ // Rook::init() method is NOT added by Zhivko
    if(EXIT_SUCCESS!=ChessPiece::init(cfg)){
        std::cerr<<"ChessPiece::init() failed"<<std::endl;
        return EXIT_FAILURE;
    }

    _initialColumnPosition=_boardPos.col;
    return EXIT_SUCCESS;
}

std::vector<MoveDirection> Rook::getBoardMoves() const{
    constexpr auto allowedDirs=4;
    constexpr std::array<Defines::Directions,allowedDirs> rookDirs {Defines::UP, 
                                                Defines::RIGHT, Defines::DOWN, Defines::LEFT};
    constexpr auto maxRookMoves=7;
    std::vector<MoveDirection> boardMoves(allowedDirs);

    BoardPos futurePos;
    for(int32_t dirIdx=0;dirIdx<allowedDirs;++dirIdx){
        boardMoves[dirIdx].reserve(maxRookMoves);
        futurePos=_boardPos;
        futurePos=BoardUtils::getAdjacentPos(rookDirs[dirIdx],futurePos);
        while(BoardUtils::isInsideBoard(BoardUtils::getAbsPos(futurePos))){
            boardMoves[dirIdx].push_back(futurePos);
            futurePos=BoardUtils::getAdjacentPos(rookDirs[dirIdx],futurePos);
        }
    }
    return boardMoves;
}

void Rook::clearVecBoardPos(){
    if(_vecBoardPos.empty()){
        return;
    }
    ChessPiece::setBoardPos(_vecBoardPos.front());
    _vecBoardPos.clear();
}

bool Rook::isCastlePossible(const std::array<ChessPiece::PlayerPieces,Defines::PLAYERS_COUNT>& activePlayers,
                            const BoardPos& kingBoardPos) const { // Rook::checkForCastle() is NOT added by Zhivko

    if(_isTaken){
        return false;
    }

    const int32_t activePlayerId=ChessPiece::getPlayerId();
    const int32_t opponentPlayerId=BoardUtils::getOpponentId(activePlayerId);

    const int32_t activePlayerNumOfPieces=static_cast<int32_t>(activePlayers[activePlayerId].size());

    const BoardPos rookBoardPos=ChessPiece::getBoardPos();

    int32_t columnMin=rookBoardPos.col;
    int32_t columnMax=kingBoardPos.col; 

    if(columnMin>columnMax){
        const int32_t columnMinCopy=columnMin;
        columnMin=columnMax;
        columnMax=columnMinCopy;
    }

    for(int32_t j=0;j<activePlayerNumOfPieces;++j){
        const BoardPos& currPiecePos=activePlayers[activePlayerId][j]->getBoardPos();

        if(kingBoardPos.row!=currPiecePos.row){
            continue;
        }

        if(currPiecePos.col<=columnMin || currPiecePos.col>=columnMax){
            continue;
        }
    
        return false;
    }

    const int32_t opponentPlayerNumOfPieces=static_cast<int32_t>(activePlayers[opponentPlayerId].size());

    for(int32_t j=0;j<opponentPlayerNumOfPieces;++j){

        const BoardPos opponentPiecePos=activePlayers[opponentPlayerId][j]->getBoardPos();

        if(kingBoardPos.row!=opponentPiecePos.row){
            continue;
        }

        if(opponentPiecePos.col<columnMin || opponentPiecePos.col>columnMax){
            // not possible to have an opponent chess piece located at the position of your king
            continue;
        }
    
        return false;
    }

    for(int32_t j=0;j<opponentPlayerNumOfPieces;++j){
        const std::vector<TileData> enemyPieceMoveTiles =activePlayers[opponentPlayerId][j]->getMoveTiles(activePlayers);
        const int32_t sizeTileData=static_cast<int32_t>(enemyPieceMoveTiles.size());
        for(int32_t k=0;k<sizeTileData;++k){
            if(TileType::GUARD==enemyPieceMoveTiles[k].tileType){
                continue;
            }
            const BoardPos& tileDataPos=enemyPieceMoveTiles[k].boardPos;

            if(tileDataPos.row!=kingBoardPos.row){
                continue;
            }

            if(tileDataPos.col==rookBoardPos.col){
                continue;
            }            

            if(tileDataPos.col<columnMin || tileDataPos.col>columnMax){
                continue;
            }

            if(tileDataPos.col<(columnMax-2) && (tileDataPos.col!=kingBoardPos.col)){
                continue;
            }

            return false;
        }
    }
    return true;    
}

void Rook::deinit(){
    _isTaken=false;
    _isMoved=false;
    _isCastlingPossible=false;
    _isFncGetMoveTilesCalled=false;
}

std::vector<TileData> Rook::getMoveTiles(const std::array<ChessPiece::PlayerPieces,
                                            Defines::PLAYERS_COUNT>& activePlayers) const{
    if(_isTaken){
        return std::vector<TileData>();
    }

    const std::vector<MoveDirection> boardMoves=getBoardMoves();

    std::vector<TileData> moveTiles;
    const auto opponentId=BoardUtils::getOpponentId(_playerId);

    const bool isAnotherPieceGetMoveTilesCalled=ChessPiece::isGetMoveTilesCalled(activePlayers);
    BoardPos kingBoardPos;
    if(!isAnotherPieceGetMoveTilesCalled){
        kingBoardPos=BoardUtils::getKingBoardPos(activePlayers[_playerId]);
        _isFncGetMoveTilesCalled=true;
    }    

    TileData tileData;

    for(const MoveDirection& moveDir:boardMoves){
        if(moveDir.empty()){
            continue;
        }
        for(const BoardPos& boardPos:moveDir){
            const TileType tileType=BoardUtils::getTileType(boardPos,activePlayers[_playerId],activePlayers[opponentId]);
            tileData.tileType=tileType;
            tileData.boardPos=boardPos;

            if(TileType::GUARD==tileType){
                moveTiles.push_back(tileData);
                break;
            }

            if(isAnotherPieceGetMoveTilesCalled){
                // moveTiles.push_back(tileData); // NOT NEEDED !
                if(TileType::MOVE==tileType){
                    continue;
                }
                moveTiles.push_back(tileData);
                break;               
            }              

            if(TileType::TAKE==tileType){
                if(ChessPiece::isTakeTileValid(boardPos,kingBoardPos,activePlayers)){
                    moveTiles.push_back(tileData);
                }
                break;   
            }        

            if(TileType::MOVE==tileType){
                if(ChessPiece::isMoveTileValid(boardPos,kingBoardPos,activePlayers)){
                    moveTiles.push_back(tileData);
                }
            }
        }
    }

    if(isAnotherPieceGetMoveTilesCalled){
        return moveTiles;
    }

    if(_isMoved) {
        _isCastlingPossible=false;
        _isFncGetMoveTilesCalled=false;
        return moveTiles;
    }

    _isCastlingPossible=false;

    for(const std::unique_ptr<ChessPiece>& piece:activePlayers[_playerId]){
        if(PieceType::KING!=piece->getPieceType()){
            continue;
        }

        const ChessPiece* const chessPiecePtr=piece.get();
        const King* const kingPtr=static_cast<const King*>(chessPiecePtr);

        if(kingPtr->isMoved() || kingPtr->isInCheck()){
            break;
        }
        _isCastlingPossible=Rook::isCastlePossible(activePlayers,piece->getBoardPos());
        break;
    }
    _isFncGetMoveTilesCalled=false;
    return moveTiles;
}

bool Rook::getIsCastlingPossible() const{ // Rook::getIsCastlingPossible() is NOT added by Zhivko
    return _isCastlingPossible;
}

bool Rook::isMoved() const { // Rook::isMoved() is NOT added by Zhivko
    return _isMoved;
}

void Rook::setWhenFirstMoveIsMade() { // Rook::setWhenFirstMoveIsMade() is NOT added by Zhivko
    if(_isMoved){
        return;
    }
    Defines::WHITE_PLAYER_ID==_playerId ?
    _isMoved=_boardPos!=BoardPos(Defines::WHITE_PLAYER_START_PAWN_ROW+1,_initialColumnPosition) :
    _isMoved=_boardPos!=BoardPos(Defines::BLACK_PLAYER_START_PAWN_ROW-1,_initialColumnPosition);
}

void Rook::setIsMoved(bool isMoved){
    _isMoved=isMoved;
}

void Rook::setIsCastlingPossible(bool isCastlingPossible){
    _isCastlingPossible=isCastlingPossible;
}   

bool Rook::isDeadPosition(const std::array<ChessPiece::PlayerPieces,Defines::PLAYERS_COUNT>& activePlayers, int32_t& idx){
    if(_vecBoardPos.empty()){
        _vecBoardPos.push_back(_boardPos);
    }
    const std::vector<TileData> moveTiles=Rook::getMoveTiles(activePlayers);
    std::vector<BoardPos>::iterator cIter;
    for(const TileData& tileData:moveTiles){
        if(TileType::TAKE==tileData.tileType){
            Rook::clearVecBoardPos();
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
        Rook::clearVecBoardPos();
        return true;
    }

    ChessPiece::setBoardPos(_vecBoardPos[idx]);
    if(Rook::isDeadPosition(activePlayers,idx)){
        Rook::clearVecBoardPos();
        return true;
    }
    Rook::clearVecBoardPos();
    return false; 
}