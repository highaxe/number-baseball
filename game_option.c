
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
#ifndef ON_COL
    #define ON_COL "\x1b[38;2;50;250;50m"
#endif
#ifndef OFF_COL
    #define OFF_COL "\x1b[38;2;250;50;50m"
#endif
#ifndef NUM_COL
    #define NUM_COL "\x1b[38;2;75;150;250m"
#endif
#ifndef RESET
    #define RESET "\033[0m"
#endif

void game_option(void) {
    int choice;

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

        printf("    숫자 자릿수: " NUM_COL "%d" RESET "\n", number_digit);
        printf("    사운드: ");

        if (sound_enabled) {
            printf(ON_COL "ON" RESET "\n");
        }
        else {
            printf(OFF_COL "OFF" RESET "\n");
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
        else if (printno == 3) printf("잘못된 메뉴 번호입니다.\n");
        else if (printno == 4) printf("사운드가 활성화되었습니다.\n");
        else if (printno == 5) printf("사운드가 비활성화되었습니다.\n");

        // 초기화
        printno = 0;

        printf("입력: ");
        if (scanf("%d", &choice) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            printno = 1;
            continue;
        }
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);

        if (choice == 0) {
            return;
        }

        else if (choice == 1) {
            if (number_digit == 3) number_digit = 4;
            else number_digit = 3;
            printno = 2;
        }

        // 사운드 ON/OFF
        else if (choice == 2) {
            sound_enabled = !sound_enabled;

            if (sound_enabled) {
                printno = 4;
            }
            else {
                printno = 5;
            }
        }

        else {
            printno = 3;
        }
    }
}
