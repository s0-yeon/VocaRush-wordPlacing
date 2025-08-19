#include <iostream>
#include "Board.h"
#include "BoardUi.h"
#include "GameConfig.h"
#include "WordCollector.h"
#include "wordPlacedCheck.h"

using namespace std;

int main() {

	

	GameConfig* conf;
	conf = new GameConfig();
	Board board(conf);
	//WordCollector wc;
	BoardUi boardUi(board, conf);
	//wordPlacedCheck cheak(board,conf);
	//board.createBoard();

	//boardUi.viewUi();

}
