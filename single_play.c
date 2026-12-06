#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// 다른 모듈 변수
extern int number_digit;
extern bool debug;

//외부 모듈 함수를 선언
void generate_answer(int n, int answer[]);
int is_game_quit(const char *input);
int validate_input(const char *input, int digit_len, bool do_print);
bool judge(int answer, int guess, int* strike, int* ball, bool print_judge);
void judge_string(char* dest, int answer, int guess);
int result_screen(int playmod, int number, bool result, int turn, int time_sec);
int save_history(time_t end_time, int playmod, int number, bool result, int turn, int time_sec);

// 글자 색깔
#ifndef SINGLE_TITLE_COL
    #define SINGLE_TITLE_COL "\x1b[38;2;250;225;180m"
#endif
#ifndef GRAY
    #define GRAY "\033[90m"
#endif
#ifndef RESET
    #define RESET "\033[0m"
#endif



void single_play_mode(void) {

    int answer = 0;                 //정답 숫자(정수형)
    int turn = 1;                   //게임 턴 수
    char input[20] = "";            //사용자 입력을 저장할 문자 배열
    int ball = 0;
    int strike = 0;

    generate_answer(number_digit, &answer);  //정답 난수 생성(FR_003)

    time_t start_time = time(NULL);   // 게임 시작 시각 기록
    
    // 게임 진행 상황 담는 배열 (최대 255턴)
    char turn_log[256][256];

    while (1) {

        // 화면 클리어
        system("cls");
        
        // 화면 출력
        printf(
            "----------------------------------------\n"
            "             [" SINGLE_TITLE_COL "싱글 플레이" RESET "]\n"
            "\n"
            "1~9 사이의 서로 다른 %d자리 숫자를 맞혀보세요\n"
            "(중도 포기: q)\n"
            "\n", number_digit
        );
        
        // 디버그 모드일 시 정답 표시
        if (debug == true) {
            printf(GRAY "[디버그] 정답: %d\n" RESET, answer);
        }

        // 게임 진행 상황 출력
        for (int i = 1; i < 256 && i <= turn - 1; i++) {
            printf("%s", turn_log[i]);
            putchar('\n');
        }

        // 사운드
        if (turn != 1) {
            if (strike != 0) sound_strike();
            if (ball != 0) sound_ball();
            if (strike == 0 && ball == 0) sound_out();
        }

        // 화면 나머지 출력
        printf(
            "\n"
            "----------------------------------------\n"
        );

        // 이전 입력이 존재할 경우에만 에러 메시지 출력
        if (input[0] != '\0') {
            validate_input(input, number_digit, true);
        }

        // 입력받기
        printf("[%d턴] 숫자: ", turn);

        if (scanf("%19s", input) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            continue;
        }

        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);

        // q 입력 시 종료
        if (is_game_quit(input)) {
            return;
        }

        // 디버그 모드 성공/실패
        if (debug == true) {
            if (strcmp(input, "success") == 0) {
                time_t end_time = time(NULL);
                int time_sec = (int)difftime(end_time, start_time);
                result_screen(1, answer, true, turn, time_sec);
                save_history(end_time, 1, answer, true, turn, time_sec);
                return;
            }
        }

        // 유효성 검사
        if (!validate_input(input, number_digit, false)) {
            continue; // turn++ 안하고 while 루프 처음으로 돌아감
        }

        // 판정
        int guess = atoi(input);
        bool correct = judge(answer, guess, &strike, &ball, false);
        
        // 정답일 시 종료
        if (correct) break;

        // 문자열에 저장
        if (turn <= 256) {
            sprintf(turn_log[turn], "[%d턴] %d ", turn, guess);
            judge_string(turn_log[turn] + strlen(turn_log[turn]), answer, guess);
        }

        // 턴 수 증가
        turn++;

    }

    // 루프 탈출 후(정답을 맞춘 경우) 게임 종료 처리
    
    time_t end_time = time(NULL);                           // 게임 종료 시각 기록
    int time_sec = (int)difftime(end_time, start_time);     //플레이 타임 계산

    // 전적 저장 및 결과 화면 출력
    // playmod: 1 (싱글 플레이), result: true (승리)
    save_history(end_time, 1, answer, true, turn, time_sec);
    result_screen(1, answer, true, turn, time_sec); 

}
