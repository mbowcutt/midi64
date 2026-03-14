#ifndef MIDI64_H
#define MIDI64_H

#include <stddef.h>
#include <stdint.h>

// Channel Voice Messages
#define MIDI_NOTE_OFF                           0x80
#define MIDI_NOTE_ON                            0x90
#define MIDI_POLY_KEY_PRESSURE                  0xA0
#define MIDI_CONTROL_CHANGE                     0xB0
#define MIDI_PROGRAM_CHANGE                     0xC0
#define MIDI_CHANNEL_PRESSURE                   0xD0
#define MIDI_PITCH_BEND                         0xE0

// Channel Mode Messages
#define MIDI_MODE_ALL_SOUND_OFF                 0x78
#define MIDI_MODE_RESET_ALL_CONTROLLERS         0x79
#define MIDI_MODE_LOCAL_CONTROL                 0x7A
#define MIDI_MODE_ALL_NOTES_OFF                 0x7B
#define MIDI_MODE_OMNI_OFF                      0x7C
#define MIDI_MODE_OMNI_ON                       0x7D
#define MIDI_MODE_POLY_OFF                      0x7E
#define MIDI_MODE_POLY_ON                       0x7F

// System Common Messages
#define MIDI_SYS_COM_MIDI_TIME_CODE_QTR_FRAME   0xF1
#define MIDI_SYS_COM_SONG_POSITION_POINTER      0xF2
#define MIDI_SYS_COM_SONG_SELECT                0xF3
#define MIDI_SYS_COM_TUNE_REQUEST               0xF6

// System Real Time Messages
#define MIDI_SYS_RT_TIMING_CLOCK                0xF8
#define MIDI_SYS_RT_START                       0xFA
#define MIDI_SYS_RT_CONTINUE                    0xFB
#define MIDI_SYS_RT_STOP                        0XFC
#define MIDI_SYS_RT_ACTIVE_SENSING              0xFE
#define MIDI_SYS_RT_SYSTEM_RESET                0xFF

// System Exclusive Messages
#define MIDI_SYS_EX                             0xF0
#define MIDI_SYS_EOX                            0xF7

// Max bytes read from RX operation
#define MIDI_RX_PAYLOAD 31

// Max MIDI note byte value
#define MIDI_MAX_DATA_BYTE 0x7F

// Max NRPN value (14 bits)
#define MIDI_MAX_NRPN_VAL 0x3FFF

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint8_t status;
    uint8_t data[2];
} midi_msg;

typedef struct {
    uint8_t running_status;
    midi_msg pending_msg;
    uint8_t data_count;
} midi_parser_state;


size_t midi_rx_poll(int port, uint8_t * buf, size_t buf_len);

size_t midi_process_messages(midi_parser_state * state,
                             uint8_t * buf, size_t buf_len,
                             midi_msg * msg_buf, size_t msg_buf_len);


#ifdef __cplusplus
}
#endif

#endif // MIDI64_H