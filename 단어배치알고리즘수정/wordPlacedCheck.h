#ifndef WORDPLACEDCHECK_H
#define WORDPLACEDCHECK_H

#include <iostream>
#include <string>
#include <vector>
//#include "Board.h"
#include "GameConfig.h"
#include <unordered_set>
using namespace std;
using namespace std;

class Board;

class wordPlacedCheck {
	Board& board;
	GameConfig* pGameConfig;
	unordered_set<string> words;
public :

	wordPlacedCheck(Board& b,GameConfig * gc) : board(b), pGameConfig(gc) {}

	bool unintendedWordDelete();
	void fileRead();
};


#endif 


