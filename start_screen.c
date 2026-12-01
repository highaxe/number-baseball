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

// 글자 색깔
#ifndef TITLE_COL
    #define TITLE_COL "\x1b[38;2;250;250;180m"
#endif
#ifndef RESET
    #define RESET "\033[0m"
#endif

void menu(){
    char input[20];

    while(1){

        // 화면 클리어
        system("cls");
        
        // 화면 출력
        printf(
            "----------------------------------------\n"
            "\n"
            "             [" TITLE_COL "숫자야구 게임" RESET "]\n"
            "\n"
            "    1. 싱글 플레이\n"
            "    2. 컴퓨터 대전\n"
            "    3. 턴 제한 모드\n"
            "    4. 미스터리 모드\n"
            "    5. 전적 조회\n"
            "    6. 옵션\n"
            "    7. 종료\n"
            "\n"
            "----------------------------------------\n"
            "메뉴 선택: "
        );
        if(scanf("%19s", input)!=1)continue;
        
        // 7번이나 "exit" 입력 시 종료
        if(strcmp(input, "7") == 0 || strcmp(input, "exit") == 0){
            sound_menu();
            printf("프로그램을 종료합니다\n");
            break;
        }

        // \n 제거
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
        
        
        // 번호에 따른 함수 호출
        if(strcmp(input, "1") == 0){
            sound_menu();
            single_play_mode();
        } else if(strcmp(input, "2") == 0){
            //컴퓨터대전        
            computer_play_mode();
            sound_menu();
            // 컴퓨터 대전 모드
        } else if(strcmp(input, "3") == 0){
            sound_menu();
            turn_limit_mode();
        } else if(strcmp(input, "4") == 0){
            sound_menu();
            mystery_menu();
        } else if(strcmp(input, "5") == 0){
            sound_menu();
            show_history();
        } else if(strcmp(input, "6") == 0){
            sound_menu();
            game_option();
        } else{
            printf("잘못된 입력입니다. 올바른 메뉴 번호를 입력해주세요.\n");
        }
    }
}