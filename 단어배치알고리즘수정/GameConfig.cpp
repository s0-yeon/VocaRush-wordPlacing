#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <conio.h>
#include <vector>
#include <algorithm> // reverse 
#include "GameConfig.h"
//#include "GameConfigUi.h"
using namespace std;
#define KEY_UP 72
#define KEY_DOWN 80
#define KEY_LEFT 75   // ←
#define KEY_RIGHT 77  // →
#define KEY_ENTER 13  // 엔터 (Enter)

GameConfig::GameConfig() { // 게임의 기본 설정을 생성자에서 초기화
	timeLimit = 30;
	numPlayers = 2;
	life = 3;
	row = col = 10;
	WordLen = 4;
	configMenu = { "시간 제한", "플레이어 수", "목숨", "행","열", "설정 나가기" }; // Menu vector를 생성자에서 초기화
	//pGameConfigUi = new GameConfigUi(configMenu, this);
}

/*
void GameConfig::gameConfiguration() {
	while (true) {
		system("cls");
		pGameConfigUi->viewUi();
		chooseConfigMenu();

		if (configMenuItem == 1) {
			configTimeLimit();
		}
		else if (configMenuItem == 2) {
			configNumPlayers();
		}
		else if (configMenuItem == 3) {
			configLife();
		}
		else if (configMenuItem == 4) {
			configRow();
		}
		else if (configMenuItem == 5) {
			configCol();
		}
		else if (configMenuItem == 6) {
			break;
		}
	}
}


void GameConfig::chooseConfigMenu() {

	int select = 0;

	while (true) {


		//configMenu = { "시간 제한", "플레이어 수", "목숨", "행","열", "설정 나가기" }; 


		int key = _getch();
		if (key == 0 || key == 224) { // 방향키
			key = _getch();
			if (key == KEY_UP)
				select = (select - 1 + configMenu.size()) % configMenu.size();

			else if (key == KEY_DOWN)
				select = (select + 1) % configMenu.size();
		}
		else if (key == KEY_ENTER) {

			if (configMenu[select] == "시간 제한") configMenuItem = 1;
			else if (configMenu[select] == "플레이어 수") configMenuItem = 2;
			else if (configMenu[select] == "목숨") configMenuItem = 3;
			else if (configMenu[select] == "행") configMenuItem = 4;
			else if (configMenu[select] == "열") configMenuItem = 5;
			else if (configMenu[select] == "설정 나가기") configMenuItem = 6;
			else configMenuItem = 0; // 예외 처리용

			break;
		}
		pGameConfigUi->viewConfigMenu(select);  // 메뉴 그리기
		
	}
}
*/
void GameConfig::configTimeLimit() {
	while (true) {
		system("cls");
		cout << "[ 시간 제한 설정 ]\n";
		cout << "현재 시간 제한: " << timeLimit << "초\n";
		cout << "←: 감소 / →: 증가 / Enter: 완료\n";

		int key = _getch();
		if (key == 0 || key == 224) key = _getch();

		if (key == KEY_LEFT && timeLimit > 5 ) timeLimit -= 5;
		else if (key == KEY_RIGHT && timeLimit < 60) timeLimit += 5;
		else if (key == KEY_ENTER) break;
	}
}

void GameConfig::configNumPlayers() {
	while (true) {
		system("cls");
		cout << "[ 플레이어 수 설정 ]\n";
		cout << "현재 플레이어 수: " << numPlayers << "명\n";
		cout << "←: 감소 / →: 증가 / Enter: 완료\n";

		int key = _getch();
		if (key == 0 || key == 224) key = _getch();

		if (key == KEY_LEFT && numPlayers > 1) numPlayers--;
		else if (key == KEY_RIGHT && numPlayers < 2) numPlayers++;
		else if (key == KEY_ENTER) break;
	}
}

void GameConfig::configLife() {
	while (true) {
		system("cls");
		cout << "[ 목숨 설정 ]\n";
		cout << "현재 목숨: " << life << "\n";
		cout << "←: 감소 / →: 증가 / Enter: 완료\n";

		int key = _getch();
		if (key == 0 || key == 224) key = _getch();

		if (key == KEY_LEFT && life > 1) life--;
		else if (key == KEY_RIGHT && life < 10) life++;
		else if (key == KEY_ENTER) break;
	}
}

void GameConfig::configCol() {
	while (true) {
		system("cls");
		cout << "[ 열 개수 설정 ]\n";
		cout << "현재 열 개수: " << col << "\n";
		cout << "←: 감소 / →: 증가 / Enter: 완료\n";

		int key = _getch();
		if (key == 0 || key == 224) key = _getch();

		if (key == KEY_LEFT && col > 3) col--;
		else if (key == KEY_RIGHT && col < 10) col++;
		else if (key == KEY_ENTER) break;
	}
}

void GameConfig::configRow() {
	while (true) {
		system("cls");
		cout << "[ 행 개수 설정 ]\n";
		cout << "현재 행 개수: " << row << "\n";
		cout << "←: 감소 / →: 증가 / Enter: 완료\n";

		int key = _getch();
		if (key == 0 || key == 224) key = _getch();

		if (key == KEY_LEFT && row > 3) row--;
		else if (key == KEY_RIGHT && row < 10) row++;
		else if (key == KEY_ENTER) break;
	}
}
