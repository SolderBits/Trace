#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/pio.h"
#include "hardware/dma.h"
#include "hardware/clocks.h"

#define OE 10
#define RATE 1000000u
static uint32_t samples[4096];

int main(void) {
    gpio_init(OE);
    gpio_put(OE, 1);
    gpio_set_dir(OE, GPIO_OUT);
    stdio_init_all();
    PIO p = pio0;
    uint sm = pio_claim_unused_sm(p, true);
    int ch = dma_claim_unused_channel(true);
    const uint16_t insn = pio_encode_in(pio_pins, 8);
    const struct pio_program program = {.instructions=&insn, .length=1, .origin=-1};
    uint off = pio_add_program(p, &program);
    for (uint i=0; i<8; i++) {
        pio_gpio_init(p, i);
        gpio_disable_pulls(i);
    }
    pio_sm_set_consecutive_pindirs(p, sm, 0, 8, false);
    pio_sm_config cfg = pio_get_default_sm_config();
    sm_config_set_wrap(&cfg, off, off);
    sm_config_set_in_pins(&cfg, 0);
    sm_config_set_in_shift(&cfg, true, true, 32);
    sm_config_set_fifo_join(&cfg, PIO_FIFO_JOIN_RX);
    sm_config_set_clkdiv(&cfg, (float)clock_get_hz(clk_sys)/RATE);
    dma_channel_config dc = dma_channel_get_default_config(ch);
    channel_config_set_transfer_data_size(&dc, DMA_SIZE_32);
    channel_config_set_read_increment(&dc, false);
    channel_config_set_write_increment(&dc, true);
    channel_config_set_dreq(&dc, pio_get_dreq(p, sm, false));
    for (;;) {
        if (getchar_timeout_us(10000) != 'C') continue;
        pio_sm_init(p, sm, off, &cfg);
        gpio_put(OE, 0);
        sleep_us(5);
        dma_channel_configure(ch, &dc, samples, &p->rxf[sm], sizeof samples/4, true);
        pio_sm_set_enabled(p, sm, true);
        dma_channel_wait_for_finish_blocking(ch);
        pio_sm_set_enabled(p, sm, false);
        gpio_put(OE, 1);
        puts("TRACE1");
        for (size_t i=0; i<sizeof samples/4; i++)
            printf("%08lx\n", (unsigned long)samples[i]);
        puts("END");
        fflush(stdout);
    }
}
