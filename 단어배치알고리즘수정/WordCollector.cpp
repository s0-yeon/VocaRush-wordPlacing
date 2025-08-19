// WordCollector.cpp

#include "WordCollector.h"

WordCollector::WordCollector() {
	wordFrequency = new unordered_map<string, int>();
	sortedFrequency = new vector<pair<string, int>>();
}

WordCollector::~WordCollector() {
	delete wordFrequency;
	delete sortedFrequency;
}

bool WordCollector::loadFromfile() {

	for (int i = 0; i < files.size(); i++) {
		string filename = files[i];
		ifstream fin(filename);
		if (!fin) {
			cout << "파일 열기 실패" << endl;
			return false;
		}

		string line;
		while (getline(fin, line)) {
			preprocessLine(line);
		}

		fin.close();
	}
	return true;	// 파일 열기 성공
}

void WordCollector::preprocessLine(const string& line) {
	stringstream ss(line);	// stringstream는 문자열을 스트림처럼 다룰 수 있도록 하는 클래스로, line 문자열을 생성자에 전달하여 초기화한다. ss는 line의 내용을 스트림으로 읽을 수 있다.
	string word;

	while (ss >> word) {	// >> 연산자는 while space를 기준으로 문자열을 분리한다.
		string cleaned = normalizeWord(word);	// 단어별로 정규화
		if (!cleaned.empty())	// 문자열의 길이가 0이 아니면
			(*wordFrequency)[cleaned]++;	// 빈도수 증가
	}
}

string WordCollector::stemWord(const string& word) {
	string result = word;
	int len = (int)result.length();

	// 1. 과거형: -ed
	if (len > 4 && result.substr(len - 2) == "ed") {
		result = result.substr(0, len - 2);
	}

	// 2. 현재분사형: -ing
	else if (len > 5 && result.substr(len - 3) == "ing") {
		result = result.substr(0, len - 3);
	}

	// 3. 복수형: -s (단, -ss는 제외)
	else if (len > 3 && result[len - 1] == 's' && result[len - 2] == 'e') {
		result = result.substr(0, len - 2);
	}

	return result;

}

string WordCollector::normalizeWord(const string& word) {
	if (word.empty())	// 문자열의 길이가 0이면 "" 리턴 
		return "";
	if (isupper((unsigned char)word[0]))  // 첫 글자가 대문자면 제외
		return "";

	string cleaned;

	for (int i = 0; i < word.length(); i++) {
		char ch = word[i];

		if (isalpha((unsigned char)ch))		// 1. 영문자 검사
			cleaned += tolower((unsigned char)ch);	// 2. 소문자 변환
	}
	string result = stemWord(cleaned);

	if (result.length() < 3 || result.length() > 9)	// 3. 길이 검사
		return "";

	return result;
}


void WordCollector::SortByFrequency() {
	if (wordFrequency->empty()) {
		cout << "정규화된 단어가 존재하지 않습니다." << endl;
		return;
	}

	// unorderded_map의 모든 요소를 vector로 복사
	sortedFrequency->assign(wordFrequency->begin(), wordFrequency->end());	//wordFrequency의 첫 번째 원소부터 마지막 원소까지 모든 내용을 가져와 할당하는 메소드

	// 빈도수 기준 내림차순 정렬
	sort(sortedFrequency->begin(), sortedFrequency->end(),
		[](const pair<string, int>& a, const pair<string, int>& b) {	// 람다식. 캡처 없음, 참조 매개 변수 a와 b
			if (a.second != b.second)	// 빈도수가 다른 경우, 빈도수로만 비교
				return a.second > b.second;		// second, 즉 빈도수(int) 기준으로 비교하여 true/false 리턴
			else	// 빈도수가 같은 경우, 단어의 길이도 비교
				return a.first.length() > b.first.length();
		});

	//cout << "총 " << wordFrequency->size() << "개의 고유 단어를 정렬했습니다." << endl;
}

void WordCollector::printTopN(int n) {
	if (sortedFrequency->empty()) {
		cout << "정렬된 데이터가 존재하지 않습니다." << endl;
		return;
	}

	string filename = "WordList.txt";
	ofstream fout(filename);
	if (!fout) {
		cout << filename << " 파일 열기 실패" << endl;
		return;
	}

	//fout << left << setw(8) << "순위" << "\t" << left << setw(10) << "단어" << "\t" << left << stew(10) << "빈도수" << endl;
	//fout << string(40, '-') << endl;

	/*
	for (int i = 0; i < n && i < sortedFrequency->size(); i++) {
		fout << right << setw(4) << i + 1 << ". " << left << setw(10) << (*sortedFrequency)[i].first << "\t\t" << right << setw(5) << (*sortedFrequency)[i].second << "번" << endl;
	}
	*/
	for (int i = 0; i < n && i < sortedFrequency->size(); i++) {
		fout << right << setw(4) << left << setw(10) << (*sortedFrequency)[i].first << "\t\t" << right << setw(5) << (*sortedFrequency)[i].second << endl;
	}

	fout.close();
	//cout << "결과가 " << filename << " 파일에 저장되었습니다." << endl;
}

/*
int main() {
	WordCollector wc;

	wc.files.push_back("Demian.txt");
	wc.files.push_back("TheLittlePrince.txt");

	if (wc.loadFromfile()) {
		wc.SortByFrequency();	// 빈도수 기준 내림차순 정렬
		wc.printTopN(500);		// 상위 15개 출력
	}

	return 0;
}
*/
