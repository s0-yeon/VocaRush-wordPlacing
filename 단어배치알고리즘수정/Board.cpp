#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <conio.h>
#include <vector>
#include <algorithm> // reverse 
#include "Board.h"
#include "BoardUi.h"
#include "wordPlacedCheck.h"
using namespace std;

void Board::createBoard() {

	BoardUi boardUi(*this, pGameConfig);

	wpc = new wordPlacedCheck(*this, pGameConfig);
	// matrix, placedWord 같은 크기로 동적 생성
	matrix = new char* [pGameConfig->getRow()];
	placedWord = new int* [pGameConfig->getRow()];
	for (int i = 0; i < pGameConfig->getRow(); ++i) {
		matrix[i] = new char[pGameConfig->getCol()];
		placedWord[i] = new int[pGameConfig->getCol()];
	}

	srand(time(NULL));

	for (int i = 0; i < pGameConfig->getRow(); ++i)
		for (int j = 0; j < pGameConfig->getCol(); ++j) {
			matrix[i][j] = 'a' + rand() % 26;
			placedWord[i][j] = -1; // 초기값 (배치 안됨)
		}
	rWordsInfile();
	readWordsRandomly();

	boardUi.viewUi();
	int key = _getch();
	cout << "수정 후" << endl;
	bool changed = true;

	wpc->fileRead();

	while (changed) {
		changed = wpc->unintendedWordDelete();
	}

	boardUi.viewUi();

}

void Board::rWordsInfile() {

	wc.files.push_back("Demian.txt");
	wc.files.push_back("TheLittlePrince.txt");

	if (wc.loadFromfile()) { 
		wc.SortByFrequency(); // 내림차순
		wc.printTopN(500); // 빈도수 상위 500개 파일에 출력
	}

}

void Board::readWordsRandomly() {
	srand(time(NULL));
		ifstream fin("wordList.txt");
		if (!fin) {
			cout << "파일 열기 실패" << endl;
		}

		string line;
		while (getline(fin, line)) {
			extractWord(line); // 한 줄에서 영어 단어만 추출 
		}
		fin.close();
	
		wordsPlacement();
}

void Board::extractWord(string line) { 
	string word; // 영어 단어를 저장하기 위한 임시버퍼
	vector<char> alpha; 
	for (int i = 0;i < line.size();i++) {
		if (isalpha(line[i])) 
			alpha.push_back(toupper(line[i]));
	}
	if (!alpha.empty()) {
		word = string(alpha.begin(), alpha.end()); // 알파벳 벡터를 스트링으로 바꿈
		readWords.push_back(word); // 읽은 단어 벡터에 저장
	}
}

void Board::wordsPlacement() {
	int wordCount = 5; // 총 5개 단어 배치
	srand(time(NULL));
	int placeRetry = 0; // 배치 재시도 횟수
	int chooseWordsRandom; // 
	for (int w = 0; w < wordCount; w++) {
		chooseWordsRandom = rand() % readWords.size();
		string word = readWords[chooseWordsRandom];


		if (word.size() != pGameConfig->getWordLen()) {  //특정 글자수만 배치
			w--; // 다시 시도
			continue;
		}

		if (find(placedWords.begin(), placedWords.end(), word) != placedWords.end()) { // 이미 배치가 된 단어
			w--; // 다시 시도
			continue;
		}
		int re = rand() % 2; // 정방향 0, 반대방향 1
		
		if (re) reverse(word.begin(), word.end()); // 단어를 뒤집음

		int placed = 0; // 배치 여부
		int wordIndex = placedWords.size(); // 
		for (int attempt = 0; attempt < 30 && !placed; attempt++) {
			int row = rand() % pGameConfig->getRow();
			int col = rand() % pGameConfig->getCol();
			int dir = rand() % 4; // 0:가로, 1:세로, 2:↘, 3:↙
			switch (dir) {
			case 0:
				if (canPlaceHorizontal(row, col, word)) {
					placeHorizontal(row, col, word, wordIndex);
					placed = 1;
				}
				break;
			case 1:
				if (canPlaceVertical(row, col, word)) {
					placeVertical(row, col, word, wordIndex);
					placed = 1;
				}
				break;
			case 2:
				if (canPlaceDiagonalRight(row, col, word)) {
					placeDiagonalRight(row, col, word, wordIndex);
					placed = 1;
				}
				break;
			case 3:
				if (canPlaceDiagonalLeft(row, col, word)) {
					placeDiagonalLeft(row, col, word, wordIndex);
					placed = 1;
				}
				break;
			}
		}
		if (placed) { // 배치성공
			placedWords.push_back(readWords[chooseWordsRandom]); // 단어 저장
			placeRetry = 0;
		}
		else {
			--w; // 배치 실패시 다시 시도
			placeRetry++;
		}
		if (placeRetry >= 100) break;
	}
}

// 가로 확인
bool Board::canPlaceHorizontal(int row, int col, const string& word) {
	int len = word.length();
	if (col + len > pGameConfig->getCol()) return false;

	for (int i = 0; i < len; ++i) {
		if (placedWord[row][col + i] >= 0) return false;
	}

	return true;
}

void Board::placeHorizontal(int row, int col, const string& word, int wordIndex) {
	int len = word.length();
	for (int i = 0; i < len; ++i) {
		matrix[row][col + i] = word[i];
		placedWord[row][col + i] = wordIndex;
	}
}

// 세로 확인
bool Board::canPlaceVertical(int row, int col, const string& word) {
	int len = word.length();
	if (row + len > pGameConfig->getRow()) return false;

	for (int i = 0; i < len; ++i) {
		if (placedWord[row + i][col] >= 0) return false;
	}

	return true;
}
void Board::placeVertical(int row, int col, const string& word, int wordIndex) {
	int len = word.length();
	for (int i = 0; i < len; ++i) {
		matrix[row + i][col] = word[i];
		placedWord[row + i][col] = wordIndex;
	}
}


// ↘ 대각선 오른쪽 아래
bool Board::canPlaceDiagonalRight(int row, int col, const string& word) {
	int len = word.length();
	if (row + len > pGameConfig->getRow() || col + len > pGameConfig->getCol()) return false;

	for (int i = 0; i < len; ++i) {
		if (placedWord[row + i][col + i] >= 0) return false;
	}

	return true;
}

void Board::placeDiagonalRight(int row, int col, const string& word, int wordIndex) {
	int len = word.length();
	for (int i = 0; i < len; ++i) {
		matrix[row + i][col + i] = word[i];
		placedWord[row + i][col + i] = wordIndex;
	}
}


// ↘ 대각선 왼쪽 아래
bool Board::canPlaceDiagonalLeft(int row, int col, const string& word) {
	int len = word.length();
	if (row + len > pGameConfig->getRow() || col - len + 1 < 0) return false;

	for (int i = 0; i < len; ++i) {
		if (placedWord[row + i][col - i] >= 0) return false;
	}

	return true;
}

void Board::placeDiagonalLeft(int row, int col, const string& word, int wordIndex) {
	int len = word.length();
	for (int i = 0; i < len; ++i) {
		matrix[row + i][col - i] = word[i];
		placedWord[row + i][col - i] = wordIndex;
	}
}
