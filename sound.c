#include <windows.h>
#include <stdbool.h>

// 사운드 활성화 여부
bool sound_enabled = true;

// 기본 효과음 재생 함수
void play_sound(int frequency, int duration) {
    if (sound_enabled) {
        Beep(frequency, duration);
    }
}

// 스트라이크 효과음
void sound_strike(void) {
    play_sound(800, 150);
}

// 볼 효과음
void sound_ball(void) {
    play_sound(450, 150);
}

// 아웃 효과음
void sound_out(void) {
    play_sound(250, 300);
}

// 게임 성공 효과음
void sound_win(void) {
    play_sound(500, 120);
    play_sound(700, 120);
    play_sound(1000, 200);
}

// 게임 실패 효과음
void sound_lose(void) {
    play_sound(600, 150);
    play_sound(400, 150);
    play_sound(200, 250);
}

// 메뉴 선택 효과음
void sound_menu(void) {
    play_sound(600, 100);
}