#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>

extern int number_digit;
extern bool debug;

//외부 모듈 함수를 선언
void generate_answer(int digit, int* answer);
int is_game_quit(const char *input);
int validate_input(const char *input, int digit_len, bool do_print);
bool judge(int answer, int guess, int* strike, int* ball, bool print_judge);
void judge_string(char* dest, int answer, int guess);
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

    // 1. 난이도 설정
    int level = 0; // 난이도 설정(1~2)
    int max_pick = 20; // 난이도에 따라 컴퓨터 후보 추출 개수 설정(쉬움은 20개, 어려움은 50개)
    int filter_rate = 60; // 난이도에 따라 후보 소거 확률 설정(쉬움은 60%, 어려움은 80%)
    bool wrong_level = false; // 난이도 입력 오류 여부
    
    while(1){
    // 화면 클리어
    system("cls");
    printf(
            "----------------------------------------\n"
            "             [" COM_TITLE_COL "컴퓨터 대전" RESET "]\n"
            "\n"
            "   컴퓨터 난이도를 선택하세요\n"
            "\n"
            "   [0] 메뉴로 돌아가기\n"
            "   [1] 쉬움 (한 턴에 20개 후보 추론)\n"
            "   [2] 어려움 (한 턴에 50개 후보 추론)\n"
            "\n"
            "----------------------------------------\n"
        );

        if (wrong_level) {
            printf("잘못된 입력입니다. 0, 1, 2 중에서 선택해주세요.\n");
            wrong_level = false;
        }

        printf("선택: ");
        if (scanf("%d", &level) != 1) {             //입력이 정수가 아닌 경우
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            wrong_level = true;
            continue;
        }
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);

        if (level == 0) {
            return; // 메인 메뉴 복귀
        } else if (level == 1) {
            max_pick = 20;      //한 턴에 20개 후보 추론
            filter_rate = 60;   //쉬움 난이도의 후보 소거 확률
            break;
        } else if (level == 2) {
            max_pick = 50;      //한 턴에 50개 후보 추론
            filter_rate = 80;   //어려움 난이도의 후보 소거 확률
            break;
        } else {
            wrong_level = true; // 0,1,2 외의 입력하면 다시 입력하도록
        }
    }  
    
    // 2. 정답 생성 및 후보 배열 초기화

    // 게임 변수 초기화
    int my_answer = 0;                 //내가 맞출 정답 숫자(정수형)
    int com_answer = 0;                //컴퓨터 정답 숫자(정수형)
    int turn = 0;                   //게임 턴 수
    char input[20];                 //사용자 입력을 저장할 문자 배열
    int ball, strike;               //사운드 재생에 이용

    generate_answer(number_digit, &my_answer); //내가 맞출 정답 난수 생성
    generate_answer(number_digit, &com_answer); // 컴퓨터가 맞출 정답 난수 생성
    
    //컴퓨터 후보 배열 생성
    int com_list[3024];     //컴퓨터 후보 배열(최대 4자리 수 기준)
    bool possible[3024];    //컴퓨터 후보 생존 여부 배열
    int total_cnt = 0;      // 전체 후보 개수

    int start_num = (number_digit == 3) ? 123 : 1234;       // 후보 배열 시작 숫자, 자릿 수 3이면 123, 4이면 1234
    int end_num = (number_digit == 3) ? 987 : 9876;         // 후보 배열 끝 숫자, 자릿 수 3이면 987, 4이면 9876

    for (int num = start_num; num <= end_num; num++) {          // 시작 숫자부터 끝 숫자까지 반복
        int temp = num;                                       
        int used[10] = {0};                                     // 0~9까지 숫자 사용 여부를 저장할 배열, 초기값은 모두 0

        bool valid_check = true;

        for (int i = 0; i < number_digit; i++) {
            int d = temp % 10;            // 예를 들어 temp가 123이면 d는 3, 2, 1 순으로 나옴 
            if (d == 0 || used[d] == 1) { // 0 포함 또는 중복 숫자 제외
                valid_check = false;
                break;
            }
            used[d] = 1;        // 해당 숫자를 사용했음 표시
            temp /= 10;
        }

        if (valid_check) {
            com_list[total_cnt] = num;      // 합격한 숫자를 후보 배열에 저장
            possible[total_cnt] = true;     // total_cnt번째 후보는 살아있다고 표시
            total_cnt++;
        }
    }

    time_t start_time = time(NULL);   // 게임 시작 시각 기록

    int remain_cnt = total_cnt;       // 남은 후보 개수 초기화, 처음에는 전체 후보 수와 동일
    
    // 3. 턴제 공방 루프 ( 플레이어 턴 -> 컴퓨터 턴 )
    turn = 1;
    strcpy(input, (number_digit == 3) ? "123" : "1234");        // 첫 화면 에러 메시지 방지하기 위해 더미값
    char log_list[256][512];      // 매 턴 진행 기록 저장 배열

    while (1) {
        // 화면 클리어 및 상단 UI 출력
        system("cls");
        printf(
            "----------------------------------------\n"
            "             [" COM_TITLE_COL "컴퓨터 대전" RESET "]\n"
            "\n"
            "1~9 사이의 서로 다른 %d자리 숫자를 맞혀보세요\n"
            "(중도 포기: q)\n"
            "\n", number_digit
        );
      
        // 디버그 모드일 시 양쪽 정답 및 남은 후보 수 표시
        if (debug == true) {
            
            printf(GRAY "[디버그] 내 정답: %d / 컴퓨터 정답: %d (남은 후보: %d개)\n" RESET,
                   my_answer, com_answer, remain_cnt);
        }

        // 이전 턴 진행 기록 출력
        for (int i = 0; i < 256 && i < turn - 1; i++) {
            printf("%s\n", log_list[i]);
        }

        printf(
            "\n"
            "----------------------------------------\n"
        );

        // 사운드
        if (turn != 1) {
            if (strike != 0) sound_strike();
            if (ball != 0) sound_ball();
            if (strike == 0 && ball == 0) sound_out();
        }

        validate_input(input, number_digit, true);        // 직전 턴 입력 오류 있으면 오류 메시지 출력

        // [1] 플레이어 턴 입력
        printf("[%d턴] 숫자: ", turn);
        if (scanf("%19s", input) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            continue;
        }
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);

        // 중도 포기 검사
        if (is_game_quit(input)) {
            return;
        }

        // 디버그 모드 성공/실패
        if (debug == true) {
            if (strcmp(input, "success") == 0) {
                time_t end_time = time(NULL);
                int time_sec = (int)difftime(end_time, start_time);
                result_screen(2, my_answer, true, turn, time_sec);
                save_history(end_time, 2, my_answer, true, turn, time_sec);
                return;
            }
            else if (strcmp(input, "fail") == 0) {
                time_t end_time = time(NULL);
                int time_sec = (int)difftime(end_time, start_time);
                result_screen(2, my_answer, false, turn, time_sec);
                save_history(end_time, 2, my_answer, false, turn, time_sec);
                return;
            }
        }

        // 유효성 검사 (실패 시 턴 증가 없이 다시 입력)
        if (!validate_input(input, number_digit, false)) {
            continue;
        }

        // 플레이어 판정
        int my_guess = atoi(input);
        bool my_win = judge(my_answer, my_guess, &strike, &ball, false);

        // 플레이어가 먼저 정답을 맞힌 경우, 플레이어 승리
        if (my_win) {
            // 게임 종료 처리
            time_t end_time = time(NULL);
            int time_sec = (int)difftime(end_time, start_time);
            save_history(end_time, 2, my_answer, true, turn, time_sec);
            result_screen(2, my_answer, true, turn, time_sec);
            return;
        }

        // [2] 컴퓨터 턴: 살아남은 후보 중 난이도(max_pick) 범위 내에서 무작위 1개 선택
        int limit = (remain_cnt < max_pick) ? remain_cnt : max_pick;    // 남은 후보가 max_pick보다 작으면 남은 후보 수만큼을 limit로 설정
        int target = rand() % limit;        // 0부터 limit-1까지의 난수 생성, target번째 살아남은 후보를 선택
        int cnt = 0;
        int com_guess = 0;

        for (int i = 0; i < total_cnt; i++) {
            if (possible[i]) {
                if (cnt == target) {
                    com_guess = com_list[i];
                    break;
                }
                cnt++;
            }
        }

        // 컴퓨터 판정
        int com_s = 0, com_b = 0;
        bool com_win = judge(com_answer, com_guess, &com_s, &com_b, false); //print_judge는 false로 설정해서 판정 결과 화면 출력 X

        // 컴퓨터가 먼저 정답을 맞힌 경우, 플레이어 패배
        if (com_win) {
            // 게임 종료 처리
            time_t end_time = time(NULL);
            int time_sec = (int)difftime(end_time, start_time);
            save_history(end_time, 2, my_answer, false, turn, time_sec);
            result_screen(2, my_answer, false, turn, time_sec);
            return;
        }

        // [3] 컴퓨터가 후보군을 소거
        for (int i = 0; i < total_cnt; i++) {   
            if (possible[i]) {
                int temp_s = 0, temp_b = 0;             // 후보군 소거 위한 임시 S/B 변수
                judge(com_list[i], com_guess, &temp_s, &temp_b, false); // 가상 정답(com_list[i])과 컴퓨터 추측값(com_guess)으로 판정 수행

                if (temp_s != com_s || temp_b != com_b) {
                    if (com_list[i] == com_guess || rand() % 100 < filter_rate) {     // 방금 추측한 오답(com_guess)은 무조건 제거, 나머지는 소거 확률에 따라 제거
                        possible[i] = false;                // 후보군 소거
                        remain_cnt--;                       // 후보군 소거 시 남은 후보 수 감소
                }
            }
            }
        }


         // 이번 턴 나 & 컴퓨터 결과를 진행 기록 배열에 저장
        if (turn <= 256) {
            char my_res[256];
            char com_res[256];
            judge_string(my_res, my_answer, my_guess);
            judge_string(com_res, com_answer, com_guess);

            sprintf(log_list[turn - 1], "[%d턴] 나: %d (%s) | 컴퓨터: %d (%s)",
                    turn, my_guess, my_res, com_guess, com_res);
        }

        turn++;

    };

}