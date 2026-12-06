#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>



// 글자 색깔
#ifndef MYSTERY_TITLE_COL
    #define MYSTERY_TITLE_COL "\x1b[38;2;150;25;150m"
#endif
#ifndef OUT_COL
    #define OUT_COL "\x1b[38;2;250;0;0m"
#endif
#ifndef BALL_COL
    #define BALL_COL "\x1b[38;2;0;250;0m"
#endif
#ifndef STRIKE_COL
    #define STRIKE_COL "\x1b[38;2;250;250;0m"
#endif
#ifndef ON_COL
    #define ON_COL "\x1b[38;2;50;250;50m"
#endif
#ifndef OFF_COL
    #define OFF_COL "\x1b[38;2;250;50;50m"
#endif
#ifndef GRAY
    #define GRAY "\033[90m"
#endif
#ifndef RESET
    #define RESET "\033[0m"
#endif


extern int number_digit;
extern bool debug;

int rule_enabled[9] = {1, 1, 1, 1, 1, 1, 1, 1, 1};
int mystery_max_turn = 30;
int mystery_difficulty = 2;

const char* mystery_names[4] = {
    "쉬움", "보통", "어려움", "극한"
};

int mystery_turns[4] = {40, 30, 20, 10};

void generate_answer(int digit, int* answer);
int is_game_quit(const char* input);
int validate_input(const char* input, int digit_len, bool do_print);
bool judge(int answer, int guess, int* strike, int* ball, bool print_judge);


void mystery_mode(void) {
    int rule;
    int answer = 0, guess;
    int strike, ball;
    int turn = 1;
    int ban_number;
    int fix_position;
    int fix_number;
    int min_sum;
    int max_sum;
    int lower_sum;
    int upper_sum;
    int sum;
    int valid;
    char input[20] = "";
    bool correct;

    generate_answer(number_digit, &answer);

    // 시작 시간
    time_t start_time = time(NULL);

    // 게임 진행 상황 담는 배열 (최대 40턴)
    char turn_log[41][256];

    // 유효하지 않은 입력일 시 규칙을 새로 정하지 않음
    bool invalid_input = false;

    // 에러 메시지 화면 아래에 표시
    int printno = 0;

    while (turn <= mystery_max_turn) {


        // 화면 클리어
        system("cls");


        // 화면 출력
        printf(
            "----------------------------------------\n"
            "             [" MYSTERY_TITLE_COL "미스터리 모드" RESET "]\n"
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
        for (int i = 1; i <= turn - 1; i++) {
            printf("%s", turn_log[i]);
            putchar('\n');
        }
        putchar('\n');

        // 사운드
        if (invalid_input == false && turn != 1) {
            if (strike != 0) sound_strike();
            if (ball != 0) sound_ball();
            if (strike == 0 && ball == 0) sound_out();
        }

        // 현재 턴 출력
        printf("%d / %d턴\n", turn, mystery_max_turn);

        // 화면 나머지 출력
        printf(
            "\n"
            "----------------------------------------\n"
        );

        // 새 턴일 때 규칙 고르기
        if (invalid_input == false) {
            do {
                rule = rand() % 9;
            } while (rule_enabled[rule] == 0);
        }
        
        // 규칙 출력
        if (rule == 0) {
            printf("[제한 없음]\n");
        }
        else if (rule == 1) {
            printf("[스트라이크만 표시]\n");
        }
        else if (rule == 2) {
            printf("[볼만 표시]\n");
        }
        else if (rule == 3) {
            // 새 턴일 때만 재설정
            if (invalid_input == false) {
                ban_number = rand() % 9 + 1;
            }

            printf("[숫자 금지] 숫자 %d를 사용할 수 없습니다.\n", ban_number);
        }
        else if (rule == 4) {
            // 새 턴일 때만 재설정
            if (invalid_input == false) {
                fix_position = rand() % number_digit;
                fix_number = rand() % 9 + 1;
            }

            printf("[위치 고정] %d번째 숫자는 %d여야 합니다.\n",
                fix_position + 1, fix_number);
        }
        else if (rule == 5) {
            // 새 턴일 때만 재설정
            if (invalid_input == false) {
                min_sum = number_digit * (number_digit + 1) / 2;
                max_sum = number_digit * (19 - number_digit) / 2;

                lower_sum = min_sum + rand() % (max_sum - min_sum - 6 + 1);
                upper_sum = lower_sum + 6;    
            }
            
            printf("[합계 범위] 각 자릿수의 합은 %d 이상 %d 이하여야 합니다.\n",
                lower_sum, upper_sum);
        }
        else if (rule == 6) {
            printf("[오름차순] 숫자를 오름차순으로 입력해야 합니다.\n");
        }
        else if (rule == 7) {
            printf("[내림차순] 숫자를 내림차순으로 입력해야 합니다.\n");
        }
        else if (rule == 8) {
            printf("[통합 판정] 스트라이크와 볼의 합만 공개됩니다.\n");
        }

        // 에러 메시지 출력
        if (printno == 1) printf("금지된 숫자가 포함되어 있습니다.\n");
        else if (printno == 2) printf("고정된 위치의 숫자가 올바르지 않습니다.\n");
        else if (printno == 3) printf("숫자의 합이 지정된 범위를 벗어났습니다.\n");
        else if (printno == 4) printf("숫자를 오름차순으로 입력해야 합니다.\n");
        else if (printno == 5) printf("숫자를 내림차순으로 입력해야 합니다.\n");
        printno = 0;

        if (input[0] != '\0') {
            validate_input(input, number_digit, true);
        }

        // 입력받기
        printf("입력: ");

        if (scanf("%19s", input) == EOF) {
            return;
        }
        
        int c;
        while ((c = getchar()) != '\n' && c != EOF);

        // 'q' 입력 시 종료
        if (is_game_quit(input)) {
            return;
        }

        // 디버그 모드 성공/실패
        if (debug == true) {
            if (strcmp(input, "success") == 0) {
                time_t end_time = time(NULL);
                int time_sec = (int)difftime(end_time, start_time);
                result_screen(4, answer, true, turn, time_sec);
                save_history(end_time, 4, answer, true, turn, time_sec);
                return;
            }
            else if (strcmp(input, "fail") == 0) {
                time_t end_time = time(NULL);
                int time_sec = (int)difftime(end_time, start_time);
                result_screen(4, answer, false, turn, time_sec);
                save_history(end_time, 4, answer, false, turn, time_sec);
                return;
            }
        }

        // 유효성 검사
        if (!validate_input(input, number_digit, false)) {
            invalid_input = true;
            continue;
        }

        // 금지 숫자 검사
        if (rule == 3) {
            valid = 1;

            for (int i = 0; i < number_digit; i++) {
                if (input[i] - '0' == ban_number) {
                    valid = 0;
                    break;
                }
            }

            if (valid == 0) {
                printno = 1;
                invalid_input = true;
                continue;
            }
        }
        // 고정 위치 검사
        else if (rule == 4) {
            if (input[fix_position] - '0' != fix_number) {
                printno = 2;
                invalid_input = true;
                continue;
            }
        }
        // 합계 제한 검사
        else if (rule == 5) {
            sum = 0;

            for (int i = 0; i < number_digit; i++) {
                sum += input[i] - '0';
            }

            if (sum < lower_sum || sum > upper_sum) {
                printno = 3;
                invalid_input = true;
                continue;
            }
        }
        // 오름차순 검사
        if (rule == 6) {
            valid = 1;

            for (int i = 0; i < number_digit - 1; i++) {
                if (input[i] >= input[i + 1]) {
                    valid = 0;
                    break;
                }
            }

            if (valid == 0) {
                printno = 4;
                invalid_input = true;
                continue;
            }
        }
        // 내림차순 검사
        if (rule == 7) {
            valid = 1;

            for (int i = 0; i < number_digit - 1; i++) {
                if (input[i] <= input[i + 1]) {
                    valid = 0;
                    break;
                }
            }

            if (valid == 0) {
                printno = 5;
                invalid_input = true;
                continue;
            }
        }

        // 유효한 입력
        invalid_input = false;


        guess = atoi(input);

        correct = judge(answer, guess, &strike, &ball, false);


        // 문자열에 저장
        sprintf(turn_log[turn], "[%d턴] %d ", turn, guess);
        char* p = turn_log[turn] + strlen(turn_log[turn]);
        
        // 스트라이크만 표시
        if (rule == 1) {
            // 스트라이크
            sprintf(p, STRIKE_COL "S ");
            p += strlen(p);
            for (int i = 0; i < strike; i++) {
                sprintf(p, "%s", "●");
                p += strlen(p);
            }
            for (int i = 0; i < number_digit - strike; i++) {
                sprintf(p, "%s", "○");
                p += strlen(p);
            }
            // 볼
            sprintf(p, BALL_COL " B  ? ");
            p += strlen(p);
            // 아웃
            sprintf(p, OUT_COL " O  ? " RESET);
        }
        // 볼만 표시
        else if (rule == 2) {
            // 스트라이크
            sprintf(p, STRIKE_COL "S  ? ");
            p += strlen(p);
            // 볼
            sprintf(p, BALL_COL " B ");
            p += strlen(p);
            for (int i = 0; i < ball; i++) {
                sprintf(p, "%s", "●");
                p += strlen(p);
            }
            for (int i = 0; i < number_digit - ball; i++) {
                sprintf(p, "%s", "○");
                p += strlen(p);
            }
            // 아웃
            sprintf(p, OUT_COL " O  ? " RESET);
        }
        // 스트라이크, 볼 합
        else if (rule == 8) {
            // 스트라이크, 볼
            sprintf(p, STRIKE_COL "S" RESET " + " BALL_COL "B " RESET);
            p += strlen(p);
            for (int i = 0; i < strike + ball; i++) {
                sprintf(p, "%s", "●");
                p += strlen(p);
            }
            for (int i = 0; i < number_digit * 2 - (strike + ball); i++) {
                sprintf(p, "%s", "○");
                p += strlen(p);
            }
            // 아웃
            sprintf(p, OUT_COL " O ");
            p += strlen(p);
            for (int i = 0; i < number_digit - (strike + ball); i++) {
                sprintf(p, "%s", "●");
                p += strlen(p);
            }
            for (int i = 0; i < strike + ball; i++) {
                sprintf(p, "%s", "○");
                p += strlen(p);
            }
            sprintf(p, RESET);
        }
        else {
            // 스트라이크
            sprintf(p, STRIKE_COL "S ");
            p += strlen(p);
            for (int i = 0; i < strike; i++) {
                sprintf(p, "%s", "●");
                p += strlen(p);
            }
            for (int i = 0; i < number_digit - strike; i++) {
                sprintf(p, "%s", "○");
                p += strlen(p);
            }
            // 볼
            sprintf(p, BALL_COL " B ");
            p += strlen(p);
            for (int i = 0; i < ball; i++) {
                sprintf(p, "%s", "●");
                p += strlen(p);
            }
            for (int i = 0; i < number_digit - ball; i++) {
                sprintf(p, "%s", "○");
                p += strlen(p);
            }
            // 아웃
            sprintf(p, OUT_COL " O ");
            p += strlen(p);
            for (int i = 0; i < number_digit - (strike + ball); i++) {
                sprintf(p, "%s", "●");
                p += strlen(p);
            }
            for (int i = 0; i < strike + ball; i++) {
                sprintf(p, "%s", "○");
                p += strlen(p);
            }
            sprintf(p, RESET);
        }

        // 성공
        if (correct) break;

        turn++;
    }

    // 턴 조정
    if (correct == false) turn--;

    // 종료 시간
    time_t end_time = time(NULL);

    // 경과 시간
    int time_sec = (int)difftime(end_time, start_time);

    // 결과 화면
    result_screen(4, answer, correct, turn, time_sec);
    
    // 결과 저장
    save_history(end_time, 4, answer, correct, turn, time_sec);
}

void mystery_info(void) {

    // 화면 클리어
    system("cls");

 
    // 출력
    printf(
        GRAY "----------------------------------------\n" RESET
        "           [" MYSTERY_TITLE_COL "미스터리 모드 설명" RESET "]\n"
        "\n"
        "매 턴마다 무작위 제한 규칙이 적용되는 숫자야구입니다.\n"
        "\n"
        "   [제한 규칙 종류]\n"
        "\n"
        "   0. 제한 없음: 일반 숫자야구와 동일합니다.\n"
        "   1. 스트라이크만 표시: 스트라이크 개수만 표시됩니다.\n"
        "   2. 볼만 표시: 볼 개수만 표시됩니다.\n"
        "   3. 숫자 금지: 지정된 숫자를 사용할 수 없습니다.\n"
        "   4. 위치 고정: 지정된 위치에 지정된 숫자를 입력해야 합니다.\n"
        "   5. 합계 제한: 각 자릿수의 합이 지정된 범위에 있어야 합니다.\n"
        "   6. 오름차순 제한: 숫자를 작은 순서대로 입력해야 합니다.\n"
        "   7. 내림차순 제한: 숫자를 큰 순서대로 입력해야 합니다.\n"
        "   8. 통합 판정: 스트라이크와 볼의 합만 공개됩니다.\n"
        "\n"
        GRAY "----------------------------------------\n" RESET
        "[Enter] 다음 페이지\n"
    );
    // 엔터 입력 받기
    while (getchar() != '\n');

    // 화면 클리어
    system("cls");

    // 출력
    printf(
        GRAY "----------------------------------------\n" RESET
        "           [" MYSTERY_TITLE_COL "미스터리 모드 설명" RESET "]\n"
        "\n"
        "- 활성화된 규칙과 제한 없음은 모두 동일한 확률로 적용됩니다.\n"
        "- 제한 규칙 설정에서 각 규칙을 켜거나 끌 수 있습니다.\n"
        "- 최소 하나의 제한 규칙은 활성화되어 있어야 합니다.\n"
        "- 제한 규칙을 위반하면 다시 입력해야 합니다.\n"
        "- 잘못된 입력은 턴을 소모하지 않습니다.\n"
        "- 난이도 설정에서 제한 턴 수를 변경할 수 있습니다.\n"
        "- 제한 턴 이내에 정답을 맞혀야 합니다.\n"
        "- 정답을 맞히면 승리합니다.\n"
        "- 제한 턴을 모두 소모하면 패배합니다.\n"
        "\n"
        GRAY "----------------------------------------\n" RESET
        "[Enter] 메뉴로 돌아가기\n"
    );
    while (getchar() != '\n');
}

void mystery_rule_setting(void) {
    int choice;
    int count;


    // 화면 아래에 메시지를 출력
    int printno = 0;

    while (1) {

        // 화면 클리어
        system("cls");

        // 화면 출력
        printf(
            "----------------------------------------\n"
            "\n"
            "             [" MYSTERY_TITLE_COL "제한 규칙 설정" RESET "]\n"
            "\n");

        
        printf("    1. 스트라이크만 표시 [%s" RESET "]\n", rule_enabled[1] ? ON_COL "ON" : OFF_COL "OFF");
        printf("    2. 볼만 표시 [%s" RESET "]\n", rule_enabled[2] ? ON_COL "ON" : OFF_COL "OFF");
        printf("    3. 숫자 금지 [%s" RESET "]\n", rule_enabled[3] ? ON_COL "ON" : OFF_COL "OFF");
        printf("    4. 위치 고정 [%s" RESET "]\n", rule_enabled[4] ? ON_COL "ON" : OFF_COL "OFF");
        printf("    5. 합계 제한 [%s" RESET "]\n", rule_enabled[5] ? ON_COL "ON" : OFF_COL "OFF");
        printf("    6. 오름차순 제한 [%s" RESET "]\n", rule_enabled[6] ? ON_COL "ON" : OFF_COL "OFF");
        printf("    7. 내림차순 제한 [%s" RESET "]\n", rule_enabled[7] ? ON_COL "ON" : OFF_COL "OFF");
        printf("    8. 통합 판정 [%s" RESET "]\n", rule_enabled[8] ? ON_COL "ON" : OFF_COL "OFF");
        printf("    0. 돌아가기\n");
        printf("\n"
            "----------------------------------------\n");

        
        // 메시지 출력
        if (printno == 1) printf("잘못된 입력입니다.\n");
        else if (printno == 2) printf("잘못된 메뉴 번호입니다.\n");
        else if (printno == 3) printf("최소 하나의 제한 규칙은 활성화되어 있어야 합니다.\n");
        printno = 0;

        
        printf("선택: ");

        // 입력받기
        if (scanf("%d", &choice) != 1) {
            int ch;

            while ((ch = getchar()) != '\n' && ch != EOF);

            if (ch == EOF) {
                return;
            }

            printno = 1;
            continue;
        }

        // 돌아가기
        if (choice == 0) {
            return;
        }

        if (choice < 1 || choice > 8) {
            printno = 2;
            continue;
        }

        count = 0;

        for (int i = 1; i < 9; i++) {
            count += rule_enabled[i];
        }

        if (count == 1 && rule_enabled[choice] == 1) {
            printno = 3;
            continue;
        }

        rule_enabled[choice] = !rule_enabled[choice];
    }
}

void mystery_difficulty_setting(void) {

    int choice;

    while (1) {

        system("cls");

        printf("----------------------------------------\n");
        printf("\n");
        printf("             [" MYSTERY_TITLE_COL "난이도 설정" RESET "]\n\n");
        printf("    0. 돌아가기\n");
        for (int i = 0; i < 4; i++) {
            printf("    %d. [%d턴] %s", i + 1, mystery_turns[i], mystery_names[i]);

            if (mystery_difficulty == i + 1) {
                printf(" [현재 설정]");
            }

            printf("\n");
        }
        printf("\n");
        printf("----------------------------------------\n");
        printf("난이도 선택: ");

        int scan_result = scanf("%d", &choice);

        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);

        if (scan_result == EOF) {
            return;
        }

        if (scan_result != 1) {
            continue;
        }

        if (choice == 0) {
            return;
        }

        if (choice >= 1 && choice <= 4) {
            mystery_difficulty = choice;
            mystery_max_turn = mystery_turns[choice - 1];
        }
    }
}

void mystery_menu(void) {
    int choice;

    // 화면 아래에 메시지를 출력
    int printno = 0;


    while (1) {

        // 화면 클리어
        system("cls");

        // 화면 출력
        printf(
            "----------------------------------------\n"
            "\n"
            "             [" MYSTERY_TITLE_COL "미스터리 모드" RESET "]\n"
            "\n"
            "   현재 난이도: %s [%d턴]\n"
            "\n"
            "    1. 플레이\n"
            "    2. 난이도 설정\n"
            "    3. 제한 규칙 설정\n"
            "    4. 모드 설명\n"
            "    0. 메인 메뉴로 돌아가기\n"
            "\n"
            "----------------------------------------\n"
            "메뉴 선택: ",
            mystery_names[mystery_difficulty - 1],
            mystery_turns[mystery_difficulty - 1]
        );

        // 메시지 출력
        if (printno == 1) printf("잘못된 입력입니다.\n");
        else if (printno == 2) printf("잘못된 메뉴 번호입니다.\n");
        // 초기화
        printno = 0;
        

        // 입력받기
        if (scanf("%d", &choice) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);

            if (ch == EOF) {
                return;
            }

            printno = 1;
            continue;
        }

        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);

        if (choice == 1) {
            mystery_mode();
        }
        else if (choice == 2) {
            mystery_difficulty_setting();
        }
        else if (choice == 3) {
            mystery_rule_setting();
        }
        else if (choice == 4) {
            mystery_info();
        }
        else if (choice == 0) {
            return;
        }
        else {
            printno = 2;
        }
    }
}
