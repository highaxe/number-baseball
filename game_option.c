
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int number_digit = 3;

// sound.c에 선언된 사운드 설정 변수
extern bool sound_enabled;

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
    int printno = 0;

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

        if (sound_enabled) {
            printf("   사운드: ON\n");
        }
        else {
            printf("   사운드: OFF\n");
        }

        printf(
            "\n"
            "   [0] 메뉴로 돌아가기\n"
            "   [1] 자릿수 변경\n"
            "   [2] 사운드 ON/OFF\n"
            "\n"
            "----------------------------------------\n"
        );

        // 메시지 출력
        if (printno == 1) printf("잘못된 입력입니다.\n");
        else if (printno == 2) printf("자릿수가 변경되었습니다.\n");
        else if (printno == 3) printf("3 또는 4만 선택할 수 있습니다.\n");
        else if (printno == 4) printf("잘못된 메뉴 번호입니다.\n");
        else if (printno == 5) printf("사운드가 활성화되었습니다.\n");
        else if (printno == 6) printf("사운드가 비활성화되었습니다.\n");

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

        // 사운드 ON/OFF
        else if (choice == 2) {
            sound_enabled = !sound_enabled;

            if (sound_enabled) {
                printno = 5;
            }
            else {
                printno = 6;
            }
        }

        else {
            printno = 4;
        }
    }
}
