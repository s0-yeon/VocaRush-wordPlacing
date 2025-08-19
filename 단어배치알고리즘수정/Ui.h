
#ifndef UI_H
#define UI_H
#include <iostream>
#include <Windows.h>
#include <string>
using namespace std;


class Ui { 

public:
	 void gotoxy(int x, int y) {
		COORD pos = { x,y }; //x, y 좌표 설정
		SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos); //커서 설정
	}
	void textcolor(int fg_color, int bg_color) {
		SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), fg_color | bg_color << 4);
	}

	void changeLetterColor(int n, char c) {
		textcolor(n, 0);
		cout << "   " << c << "   ";
		textcolor(7, 0);
	}

	virtual void viewUi() = 0;

	void lineClear() { // 한 라인을 지움
		cout << "                                                                                                                                          ";
	}
};


#endif