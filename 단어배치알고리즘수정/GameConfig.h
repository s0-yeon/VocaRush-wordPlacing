#ifndef GAMECONFIG_H
#define GAMECONFIG_H
#include <vector>
#include <string>

class GameConfigUi; // 전방선언
using namespace std;

class GameConfig {
	
	int configItem; // 설정 화면의항목
	int timeLimit;
	int numPlayers;
	int life;
	int row, col; // board의 행, 열
	int WordLen;

	vector<string> configMenu;
	int configMenuItem;
	GameConfigUi *pGameConfigUi;
public :
	//int charCnt;
	GameConfig();
	
	void gameConfiguration();

	void chooseConfigMenu();

	void configTimeLimit();
	void configNumPlayers();
	void configLife();
	void configCol();
	void configRow();

	int getTimeLimit() { return timeLimit; }
	int getLife() { return life; }
	int getNumPlayers() { return numPlayers; }
	int getRow() { return row; }
	int getCol() { return col; }
	int getWordLen() { return WordLen; }
};



#endif