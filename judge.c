#include <stdio.h>
#include <stdbool.h>

// 글자 색깔
#ifndef RED
    #define RED "\x1b[38;2;250;70;70m"
#endif
#ifndef BALL_COL
    #define BALL_COL "\x1b[38;2;100;250;50m"
#endif
#ifndef STRIKE_COL
    #define STRIKE_COL "\x1b[38;2;250;250;50m"
#endif
#ifndef RESET
    #define RESET "\033[0m"
#endif

//game_option.c에 선언된 변수를 가져오기
extern int number_digit;

/*
int answer;
정답 숫자

int guess;
플레이어or컴퓨터가 입력한 추측 숫자 (예를 들어 345)

int* strike
계산된 스트라이크 개수를 저장할 변수의 주소, 함수는 한 개의 return만 반환하기에 포인터 사용

int* ball
계산된 볼 개수를 저장할 변수의 주소, 함수는 한 개의 return만 반환하기에 포인터 사용

bool print_judge
false - 화면 출력 안 함 (컴퓨터 AI 내부 추론 계산용)
true  - 판정 결과를 화면에 출력함
*/

/* 함수 Return value
false - 오답 (스트라이크 개수 < number_digit)
true  - 정답 (스트라이크 개수 == number_digit)
*/

bool judge(int answer, int guess, int* strike, int* ball, bool print_judge) {
    int ans_arr[10] = {0};
    int guess_arr[10] = {0};

    int temp_ans = answer;
    int temp_guess = guess;

    // answer와 guess를 자릿수만큼 배열로 분리하는 과정
    for (int i = number_digit - 1; i >= 0; i--) {
        ans_arr[i] = temp_ans % 10;
        temp_ans = temp_ans / 10;

        guess_arr[i] = temp_guess % 10;
        temp_guess = temp_guess / 10;
    }

    int s_cnt = 0;
    int b_cnt = 0;

    for (int i = 0; i < number_digit; i++) {
        for (int j = 0; j < number_digit; j++) {
            if (guess_arr[i] == ans_arr[j]) {
                if (i == j) {
                    s_cnt++;
                }
                else {
                    b_cnt++;
                }
            }
        }
    }

    if (strike != NULL) *strike = s_cnt;
    if (ball != NULL) *ball = b_cnt;

    
    if (print_judge) {
        if (s_cnt == 0 && b_cnt == 0) {
            printf(RED "OUT\n" RESET);
            sound_out();
        }
        else {
            printf(STRIKE_COL "%dS " RESET, s_cnt);
            printf(BALL_COL "%dB " RESET, b_cnt);
            putchar('\n');

            // 스트라이크 효과음
            if (s_cnt > 0) {
                sound_strike();
            }

            // 볼 효과음
            if (b_cnt > 0) {
                sound_ball();
            }
        }
    }
    return (s_cnt == number_digit);
}

// 문자열에 판정을 저장함
void judge_string(char* dest, int answer, int guess) {
    int answer_arr[4] = {0};
    int guess_arr[4] = {0};

    // answer, guess 배열로 분리
    for (int i = number_digit - 1; i >= 0; i--) {
        answer_arr[i] = answer % 10;
        answer /= 10;
        guess_arr[i] = guess % 10;
        guess /= 10;
    }

    for (int i = 0; i < number_digit; i++) {
        printf("%d", answer_arr[i]);
        printf("%d", guess_arr[i]);
    }

    int s_count = 0;
    int b_count = 0;

    for (int i = 0; i < number_digit; i++) {
        for (int j = 0; j < number_digit; j++) {
            if (guess_arr[i] == answer_arr[j]) {
                if (i == j) {
                    s_count++;
                }
                else {
                    b_count++;
                }
            }
        }
    }

    if (s_count == 0 && b_count == 0) {
        sprintf(dest, RED "OUT" RESET);
    }
    else {
        sprintf(dest, STRIKE_COL "%dS " RESET BALL_COL "%dB " RESET,
                s_count, b_count);
    }
}