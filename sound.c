
#include <windows.h>

// 기본 효과음 재생 함수
void play_sound(int frequency, int duration) {
    Beep(frequency, duration);
}
