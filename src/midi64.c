#include "midi64.h"

#include <libdragon.h>

#define JOYBUS_COMMAND_ID_MIDI_RX 0xD0

#define MIDI_RX_OVERHEAD 1
#define MIDI_RX_TOTAL (MIDI_RX_PAYLOAD + MIDI_RX_OVERHEAD)

static uint64_t rx_input_buf[128] __attribute__((aligned(8)));
static uint64_t rx_output_buf[128] __attribute__((aligned(8)));

static uint8_t get_num_data_bytes(uint8_t status_byte);

size_t midi_rx_poll(int port, uint8_t * buf, size_t buf_len)
{
    if ((buf == NULL) || (buf_len == 0))
    {
        return 0;
    }

    uint8_t * send_buf = (uint8_t *)rx_input_buf;
    uint8_t * recv_buf = (uint8_t *)rx_output_buf;

    send_buf[0] = JOYBUS_COMMAND_ID_MIDI_RX;
    send_buf[1] = 0;
    send_buf[2] = MIDI_RX_TOTAL;

    joybus_exec_cmd(port,
                    3,
                    MIDI_RX_TOTAL,
                    send_buf,
                    recv_buf);

    uint8_t bytes_received = recv_buf[0];
    if (bytes_received > buf_len)
    {
        bytes_received = buf_len;
    }

    memcpy(buf, &recv_buf[MIDI_RX_OVERHEAD], bytes_received);
    return (size_t) bytes_received;
}

static uint8_t get_num_data_bytes(uint8_t status_byte)
{
    if (0 == (0x80 & status_byte))
    {
        // Data Byte, not valid.
        return 0;
    }
    else if ((MIDI_SYS_COM_RSVD1 == status_byte)
             || (MIDI_SYS_COM_RSVD2 == status_byte)
             || (MIDI_SYS_RT_RSVD1 == status_byte)
             || (MIDI_SYS_RT_RSVD2 == status_byte))
    {
        // Byte is undefined, not valid.
        return 0;
    }
    else if ((MIDI_SYS_EX == status_byte)
             || (MIDI_SYS_EOX == status_byte))
    {
        /// TODO: SysEx not yet implemented.
        return 0;
    }
    else if (MIDI_SYS_COM_TUNE_REQUEST <= status_byte)
    {
        return 0;
    }
    else if ((MIDI_SYS_COM_MIDI_TIME_CODE_QTR_FRAME == status_byte)
             || (MIDI_SYS_COM_SONG_SELECT == status_byte)
             || ((status_byte & 0xF0) == MIDI_PROGRAM_CHANGE)
             || ((status_byte & 0xF0) == MIDI_CHANNEL_PRESSURE))
    {
        return 1;
    }
    else
    {
        return 2;
    }
}

size_t midi_process_messages(midi_parser_state * state,
                             uint8_t * buf, size_t buf_len,
                             midi_msg * msg_buf, size_t msg_buf_len)
{
    size_t msg_idx = 0;

    for (size_t i = 0; i < buf_len && msg_idx < msg_buf_len; ++i)
    {
        uint8_t byte = buf[i];

        if (MIDI_SYS_RT_TIMING_CLOCK <= byte )
        {
            // Real-time messages: handle immediately, don't break running status
            msg_buf[msg_idx].status = byte;
            msg_buf[msg_idx].data[0] = 0;
            msg_buf[msg_idx].data[1] = 0;
            ++msg_idx;
            continue;
        }

        if (byte & 0x80)
        {
            // New Status Byte
            state->running_status = byte;
            state->data_count = 0;
            state->pending_msg.status = byte;

            // Check if this status carries 0 data bytes
            if (get_num_data_bytes(byte) == 0)
            {
                msg_buf[msg_idx++] = state->pending_msg;
            }
        }
        else if (state->running_status)
        {
            // Data byte for current running status
            state->pending_msg.data[state->data_count++] = byte;

            if (state->data_count == get_num_data_bytes(state->running_status))
            {
                state->pending_msg.status = state->running_status;
                msg_buf[msg_idx++] = state->pending_msg;
                state->data_count = 0; // Reset for next running status message
            }
        }
    }

    return msg_idx;
}
