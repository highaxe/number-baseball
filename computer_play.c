#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

extern int number_digit;
extern bool debug;

//외부 모듈 함수를 선언
void generate_answer(int digit, int* answer);
int is_game_quit(const char *input);
int validate_input(const char *input, int digit_len);
bool judge(int answer, int guess, int* strike, int* ball, bool print_judge);
int result_screen(int playmod, int number, bool result, int turn, int time_sec);
int save_history(time_t end_time, int playmod, int number, bool result, int turn, int time_sec);

// 글자 색깔
#ifndef COM_TITLE_COL
    #define COM_TITLE_COL "\x1b[38;2;130;210;250m"
#endif
#ifndef GRAY
    #define GRAY "\033[90m"
#endif
#ifndef RESET
    #define RESET "\033[0m"
#endif

void computer_play_mode(void) {

    /*
    1. 게임 초기화 및 난이도 설정
    -난이도에 따라 AI가 한 턴에 얼마 만큼의 후보를 추론할 건지 샘플 설정
    (예를 들어 쉬움은 샘플이 20개, 어려움은 50개)
    -플레이가 맞힐 정답은 my_answer, 컴퓨터가 맞힐 정답은 com_answer로 설정

    2. 컴퓨터 후보 배열 생성
    -3자리라면 123~987까지 504개, 4자리라면 1234~9876까지 3024개를 com_list[] 배열에 저장.
    - possible[] 배열은 생존 여부 배열로 일단 모두 true로 초기화, 이후 추론하고나서 후보가 아닌 경우 false로 바꿔서 후보 제거
    
    3. 턴제 공방 루프(플레이어 턴 -> 컴퓨터 턴)
    1) 플레이어 턴
    싱글 플레이 모드에서처럼 플레이어가 입력한 숫자를 중도 포기 검사>> 유효성 검사>>judge() 함수 호출 >> 결과 출력
    정답일 경우 : 플레이어의 승리 처리(save_history() 호출 후 result screen() 호출)

    2) 컴퓨터 턴
    -살아남은 후보(possible == true)들을 무작위로 섞은 뒤,
    난이도(max_pick)만큼만 추출하여 그중 하나를 컴퓨터 추측값(com_guess)으로 선택
    -judge() 함수 호출하여 판정 및 S/B 획득
    정답일 경우 : 컴퓨터의 승리 처리(save_history() 호출 후 result screen() 호출)
    
    3) 컴퓨터 후보군 소거(오답일 경우 다음 턴을 위한 추론)
    - 살아남은 모든 후보(possible[i] == true)인 num_list[i]를 가상 정답으로 두고
    judge() 함수로 내부 계산 수행
    -실제 판정 결과(com_s, com_b)와 계산 결과(temp_s, temp_b)가 다르면
    정답이 될 수 없으므로 possible[i] = false로 지워서 다음 턴 정답 확률 상승
    
    */


    








    
    int my_answer = 0;                 //내가 맞출 정답 숫자(정수형)
    int com_answer = 0;                //컴퓨터 정답 숫자(정수형)
    int turn = 0;                   //게임 턴 수
    char input[20];                 //사용자 입력을 저장할 문자 배열
    
    generate_answer(number_digit, &my_answer); //내가 맞출 정답 난수 생성
    generate_answer(number_digit, &com_answer); // 컴퓨터가 맞출 정답 난수 생성
    
    time_t start_time = time(NULL);   // 게임 시작 시각 기록
    
    // 화면 클리어
    system("cls");










}