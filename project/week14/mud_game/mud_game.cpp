#include <iostream>
#include <string>
#include <windows.h>
#include <fstream>
using namespace std;

const int mapX = 5;
const int mapY = 5;

// 사용자 정의 함수
bool checkXY(int user_x, int mapX, int user_y, int mapY);
void displayMap(int map[][mapX], int user_x, int user_y);
bool checkGoal(int map[][mapX], int user_x, int user_y);
bool HPCheck(int userHP);

// 메인  함수
int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);


	// 0은 빈 공간, 1은 아이템, 2는 적, 3은 포션 4는 목적지
	//week14 mud 확장 숙제 - map.txt파일 읽기 + 예외 처리
	int map[mapY][mapX] = { 0 };

	ifstream is{"map.txt"};
	if (!is.is_open()) { // 예외처리 1: 파일 열기 실패
		cerr << "[오류] map.txt 파일을 열 수 없습니다." << endl;
		return 1;
	}

	for (int y = 0; y < mapY; y++) {
		for (int x = 0; x < mapX; x++) {
			is >> map[y][x];
			if (map[y][x] < 0 || map[y][x] > 4) { // 예외처리 2: 허용 범위(0~4) 벗어난 값
				cerr << "[오류] 허용되지 않는 맵 값(" << map[y][x] << ")이 있습니다. (" << y << "행, " << x << "열)" << endl;
				return 1;
			}
		}
	}
	is.close();
	//mud 확장 숙제

	// 유저의 위치를 저장할 변수
	int user_x = 0; // 가로 번호
	int user_y = 0; // 세로 번호

    //1.유저는 체력 20을 가지고 게임 시작
    int userHP = 20;

	// 게임 시작 
	while (1) { // 사용자에게 계속 입력받기 위해 무한 루프

		// 사용자의 입력을 저장할 변수
		string user_input = "";
        //6.처음 명령문을 입력 받을 때마다 HP 함께 출력
		cout << "현재 HP : " << userHP <<" 명령어를 입력하세요 (상,하,좌,우,지도,종료): ";
		cin >> user_input;

		if (user_input == "상") {
			// 위로 한 칸 올라가기
			user_y -= 1;
			bool inMap = checkXY(user_x, mapX, user_y, mapY);
			if (inMap == false) {
                //2.지도 밖으로 나가면 에러 메세지
				cout << "맵을 벗어났습니다. 다시 돌아갑니다." << endl;
				user_y += 1;
			}
			else {
				cout << "위로 한 칸 올라갑니다." << endl;
				displayMap(map, user_x, user_y);
                userHP -= 1; //5. 사용자가 이동할 때 마다 사용자 체력 1씩 감소
			}
		}
		else if (user_input == "하") {
			// TODO: 아래로 한 칸 내려가기
			user_y += 1;
			bool inMap = checkXY(user_x, mapX, user_y, mapY);
			if (inMap == false) {
				cout << "맵을 벗어났습니다. 다시 돌아갑니다." << endl;
				user_y -= 1;
			}
			else {
				cout << "아래로 한 칸 내려갑니다." << endl;
				displayMap(map, user_x, user_y);
                userHP -= 1;
			}
		}
		else if (user_input == "좌") {
			// TODO: 왼쪽으로 이동하기
			user_x -= 1;
			bool inMap = checkXY(user_x, mapX, user_y, mapY);

			if (inMap == false) {
				cout << "맵을 벗어났습니다. 다시 돌아갑니다." << endl;
				user_x += 1;
			}
			else {
				cout << "왼쪽으로 이동합니다." << endl;
				displayMap(map, user_x, user_y);
                userHP -= 1;
			}
		}
		else if (user_input == "우") {
			// TODO: 오른쪽으로 이동하기
			user_x += 1;
			bool inMap = checkXY(user_x, mapX, user_y, mapY);
			if (inMap == false) {
				cout << "맵을 벗어났습니다. 다시 돌아갑니다." << endl;
				user_x -= 1;
			}
			else {
				cout << "오른쪽으로 이동합니다." << endl;
				displayMap(map, user_x, user_y);
                userHP -= 1;
			}
		}
		else if (user_input == "지도") {
			// TODO: 지도 보여주기 함수 호출
			displayMap(map, user_x, user_y);
		}
		else if (user_input == "종료") {
			cout << "종료합니다.";
			break;
		}
		else {
			cout << "잘못된 입력입니다." << endl;
			continue;
		}

		// 목적지에 도달했는지 체크
		bool finish = checkGoal(map, user_x, user_y);
		if (finish == true) {
			cout << "목적지에 도착했습니다! 축하합니다!" << endl;
			cout << "게임을 종료합니다." << endl;
			break;
		}

        //7.HP가 0이 되면 "실패"를 출력하고 종료
        bool alive = HPCheck(userHP);
        if (alive == false){
            cout << "HP가 0 이하가 되었습니다. 실패했습니다.";
            cout << "게임을 종료합니다.";
            break;
        }

        //8.무기/갑옷, 포션, 적을 만났을 때 그에 대한 메시지를 출력
        for (int i = 0; i < mapX; i++){
            for (int j = 0; j < mapY; j++){
                //아이템
                if ((i == user_x) && (j == user_y) && (map[j][i] == 1)){
                    cout << "아이템이 있습니다."<< endl;
                }
                //적
                if ((i == user_x) && (j == user_y) && (map[j][i] == 2)){
                    cout << "적이 있습니다. HP가 2 줄어듭니다." << endl;
                    userHP -= 2;
                }
                //포션
                if ((i == user_x) && (j == user_y) && (map[j][i] == 3)){
                    cout << "포션이 있습니다. HP가 2 늘어납니다." << endl;
                    userHP += 2;
                }
            }
        }

	}
	return 0;
}


// 지도와 사용자 위치 출력하는 함수
void displayMap(int map[][mapX], int user_x, int user_y) {
	for (int i = 0; i < mapY; i++) {
		for (int j = 0; j < mapX; j++) {
			if (i == user_y && j == user_x) {
				cout << " USER |"; // 양 옆 1칸 공백
			}
			else {
				int posState = map[i][j];
				switch (posState) {
				case 0:
					cout << "      |"; // 6칸 공백
					break;
				case 1:
					cout << "아이템|";
					break;
				case 2:
					cout << "  적  |"; // 양 옆 2칸 공백
					break;
				case 3:
					cout << " 포션 |"; // 양 옆 1칸 공백
					break;
				case 4:
					cout << "목적지|";
					break;
				}
			}
		}
		cout << endl;
		cout << " -------------------------------- " << endl;
	}
}

// 이동하려는 곳이 유효한 좌표인지 체크하는 함수
bool checkXY(int user_x, int mapX, int user_y, int mapY) {
	bool checkFlag = false;
	if (user_x >= 0 && user_x < mapX && user_y >= 0 && user_y < mapY) {
		checkFlag = true;
	}
	return checkFlag;
}

// 유저의 위치가 목적지인지 체크하는 함수
bool checkGoal(int map[][mapX], int user_x, int user_y) {
	// 목적지 도착하면
	if (map[user_y][user_x] == 4) {
		return true;
	}
	return false;
}

//유저의 HP가 0인지 확인하는 함수
bool HPCheck(int userHP){
    if (userHP <= 0){
        return false;
    }
    else return true;
};