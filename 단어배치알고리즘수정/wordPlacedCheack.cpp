#include "wordPlacedCheck.h"
#include "Board.h"
#include <string>
#include <fstream>
#include <iostream>

bool wordPlacedCheck::unintendedWordDelete() {

	int dirRow[8] = { 0,  0,  1, -1, 1, -1, -1,  1 }; // y
	int dirCol[8] = { 1, -1,  0,  0, 1, -1,  1, -1 }; // x
	//  { ->, <-, 아래, 위, 오른쪽 아래 대각선, 왼쪽 위 대각선, 오른쪽 위 대각선, 왼쪽 아래 대각선 }

	char** wordBoard = board.getBoard();
	int** placedWordBoard = board.getplacedWordBoard();

	int Row = pGameConfig->getRow();
	int Col = pGameConfig->getCol();

	int WordLen = pGameConfig->getWordLen();

	bool changed = false; // ← 변경 여부 추적

	for (int row = 0; row < Row; row++) {
		for (int col = 0; col < Col; col++) {

			for (int dir = 0; dir < 8; dir++) {
				int stR = row; // 첫글자 y
				int stC = col; // 첫글자 x

				string word; // 임시 단어 버퍼
				vector<pair<int, int>> pos; // 보드에서의 임시 단어 글자위치


				for (int wordLen = 0; wordLen < WordLen; wordLen++) { //  WORD_LEN글자 씩 탐색
					if (stC < 0 || stC >= Col || stR < 0 || stR >= Row) break; // 경계탐색
					word.push_back(wordBoard[stR][stC]);
					pos.push_back({ stR, stC });
					stR += dirRow[dir];
					stC += dirCol[dir];
				}

				if (word.size() == WordLen && words.count(word)) { // words.count(word) : word가 words.txt에 있으면 1반환
					// 이 단어가 전부 의도 단어 칸인지 판별
					bool isIntended = true;
					for (int i = 0; i < pos.size(); i++) {
						if (placedWordBoard[pos[i].first][pos[i].second] == -1) { // 의도 안됨
							isIntended = false;
							break;
						}
					}

					// 의도되지 않은 단어면 끝 글자부터 역순으로 'q'로 변경
					if (!isIntended) {
						for (int i = WordLen - 1; i >= 0; i--) {
							if (placedWordBoard[pos[i].first][pos[i].second] == -1) { // 의도 단어 칸은 건드리지 않음
								wordBoard[pos[i].first][pos[i].second] = 'q';
								changed = true; // ← 변경됨
								break; // 한 글자만 변경
							}
						}

					}

				}
			}

		}
	}
	return changed;
}


void wordPlacedCheck::fileRead() {

	ifstream fin("words.txt");
	string line;

	if (!fin) {
		cout << "file open fail" << endl;
		return ;
	}

	while (getline(fin, line)) {
		words.insert(line);
	}

}