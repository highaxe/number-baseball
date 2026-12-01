#include <windows.h>

// 기본 효과음 재생 함수
void play_sound(int frequency, int duration) {
    Beep(frequency, duration);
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
