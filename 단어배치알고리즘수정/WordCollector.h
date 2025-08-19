// WordCollector.h

#ifndef WORDCOLLECTOR_H
#define WORDCOLLECTOR_H

#include <iostream>
#include <fstream>
#include <unordered_map>
#include <string>
#include <sstream>
#include <algorithm>
#include <ctime>
#include <iomanip>
using namespace std;

class WordCollector {
	unordered_map<string, int>* wordFrequency;
	vector<pair<string, int>>* sortedFrequency;
public:
	vector<string> files;	// 파일 리스트
	WordCollector();
	~WordCollector();
	bool loadFromfile();	// 파일을 읽고 한 줄씩 처리
	void preprocessLine(const string& line);	// 한 줄을 단어 단위로 나눔(전처리)
	string stemWord(const string& word);
	string normalizeWord(const string& word);		// 단어 정규화(소문자로 통일, 알파벳만 남기기)
	void SortByFrequency();		// 빈도수 기준 내림차순 정렬
	void printTopN(int n);		// 상위 N개 출력
};

#endif