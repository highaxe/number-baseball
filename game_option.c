#include <stdio.h>
#include <stdbool.h>

int number_digit = 3;
bool hide_ball = false;
bool hide_strike = false;

// 글자 색깔
#ifndef OPTION_TITLE_COL
    #define OPTION_TITLE_COL "\033[90m"
#endif
#ifndef ON_COL
    #define ON_COL "\x1b[38;2;100;250;50m"
#endif
#ifndef OFF_COL
    #define OFF_COL "\x1b[38;2;250;70;70m"
#endif
#ifndef RESET
    #define RESET "\033[0m"
#endif

void game_option(void) {
    int choice;
    int digit;

    // 화면 아래에 메시지를 출력
    /* printno
    0 - 오류 없음
    아래 순서별로 1 ~ 7
    */
    int printno = 0;
    char* wrong_input = "잘못된 입력입니다.\n";
    char* digit_change = "자릿수가 변경되었습니다.\n";
    char* digit_limit = "3 또는 4만 선택할 수 있습니다.\n";
    char* option_limit = "스트라이크와 볼을 동시에 숨길 수 없습니다.\n";
    char* wrong_number = "잘못된 메뉴 번호입니다.\n";
    char* strike_change = "스트라이크 옵션이 변경되었습니다.\n";
    char* ball_change = "볼 옵션이 변경되었습니다.\n";


    while (1) {

        // 화면 클리어
        system("cls");


        // 화면 출력
        printf(
            "----------------------------------------\n"
            "             [" OPTION_TITLE_COL "게임 옵션" RESET "]\n"
            "\n"
        );
        printf("   숫자 자릿수: %d\n", number_digit);
        if (hide_ball == true) {
            printf("   볼 숨기기: " ON_COL "ON" RESET "\n");
        }
        else {
            printf("   볼 숨기기: " OFF_COL "OFF" RESET "\n");
        }
        if (hide_strike == true) {
            printf("   스트라이크 숨기기: " ON_COL "ON" RESET "\n");
        }
        else {
            printf("   스트라이크 숨기기: " OFF_COL "OFF" RESET "\n");
        }
        printf(
            "\n"
            "   [0] 메뉴로 돌아가기\n"
            "   [1] 자릿수 변경\n"
            "   [2] 볼 숨기기 전환\n"
            "   [3] 스트라이크 숨기기 전환\n"
            "\n"
            "----------------------------------------\n"
        );
        
        // 메시지 출력
        if (printno == 1) printf("%s", wrong_input);
        else if (printno == 2) printf("%s", digit_change);
        else if (printno == 3) printf("%s", digit_limit);
        else if (printno == 4) printf("%s", option_limit);
        else if (printno == 5) printf("%s", wrong_number);
        else if (printno == 6) printf("%s", strike_change);
        else if (printno == 7) printf("%s", ball_change);

        // 초기화
        printno = 0;

        printf("입력: ");
        if (scanf("%d", &choice) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            printno = 1;
            continue;
        }

        if (choice == 0) {
            return;
        }
        else if (choice == 1) {
            printf("변경할 자릿수 (3 또는 4): ");

            if (scanf("%d", &digit) != 1) {
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF);
                printno = 1;
                continue;
            }

            if (digit == 3 || digit == 4) {
                number_digit = digit;
                printno = 2;
            }
            else {
                printno = 3;
            }
        }
        else if (choice == 2) {
            if (hide_ball == false && hide_strike == true) {
                printno = 4;
            }
            else {
                hide_ball = !hide_ball;
                printno = 7;
            }
        }
        else if (choice == 3) {
            if (hide_ball == true && hide_strike == false) {
                printno = 4;
            }
            else {
                hide_strike = !hide_strike;
                printno = 6;
            }
        }
        else {
            printno = 5;
        }
    }
}
