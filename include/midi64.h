#ifndef MIDI64_H
#define MIDI64_H

#include <stddef.h>
#include <stdint.h>

/*****************************
 * MIDI MESSAGE STATUS BYTES *
 *****************************/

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

// System Exclusive & System Common Messages
#define MIDI_SYS_EX                             0xF0
#define MIDI_SYS_COM_MIDI_TIME_CODE_QTR_FRAME   0xF1
#define MIDI_SYS_COM_SONG_POSITION_POINTER      0xF2
#define MIDI_SYS_COM_SONG_SELECT                0xF3
#define MIDI_SYS_COM_RSVD1                      0xF4
#define MIDI_SYS_COM_RSVD2                      0xF5
#define MIDI_SYS_COM_TUNE_REQUEST               0xF6
#define MIDI_SYS_EOX                            0xF7

// System Real Time Messages
#define MIDI_SYS_RT_TIMING_CLOCK                0xF8
#define MIDI_SYS_RT_RSVD1                       0xF9
#define MIDI_SYS_RT_START                       0xFA
#define MIDI_SYS_RT_CONTINUE                    0xFB
#define MIDI_SYS_RT_STOP                        0XFC
#define MIDI_SYS_RT_RSVD2                       0xFD
#define MIDI_SYS_RT_ACTIVE_SENSING              0xFE
#define MIDI_SYS_RT_SYSTEM_RESET                0xFF


// Max bytes read from RX operation
#define MIDI_RX_PAYLOAD 31

// Max MIDI data byte value
#define MIDI_MAX_DATA_BYTE 0x7F

// Max NRPN value (14 bits)
#define MIDI_MAX_NRPN_VAL 0x3FFF

#ifdef __cplusplus
extern "C" {
#endif

/// MIDI message containing a status byte and at most two data bytes.
typedef struct {
    uint8_t status;
    uint8_t data[2];
} midi_msg;

/// State for for parsing messages with midi_process_messages. Includes the
/// MIDI running status and any incomplete, partially read message.
typedef struct {
    uint8_t running_status;
    midi_msg pending_msg;
    uint8_t data_count;
} midi_parser_state;


/// Polls the port for MIDI messages uing a custom JOYBUS_COMMAND_ID_MIDI_RX
/// Joybus command, and writes the incoming data to the provided buffer. The
/// maximum bytes read in this Joybus command is MIDI_RX_PAYLOAD.
/// @param port The N64 port to poll on.
/// @param buf[out] Buffer pointer at which the MIDI RX bytes will be written.
/// @param buf_len Maximum size of buf. The bytes read will be minimum between
/// this value and MIDI_RX_PAYLOAD.
/// @return The number of bytes written to buf.
size_t midi_poll_joybus(int port, uint8_t * buf, size_t buf_len);

/// Parse the buffer filled by midi_poll_joybus for MIDI messages. Writes the
/// formatted messages to the output buffer.
/// @param[in,out] state Pointer to the parser state. Caller must initialize a
/// structure of this type and pass it into each function call.
/// @param[in] buf The unformatted MIDI RX bytes retrieved from midi_poll_joybus.
/// @param buf_len The number of bytes in buf.
/// @param[out] msg_buf The formatted MIDI messages.
/// @param msg_buf_len The number of messages in msg_buf.
size_t midi_process_messages(midi_parser_state * state,
                             uint8_t * buf, size_t buf_len,
                             midi_msg * msg_buf, size_t msg_buf_len);

void midi_note_on(uint8_t ch, uint8_t note, uint8_t vel);
void midi_note_off(uint8_t ch, uint8_t note, uint8_t vel);
void midi_pitch_bend(uint8_t ch, uint16_t val);
void midi_cc(uint8_t ch, uint8_t cc, uint8_t val);


#ifdef __cplusplus
}
#endif

#endif // MIDI64_H