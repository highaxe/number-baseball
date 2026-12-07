#include <stdio.h>
#include <stdlib.h>

#ifndef TITLE_COL
    #define TITLE_COL "\x1b[38;2;130;210;250m"
#endif
#ifndef STRIKE_COL
    #define STRIKE_COL "\x1b[38;2;255;215;0m"
#endif
#ifndef BALL_COL
    #define BALL_COL "\x1b[38;2;100;220;120m"
#endif
#ifndef OUT_COL
    #define OUT_COL "\x1b[38;2;255;100;100m"
#endif
#ifndef RESET
    #define RESET "\033[0m"
#endif

static void wait_enter(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

void tutorial_mode(void) {
    // 기본 규칙
    system("cls");
    printf(
        "----------------------------------------\n"
        "           [" TITLE_COL "숫자야구 규칙 안내" RESET "]\n"
        "\n"
        " 1. 목표\n"
        "    컴퓨터가 정한 임의의 숫자를\n"
        "    힌트를 통해 추론하여 맞히는 것이 목표입니다.\n"
        "\n"
        " 2. 숫자 규칙\n"
        "    - 1 ~ 9 사이의 숫자만 사용 (0 제외)\n"
        "    - 중복되는 숫자는 없음 (예: 112 불가)\n"
        "\n"
        " 3. 판정 기준(힌트)\n"
        "    - " STRIKE_COL "STRIKE (S)" RESET " : 숫자와 위치가 모두 일치\n"
        "    - " BALL_COL "BALL   (B)" RESET " : 숫자는 있으나 위치가 다름\n"
        "    - " OUT_COL "OUT" RESET "        : 숫자가 존재하지 않음\n"
        "\n"
        "----------------------------------------\n"
        " [Enter] 튜토리얼 종료"
    );
    wait_enter();
}