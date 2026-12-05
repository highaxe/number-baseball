
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>

#define MAX_TURNS 10

// 다른 모듈 함수 변수 선언
extern int number_digit;
extern bool debug;

void generate_answer(int n, int answer[]);
bool judge(int answer, int guess, int* strike, int* ball, bool print_judge);
int result_screen(int playmod, int number, bool result, int turn, int time_sec);
int save_history(time_t end_time, int playmod, int number, bool result, int turn, int time_sec);

// 글자 색깔
#ifndef TURN_LIMIT_TITLE_COL
    #define TURN_LIMIT_TITLE_COL "\x1b[38;2;225;175;250m"
#endif
#ifndef GRAY
    #define GRAY "\033[90m"
#endif
#ifndef RESET
    #define RESET "\033[0m"
#endif



void turn_limit_mode(void) {

    int answer = 0;
    int turn = 1;
    bool correct = false;

    // 정답 숫자 생성
    generate_answer(number_digit, &answer);

    // 시작 시간
    time_t start_time = time(NULL);

    // 입력값 배열
    char input[100] = "";

    // 게임 진행 상황 담는 배열
    char arr[10][64];

    // 턴
    while (turn <= MAX_TURNS) {

        // 화면 클리어
        system("cls");

        // 화면 출력
        printf(
            "----------------------------------------\n"
            "             [" TURN_LIMIT_TITLE_COL "턴 제한 모드" RESET "]\n"
            "\n"
            "%d턴 안에 정답을 맞혀보세요!\n"
            "(중도 포기: q)\n"
            "\n", MAX_TURNS
        );

        // 디버그 모드일 시 정답 표시
        if (debug == true) {
            printf(GRAY "[디버그] 정답: %d\n" RESET, answer);
        }

        // 게임 진행 상황 출력
        for (int i = 0; i < turn - 1; i++) {
            printf("%s", arr[i]);
            putchar('\n');
        }

        // 화면 나머지 출력
        printf(
            "\n"
            "----------------------------------------\n"
        );

        // 이전 입력이 존재할 경우에만 에러 메시지 출력
        if (input[0] != '\0') {
                validate_input(input, number_digit);
        }

        // 입력받기
        printf("[%d턴] 숫자: ", turn);
        if (scanf("%99s", input) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
        }
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);

        // 'q' 입력 시 게임 종료
        if (is_game_quit(input)) {
            return;
        }

        // 디버그 모드 성공/실패
        if (debug == true) {
            if (strcmp(input, "success") == 0) {
                time_t end_time = time(NULL);
                int time_sec = (int)difftime(end_time, start_time);
                result_screen(3, answer, true, turn, time_sec);
                save_history(end_time, 3, answer, true, turn, time_sec);
                return;
            }
            else if (strcmp(input, "fail") == 0) {
                time_t end_time = time(NULL);
                int time_sec = (int)difftime(end_time, start_time);
                result_screen(3, answer, false, turn, time_sec);
                save_history(end_time, 3, answer, false, turn, time_sec);
                return;
            }
        }

        // 유효하지 않은 입력일 시 다시 입력
        if (!validate_input(input, number_digit)) {
            continue;
        }

        // 판정
        int guess = atoi(input);
        correct = judge(answer, guess, NULL, NULL, true);

        // 정답일 시 종료
        if (correct) {
            break;
        }

        // 문자열에 저장
        sprintf(arr[turn - 1], "[%d턴] %d ", turn, guess);
        judge_string(arr[turn - 1] + strlen(arr[turn - 1]), answer, guess);
        
        // 최대 턴에 도달하면 게임 종료
        if(turn >= MAX_TURNS){
            break;
        }

        // 다음 턴
        turn++;
    }

    // 플레이 시간
    time_t end_time = time(NULL);
    int time_sec = (int)difftime(end_time, start_time);

    // 결과 저장
    save_history(end_time, 3, answer, correct, turn, time_sec);

    // 결과 화면
    result_screen(3, answer, correct, turn, time_sec);
}
