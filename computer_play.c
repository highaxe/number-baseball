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
void sound_strike(void);
void sound_ball(void);
void sound_out(void);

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
    -난이도에 따라 AI가 한 턴에 얼마만큼의 후보를 샘플링해 탐색할지 설정(base_batch)
    (예를 들어 쉬움은 3자리 기준 20개, 어려움은 50개 / 4자리 기준 120개, 300개)
    -플레이가 맞힐 정답은 my_answer, 컴퓨터가 맞힐 정답은 com_answer로 설정

    2. 컴퓨터 후보 배열 생성
    -3자리라면 123~987까지 504개, 4자리라면 1234~9876까지 3024개를 com_list[] 배열에 저장.
    - 매 턴 중복 없이 무작위로 배치(20개 또는 50개)를 추출하기 위해 전체 후보 배열을 셔플(Fisher-Yates)
    - 지금까지의 판정 기록(com_hist_guess, com_hist_s, com_hist_b)과 100% 일치하는 유효 후보만 선별
    
    3. 턴제 공방 루프(플레이어 턴 -> 컴퓨터 턴)
    1) 플레이어 턴
    싱글 플레이 모드에서처럼 플레이어가 입력한 숫자를 중도 포기 검사>> 유효성 검사>>judge() 함수 호출 >> 결과 출력
    정답일 경우 : 플레이어의 승리 처리(save_history() 호출 후 result screen() 호출)

    2) 컴퓨터 턴
   - 지금까지의 판정 기록(com_hist_guess, com_hist_s, com_hist_b)과 100% 일치하는 유효 후보만 선별
    - 선별된 후보 중에서 무작위로 하나를 선택하여 컴퓨터 추측값(com_guess)으로 사용
    - 확인 완료한 구간만큼 search_idx를 전진시킨 뒤 judge() 함수 호출하여 판정 및 S/B 획득
    - 정답일 경우 : 컴퓨터의 승리 처리(save_history() 호출 후 result_screen() 호출)
    
    3) 판정 결과 기록(오답일 경우 다음 턴 샘플 평가용)
    - 오답일 경우 이번 턴의 추측값(com_guess)과 판정 결과(com_s, com_b)를 기록 배열에 저장하여
      다음 턴 샘플에서 최적 후보를 선별하는 기준으로 활용    
    */

    // 1. 난이도 설정
    int level = 0; // 난이도 설정(1~2)
    int base_batch = 20; // 난이도에 따라 컴퓨터 후보 추출 개수 설정(쉬움은 20개, 어려움은 50개)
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
            "   [1] 쉬움 (가끔 실수하는 초보 상대)\n"
            "   [2] 어려움 (경험 많은 고수 상대)\n"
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
            base_batch = 20;      //한 턴에 20개 후보 추론
            break;
        } else if (level == 2) {
            base_batch = 50;      //한 턴에 50개 후보 추론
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
    int ball = 0;               //사운드 재생에 이용
    int strike = 0;                 //사운드 재생에 이용


    generate_answer(number_digit, &my_answer); //내가 맞출 정답 난수 생성
    generate_answer(number_digit, &com_answer); // 컴퓨터가 맞출 정답 난수 생성
    
    //컴퓨터 후보 배열 생성
    int com_list[3024];     //컴퓨터 후보 배열(최대 4자리 수 기준)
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
            total_cnt++;
        }
    }
    
    int batch_size = (number_digit == 3) ? base_batch : (base_batch * 6);   // 3자리 수는 base_batch 그대로, 4자리 수는 후보군이 많으므로 처음 base_batch의 6배
    int remain_cnt = total_cnt;       // 후보군 검색 인덱스

    // 이전 턴 진행 기록을 저장할 배열
    int com_hist_guess[256];
    int com_hist_s[256];
    int com_hist_b[256];
    int hist_cnt = 0;
    
    time_t start_time = time(NULL);   // 게임 시작 시각 기록
    
    // 3. 턴제 공방 루프 ( 플레이어 턴 -> 컴퓨터 턴 )
    turn = 1;
    strcpy(input, (number_digit == 3) ? "123" : "1234");        // 첫 화면 에러 메시지 방지하기 위해 더미값
    char log_list[256][256];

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

        // [2] 컴퓨터 턴
        bool use_hint[256] = {false}; // 쉬움 모드에서 14턴까지 55% 확률로 과거 힌트를 참고할지 여부를 저장하는 배열
        for (int h = 0; h < hist_cnt; h++) {
            // 어려움(level == 2)이거나 쉬움 15턴 이상이면 모든 힌트 100% 반영
            if (level == 2 || turn >= 15 || (rand() % 100) < 55) {
                use_hint[h] = true;
            }
        }
        
        int valid_candidates[3024];
        int valid_cnt = 0;

        for (int i = 0; i < total_cnt; i++) {
            int candidate = com_list[i];
            bool is_consistent = true;

            for (int h = 0; h < hist_cnt; h++) {
                // 이미 불렀던 오답 숫자는 절대 다시 부르지 않음
                if (candidate == com_hist_guess[h]) {
                    is_consistent = false;
                    break;
                }

           // 쉬움 모드에서 14턴까지 55% 확률로 과거 힌트를 참고하지 않음
                if (!use_hint[h]) {
                    continue;
                }

                int temp_s = 0, temp_b = 0;
                judge(candidate, com_hist_guess[h], &temp_s, &temp_b, false);

                if (temp_s != com_hist_s[h] || temp_b != com_hist_b[h]) {
                    is_consistent = false;
                    break;
                }
            }

            if (is_consistent) {
                valid_candidates[valid_cnt++] = candidate;
            }
        }

        // 만약 쉬움 모드 확률 필터링으로 후보가 0개가 되었다면, 전체 미사용 후보 중 무작위 선택
        if (valid_cnt == 0) {
            for (int i = 0; i < total_cnt; i++) {
                bool already_used = false;
                for (int h = 0; h < hist_cnt; h++) {
                    if (com_list[i] == com_hist_guess[h]) {
                        already_used = true;
                        break;
                    }
                }
                if (!already_used) {
                    valid_candidates[valid_cnt++] = com_list[i];
                }
            }
        }

        for (int i = valid_cnt - 1; i > 0; i--) {
            int j = rand() % (i + 1);
            int tmp = valid_candidates[i];
            valid_candidates[i] = valid_candidates[j];
            valid_candidates[j] = tmp;
        }

        int sample_limit = (valid_cnt < batch_size) ? valid_cnt : batch_size;
        int com_guess = valid_candidates[rand() % sample_limit];        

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

        // 오답일 경우 다음 턴 샘플 평가를 위해 이번 턴 결과 기록
        if (hist_cnt < 256) {
            com_hist_guess[hist_cnt] = com_guess;
            com_hist_s[hist_cnt] = com_s;
            com_hist_b[hist_cnt] = com_b;
            hist_cnt++;
        }

        // 디버그 표시용 다음 턴 예상 남은 후보 수 갱신
        int next_remain = 0;
        for (int i = 0; i < total_cnt; i++) {
            bool ok = true;
            for (int h = 0; h < hist_cnt; h++) {
                int ts = 0, tb = 0;
                judge(com_list[i], com_hist_guess[h], &ts, &tb, false);
                if (ts != com_hist_s[h] || tb != com_hist_b[h]) {
                    ok = false;
                    break;
                }
            }
            if (ok) next_remain++;
        }
        remain_cnt = next_remain;



         // 이번 턴 나 & 컴퓨터 결과를 진행 기록 배열에 저장
        if (turn <= 256) {
            char my_res[64];
            char com_res[64];
            judge_string(my_res, my_answer, my_guess);
            judge_string(com_res, com_answer, com_guess);

            sprintf(log_list[turn - 1], "[%d턴] 나: %d (%s) | 컴퓨터: %d (%s)",
                    turn, my_guess, my_res, com_guess, com_res);
        }

        turn++;

    }

}