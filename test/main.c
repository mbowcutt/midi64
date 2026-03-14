#include "midi64.h"

int main(void)
{
    while (1)
    {
        midi_rx_poll(0, NULL, 0);
    }
}