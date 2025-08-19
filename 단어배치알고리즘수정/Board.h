#ifndef BOARD_H
#define BOARD_H

#include "GameConfig.h"
//#include "Ui.h"
#include "WordCollector.h"
//#include "wordPlacedCheck.h"
class wordPlacedCheck;
#include <vector>
#include <string>

class Board { // 게임 실행시 사용될 단어판 N*M
	char ** matrix; // wordBoard, 사용자가 설정한 크기의 보드로 생성 (동적할당)
	vector<string> readWords;
	vector<string> placedWords;
	GameConfig* pGameConfig;
	WordCollector wc;
	wordPlacedCheck* wpc;
	int** placedWord;// matrix 와 같은 크기, 초기는 -1, 단어배치 완료되면 0이상의 값(vector<string> placedWords;의 인덱스), 단어를 사용자가 맞추면 -2
public:	Board(GameConfig* c) {

		pGameConfig = c;
		//wpc = new wordPlacedCheck(*this, c);
		createBoard();
	}

	void rWordsInfile(); // 영어 원서 파일에 있는 단어의 빈도수를 측정 
	void readWordsRandomly(); // vector<string> readWords;에서 워드보드에 배치할 단어들을 랜덤하게 선택하고 wordsPlacement()호출
	void extractWord(string line); // 단어와 빈도수가 기록된 텍스트 파일에서 단어만 추출해 벡터vector<string> readWords;에 저장
	void wordsPlacement(); // readWords에서 단어를 골라 배치여부 확인후 배치하면 배치된 단어를 vector<string> placedWords;에 저장

	void createBoard();
	bool canPlaceHorizontal(int row, int col, const string& word);
	void placeHorizontal(int row, int col, const string& word, int wordIndex);
	// 세로 확인
	bool canPlaceVertical(int row, int col, const string& word);
	void placeVertical(int row, int col, const string& word, int wordIndex);

	// ↘ 대각선 오른쪽 아래
	bool canPlaceDiagonalRight(int row, int col, const string& word);
	void placeDiagonalRight(int row, int col, const string& word, int wordIndex);

	// ↙ 대각선 왼쪽 아래
	bool canPlaceDiagonalLeft(int row, int col, const string& word);
	void placeDiagonalLeft(int row, int col, const string& word, int wordIndex);
	
	char** getBoard() {
		return matrix;
	}

	int** getplacedWordBoard() {
		return placedWord;
	}

	vector<string> getPlacedWords() { return placedWords; }
	
	void pW() {
		cout << endl << endl;
		cout << "DEBUG: placedWords.size() = " << placedWords.size() << endl;
		for (int i=0;i< placedWords.size();i++) {
			//cout << "pW" << endl;
			cout << placedWords[i] << endl;
		}
	}
};
#endif