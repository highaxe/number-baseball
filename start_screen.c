#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void single_play_mode(void);
void turn_limit_mode(void);
void game_option(void);
int show_history();
void computer_play_mode(void);
void mystery_menu();
void sound_menu(void);
void tutorial_mode(void);

// 글자 색깔
#ifndef TITLE_COL
    #define TITLE_COL "\x1b[38;2;250;250;180m"
#endif
#ifndef BALL_LINE_COL
    #define BALL_LINE_COL "\x1b[38;2;230;10;10m"
#endif
#ifndef RESET
    #define RESET "\033[0m"
#endif

void menu() {


    // 화면 아래에 메시지를 출력
    int printno = 0;

    while(1){

        // 화면 클리어
        system("cls");
        
        // 화면 출력
        printf(
            "----------------------------------------\n"
            "\n"
            "            [" TITLE_COL "숫자야구 게임" RESET "]\n"
            "\n"
            "    _--‾‾‾--_         0. 종료\n"
            "  /" BALL_LINE_COL "\\\\" RESET "       " BALL_LINE_COL "//" RESET "\\       1. 튜토리얼\n"
            " /  " BALL_LINE_COL "\\\\" RESET "     " BALL_LINE_COL "//" RESET "  \\      2. 싱글 플레이\n"
            "|    " BALL_LINE_COL "||" RESET "   " BALL_LINE_COL "||" RESET "    |     3. 컴퓨터 대전\n"
            "|    " BALL_LINE_COL "||" RESET "   " BALL_LINE_COL "||" RESET "    |     4. 턴 제한 모드\n"
            " \\  " BALL_LINE_COL "//" RESET "     " BALL_LINE_COL "\\\\" RESET "  /      5. 미스터리 모드\n"
            "  \\" BALL_LINE_COL "//" RESET "       " BALL_LINE_COL"\\\\" RESET "/       6. 전적 조회\n"
            "    ‾--___--‾         7. 옵션\n"
            "\n"
            "----------------------------------------\n"
        );

        // 메시지 출력
        if (printno == 1) printf("잘못된 입력입니다.\n");
        printno = 0;

        // 입력받기
        printf("메뉴 선택: ");
        int input;

        // 입력 실패
        if (scanf("%d", &input) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            
            printno = 1;
            continue;
        }

        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        
        // 실행
        if (input == 0) {
            printf("프로그램을 종료합니다\n");
            break;
        }
        if(input == 1){
            tutorial_mode();
        }
        else if (input == 2) {
            single_play_mode();
        }
        else if (input == 3) {
            computer_play_mode();
        }
        else if (input == 4) {
            turn_limit_mode();
        }
        else if (input == 5) {
            mystery_menu();
        }
        else if (input == 6) {
            show_history();
        }
        else if (input == 7) {
            game_option();
        }
        else {
            printno = 1;
        }
    }
}