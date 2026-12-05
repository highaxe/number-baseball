
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

// 글자 색깔
#ifndef YELLOW
    #define YELLOW "\x1b[38;2;250;250;70m"
#endif
#ifndef BLUE
    #define BLUE "\x1b[38;2;14;100;237m"
#endif
#ifndef RED
    #define RED "\x1b[38;2;250;70;70m"
#endif
#ifndef GRAY
    #define GRAY "\033[90m"
#endif
#ifndef RESET
    #define RESET "\033[0m"
#endif


void print_history(char* data);

int show_history() {


    printf("\n\n");

    FILE* fp = fopen("game_history.txt", "r");
    if (fp == NULL) {
        printf(GRAY "------------------------------\n" RESET);
        printf("저장된 게임 기록이 없거나 기록 파일을 열 수 없습니다.\n");
        printf(GRAY "------------------------------\n" RESET);

        // Enter 입력
        printf("[Enter] 메뉴로 돌아가기\n");
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
        return 1;
    }
    
    // 화면 클리어
    system("cls");
    
    // 전체 기록 수, 연승 및 자릿수별 최고 기록 계산
    char buffer[1000];
    int line_count = 0;
    int current_streak = 0;
    int best_streak = 0;
    int min_turn_3 = 0;
    int min_turn_4 = 0;
    int min_time_3 = -1;
    int min_time_4 = -1;

    long long l_time;
    int playmod, number, result, turn, time_sec;

    while (fgets(buffer, 1000, fp) != NULL)
    {
        line_count++;

        if (sscanf(buffer, "%lld %d %d %d %d %d",
                   &l_time, &playmod, &number, &result,
                   &turn, &time_sec) != 6)
        {
            continue;
        }

        if (result == 1)
        {
            current_streak++;

            if (current_streak > best_streak)
            {
                best_streak = current_streak;
            }

            // 자릿수별 최소 턴 및 최단 시간 기록
            if (number >= 100 && number < 1000)
            {
                if (min_turn_3 == 0 || turn < min_turn_3)
                {
                    min_turn_3 = turn;
                }
                if (min_time_3 == -1 || time_sec < min_time_3)
                {
                    min_time_3 = time_sec;
                }
            }
            else if (number >= 1000 && number < 10000)
            {
                if (min_turn_4 == 0 || turn < min_turn_4)
                {
                    min_turn_4 = turn;
                }

                if (min_time_4 == -1 || time_sec < min_time_4)
                {
                    min_time_4 = time_sec;
                }
            }
        }
        else if (result == 0)
        {
            current_streak = 0;
        }
    }

    rewind(fp);

    if (line_count == 0)
    {
        printf(GRAY "------------------------------\n" RESET);
        printf("기록이 없습니다\n");
        printf(GRAY "------------------------------\n" RESET);
        fclose(fp);

        // Enter 입력
        printf("[Enter] 메뉴로 돌아가기\n");
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;

        return 0;
    }

    printf("[연승 기록]\n");
    printf(GRAY "------------------------------\n" RESET);
    printf("현재 연승 : " BLUE "%d회" RESET, current_streak);
    printf(" / 최고 연승 : " YELLOW "%d회\n" RESET, best_streak);
    printf(GRAY "------------------------------\n" RESET);

    printf("\n[자릿수별 최고 기록]\n");
    printf(GRAY "------------------------------\n" RESET);

    printf("3자리 | 최소 턴 : ");
    if (min_turn_3 == 0)
    {
        printf("기록 없음");
    }
    else
    {
        printf(YELLOW "%d턴" RESET, min_turn_3);
    }

    printf(" / 최단 시간 : ");
    if (min_time_3 == -1)
    {
        printf("기록 없음\n");
    }
    else
    {
        printf(YELLOW);
        if (min_time_3 >= 3600)
            printf("%d:", min_time_3 / 3600);
        printf("%d:%02d\n" RESET,
               (min_time_3 % 3600) / 60, min_time_3 % 60);
    }

    printf("4자리 | 최소 턴 : ");
    if (min_turn_4 == 0)
    {
        printf("기록 없음");
    }
    else
    {
        printf(YELLOW "%d턴" RESET, min_turn_4);
    }

    printf(" / 최단 시간 : ");
    if (min_time_4 == -1)
    {
        printf("기록 없음\n");
    }
    else
    {
        printf(YELLOW);
        if (min_time_4 >= 3600)
            printf("%d:", min_time_4 / 3600);
        printf("%d:%02d\n" RESET,
               (min_time_4 % 3600) / 60, min_time_4 % 60);
    }

    printf(GRAY "------------------------------\n" RESET);

    if (line_count < 10) {
        
        // Allocate memory
        char** data = (char**)malloc(line_count * sizeof(char*));
        for (int i = 0; i < line_count; i++) {
            data[i] = (char*)malloc(1000);
            fgets(data[i], 1000, fp);
        }
        // Print from latest
        printf("\n[최근 %d개 게임]\n", line_count);
        printf(GRAY "------------------------------\n" RESET);
        for (int i = line_count - 1; i >= 0; i--) {
            print_history(data[i]);
        }
        printf(GRAY "------------------------------\n" RESET);
        // Free
        for (int i = 0; i < line_count; i++)
            free(data[i]);
        free(data);
    }
    else if (line_count >= 10) {

        // Advance until 10 line left
        for (int i = 0; i < (line_count - 10); i++)
            fgets(buffer, 1000, fp);
        
        // Allocate memory
        char** data = (char**)malloc(10 * sizeof(char*));
        for (int i = 0; i < 10; i++) {
            data[i] = (char*)malloc(1000);
            fgets(data[i], 1000, fp);
        }
        // Print from latest
        printf("\n[최근 10개 게임]\n");
        printf(GRAY "------------------------------\n" RESET);
        for (int i = 9; i >= 0; i--) {
            print_history(data[i]);
        }
        printf(GRAY "------------------------------\n" RESET);
        // Free
        for (int i = 0; i < 10; i++)
            free(data[i]);
        free(data);
    }
    

    fclose(fp);

    // Enter 입력
    printf("[Enter] 메뉴로 돌아가기\n");
    while (getchar() != '\n');

    return 0;
}

void print_history(char* data) {


    
    long long l_time;
    int playmod, number, result, turn, time_sec;

    // 전적 데이터 형식 검사
    if (sscanf(data, "%lld %d %d %d %d %d",
        &l_time, &playmod, &number, &result, &turn, &time_sec) != 6) {
        printf(RED "잘못된 게임 기록입니다.\n" RESET);
        return;
    }

    time_t t = (time_t)l_time;
    struct tm* tm_end = localtime(&t);

    // 날짜 변환 실패 처리
    if (tm_end == NULL) {
        printf(RED "잘못된 날짜 정보입니다.\n" RESET);
        return;
    }


    // 날짜와 시간
    printf("%d/%d/%d ", tm_end->tm_year - 100, tm_end->tm_mon + 1, tm_end->tm_mday);
    printf("%d:%02d ", tm_end->tm_hour, tm_end->tm_min);
    // 싱글 플레이 모드
    if (playmod == 1) {
        printf("[" YELLOW "성공" RESET "] ");
        printf("싱글 플레이 모드 / ");
    }
    // 컴퓨터 대전 모드
    else if (playmod == 2) {
        if (result == 1) {
            printf("[" BLUE "승리" RESET "] ");
        }
        else {
            printf("[" RED "패배" RESET "] ");
        }
        printf("컴퓨터 대전 모드 / ");
    }
    // 턴 제한 모드
    else if (playmod == 3) {
        if (result == 1) {
            printf("[" BLUE "성공" RESET "] ");
        }
        else {
            printf("[" RED "실패" RESET "] ");
        }
        printf("턴 제한 모드 / ");
    }
    else if (playmod == 4) {
        if (result == 1) {
            printf("[" BLUE "성공" RESET "] ");
        }
        else {
            printf("[" RED "실패" RESET "] ");
        }
        printf("미스터리 모드 / ");
    }

    // 시간
    printf("시간 ");
    if (time_sec >= 3600)
        printf("%d:", time_sec / 3600);
    printf("%d:", (time_sec % 3600) / 60);
    printf("%02d ", time_sec % 60);

    // 정답
    printf("정답 %d ", number);
    // 턴
    printf("턴 %d\n", turn);
    return;
}