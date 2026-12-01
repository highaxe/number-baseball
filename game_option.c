#include <stdio.h>
#include <stdlib.h>

int number_digit = 3;

// 글자 색깔
#ifndef OPTION_TITLE_COL
    #define OPTION_TITLE_COL "\033[90m"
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
    아래 순서별로 1 ~ 4
    */
    int printno = 0;
    char* wrong_input = "잘못된 입력입니다.\n";
    char* digit_change = "자릿수가 변경되었습니다.\n";
    char* digit_limit = "3 또는 4만 선택할 수 있습니다.\n";
    char* wrong_number = "잘못된 메뉴 번호입니다.\n";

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
        printf(
            "\n"
            "   [0] 메뉴로 돌아가기\n"
            "   [1] 자릿수 변경\n"
            "\n"
            "----------------------------------------\n"
        );

        // 메시지 출력
        if (printno == 1) printf("%s", wrong_input);
        else if (printno == 2) printf("%s", digit_change);
        else if (printno == 3) printf("%s", digit_limit);
        else if (printno == 4) printf("%s", wrong_number);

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

        else {
            printno = 4;
        }
    }
}