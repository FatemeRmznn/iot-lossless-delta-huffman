#include <mega32.h>
#include <stdio.h>

#define SAMPLE_COUNT 64
#define HUFF_TABLE_SIZE 33
#define ESC_SENTINEL 32767

/* 64 consecutive quantized temperature samples from Intel Berkeley Lab dataset */
flash int raw_samples[SAMPLE_COUNT] = {
    1998, 1930, 1916, 1917, 1914, 1916, 1916, 1914,
    1914, 1914, 1913, 1911, 1911, 1910, 1910, 1909,
    1909, 1908, 1906, 1906, 1906, 1908, 1901, 1901,
    1900, 1900, 1900, 1899, 1900, 1898, 1896, 1897,
    1897, 1896, 1898, 1897, 1898, 1896, 1895, 1895,
    1896, 1893, 1893, 1892, 1891, 1890, 1890, 1891,
    1890, 1889, 1890, 1891, 1889, 1887, 1882, 1881,
    1881, 1880, 1879, 1879, 1877, 1877, 1879, 1877
};

/* Truncated Static Huffman table (Top-K = 32 + ESC) from Intel Berkeley Lab dataset */
flash int huff_deltas[HUFF_TABLE_SIZE] = {
    0, -1, -2, 1, 2, 32767, -3, -4, 3, 4, -5, 5, 6, -6, -7, -8, 7, 8, -10, -9, 10, 11, 9, -11, -12, -13, -14, -15, 12, 13, 14, 15, 18
};

flash unsigned char huff_codes[HUFF_TABLE_SIZE] = {
    0x2, 0x7, 0x1, 0x6, 0x6, 0x4, 0xB, 0x0, 0xF, 0x2, 0x14, 0x7, 0x6, 0x3B, 0x2B, 0x5, 0x39, 0x2A, 0xD, 0x70, 0x74, 0xE, 0x75, 0xE2, 0x1F, 0x13, 0x19, 0x12, 0xE3, 0x1E, 0x18, 0x10, 0x11
};

flash char huff_lens[HUFF_TABLE_SIZE] = {
    2, 3, 3, 3, 4, 4, 5, 5, 5, 5, 6, 6, 6, 7, 7, 7, 7, 7, 8, 8, 8, 8, 8, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9
};

/* Output bit-packed buffer in SRAM */
unsigned char tx_buffer[256];
unsigned int tx_byte_idx = 0;
unsigned char bit_cursor = 0;
unsigned long total_bits_out = 0;

void push_bit(unsigned char bit_val) {
    if (bit_val) {
        tx_buffer[tx_byte_idx] |= (1 << (7 - bit_cursor));
    }
    bit_cursor++;
    total_bits_out++;

    if (bit_cursor == 8) {
        bit_cursor = 0;
        tx_byte_idx++;
        if (tx_byte_idx < sizeof(tx_buffer)) {
            tx_buffer[tx_byte_idx] = 0;
        }
    }
}

void emit_huffman_code(unsigned int code, unsigned char bit_len) {
    int i;
    for (i = (int)bit_len - 1; i >= 0; i--) {
        push_bit((unsigned char)((code >> i) & 0x01));
    }
}

void emit_raw_16bit(int val) {
    int b;
    for (b = 15; b >= 0; b--) {
        push_bit((unsigned char)(((unsigned int)val >> b) & 0x01));
    }
}

void encode_delta(int delta) {
    unsigned char i;
    unsigned char found = 0;
    unsigned char esc_code = 0;
    unsigned char esc_len = 0;
    unsigned char esc_found = 0;

    for (i = 0; i < HUFF_TABLE_SIZE; i++) {
        if (huff_deltas[i] == ESC_SENTINEL) {
            esc_code = huff_codes[i];
            esc_len = (unsigned char)huff_lens[i];
            esc_found = 1;
        }
        if (huff_deltas[i] == delta) {
            emit_huffman_code((unsigned int)huff_codes[i], (unsigned char)huff_lens[i]);
            found = 1;
            break;
        }
    }

    if (!found && esc_found) {
        emit_huffman_code((unsigned int)esc_code, esc_len);
        emit_raw_16bit(delta);
    }
}

void uart_init_9600(void) {
    /* 8MHz clock, 9600 baud -> UBRR = 51 */
    UCSRA = 0x00;
    UCSRB = (1 << TXEN);
    UCSRC = (1 << URSEL) | (1 << UCSZ1) | (1 << UCSZ0);
    UBRRH = 0x00;
    UBRRL = 51;
}

void uart_send_byte(unsigned char data) {
    while (!(UCSRA & (1 << UDRE)));
    UDR = data;
}

void uart_send_flash_str(flash char *str) {
    while (*str) {
        uart_send_byte((unsigned char)(*str++));
    }
}

void uart_send_ram_str(char *str) {
    while (*str) {
        uart_send_byte((unsigned char)(*str++));
    }
}

void main(void) {
    unsigned int idx;
    unsigned int valid_bytes;
    int prev_val, curr_val, delta;
    char out[80];
    char hbuf[8];

    uart_init_9600();

    for (idx = 0; idx < sizeof(tx_buffer); idx++) {
        tx_buffer[idx] = 0;
    }
    tx_byte_idx = 0;
    bit_cursor = 0;
    total_bits_out = 0;

    /* Store first sample as 16-bit reference */
    prev_val = raw_samples[0];
    emit_raw_16bit(prev_val);

    /* Delta encoding + truncated static Huffman bit packing */
    for (idx = 1; idx < SAMPLE_COUNT; idx++) {
        curr_val = raw_samples[idx];
        delta = curr_val - prev_val;
        encode_delta(delta);
        prev_val = curr_val;
    }

    valid_bytes = (bit_cursor > 0) ? (tx_byte_idx + 1) : tx_byte_idx;

    uart_send_flash_str("IoT Compression Demo (ATmega32 @ 8MHz)\r\n");
    uart_send_flash_str("Raw Bytes: ");

    sprintf(out, "%u | Compressed Bytes: %u | Total Bits: %lu\r\n",
            (unsigned int)(SAMPLE_COUNT * 2),
            (unsigned int)valid_bytes,
            total_bits_out);
    uart_send_ram_str(out);

    uart_send_flash_str("Packed Hex: ");
    for (idx = 0; idx < valid_bytes; idx++) {
        sprintf(hbuf, "%02X ", tx_buffer[idx]);
        uart_send_ram_str(hbuf);
    }
    uart_send_flash_str("\r\n");

    while (1) {
    }
}