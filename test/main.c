#include "midi64.h"

int main(void)
{
    while (1)
    {
        midi_poll_joybus(0, NULL, 0);
    }
}