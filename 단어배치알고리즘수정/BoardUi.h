#ifndef BOARDUI_H
#define BOARDUI_H

#include <iostream>
#include <Windows.h>
#include <string>
#include "Ui.h"
#include "Board.h"

class BoardUi : public Ui {
	Board& board;
	GameConfig* pGameConfig;
public :

	BoardUi(Board& board, GameConfig* c) : board(board), pGameConfig(c) {
	}

	void viewUi() {
		viewBoard();
		board.pW(); //디버깅용

	}

	void viewBoard() {
		
		char **matrix = board.getBoard();
		int** placedWordMatrix = board.getplacedWordBoard();

		for (int i = 0;i < pGameConfig->getRow();i++) {

			for (int j = 0; j < pGameConfig->getCol();j++) {
				gotoxy(15 + j * 5, 5 + 2 * i);
				if (placedWordMatrix[i][j] >= 0) { // 배치완료
					changeLetterColor(5, matrix[i][j]); // 색 바꿈
				 }
				else
				cout <<"   " << matrix[i][j] << "   ";
			}

		}


	}

	void viewResultBoard() {

		char** matrix = board.getBoard();
		int** placedWordMatrix = board.getplacedWordBoard();

		for (int i = 0;i < pGameConfig->getRow();i++) {

			for (int j = 0; j < pGameConfig->getCol();j++) {
				gotoxy(15 + j * 5, 5 + 2 * i);
				if (placedWordMatrix[i][j] == -2) {  // 배치완료, 맞춘단어
					changeLetterColor(5, matrix[i][j]);
				}
				else if (placedWordMatrix[i][j]>=0) // 배치완료, 못 맞춘단어
					changeLetterColor(10, matrix[i][j]);
				else                                      // 단어 배치 안된 무작위 알파벳
					cout << "   " << matrix[i][j] << "   ";
			}

		}


	}

};



#endif
