
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_TURNS 10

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
    int turns_used = 0;
    bool correct = false;

    // 정답 숫자 생성
    generate_answer(number_digit, &answer);

    // 시작 시간
    time_t start_time = time(NULL);

    // 화면 클리어
    system("cls");
    

    printf(
        "----------------------------------------\n"
        "             [" TURN_LIMIT_TITLE_COL "턴 제한 모드" RESET "]\n"
        "\n"
        "%d턴 안에 정답을 맞혀보세요!\n"
        "(중도 포기: q)\n"
        "\n", MAX_TURNS
    );

    // 디버그 모드 정답 표시
    if (debug == true) {
        printf(GRAY "[디버그] 정답: %d\n" RESET, answer);
    }

    // 턴
    while (turns_used < MAX_TURNS) {

        // printf("\n남은 턴: %d\n", MAX_TURNS - turns_used);
        printf("[%d턴] 숫자: ", turns_used + 1);

        // 입력
        char input[100];
        scanf("%s", input);
        int ch;
        while ((ch = getchar() != '\n') && ch != EOF);

        // 'q' 입력 시 게임 종료
        if (is_game_quit(input)) {
            return;
        }

        // 유효하지 않은 입력일 시 다시 입력
        if (!validate_input(input, number_digit)) {
            continue;
        }

        turns_used++;

        // 판정
        int guess = atoi(input);
        correct = judge(answer, guess, NULL, NULL, true);

        // 정답
        if (correct) {
            break;
        }
    }

    // 플레이 시간
    int end_time = time(NULL);
    int time_sec = (int)difftime(end_time, start_time);

    // 결과 저장
    save_history(end_time, 3, answer, correct, turns_used, time_sec);

    // 결과 화면
    result_screen(3, answer, correct, turns_used, time_sec);
}