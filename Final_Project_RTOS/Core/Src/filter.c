#include "filter.h"

/* Filter buffers for 3 channels */
static uint16_t filter_buffer[3][FILTER_SIZE];
static uint8_t filter_index[3] = {0};
static uint32_t filter_sum[3] = {0};
static uint8_t filter_count[3] = {0};

void Filter_Init(void)
{
    /* Initialize all filter buffers to zero */
    for (uint8_t ch = 0; ch < 3; ch++)
    {
        for (uint8_t i = 0; i < FILTER_SIZE; i++)
        {
            filter_buffer[ch][i] = 0;
        }
        filter_index[ch] = 0;
        filter_sum[ch] = 0;
        filter_count[ch] = 0;
    }
}

uint16_t Filter_Update(uint8_t channel, uint16_t new_value)
{
    if (channel >= 3)
        return 0;

    /* Subtract oldest value from sum */
    filter_sum[channel] -= filter_buffer[channel][filter_index[channel]];

    /* Add new value to buffer and sum */
    filter_buffer[channel][filter_index[channel]] = new_value;
    filter_sum[channel] += new_value;

    /* Update index (circular buffer) */
    filter_index[channel] = (filter_index[channel] + 1) % FILTER_SIZE;

    /* Track number of valid samples (up to FILTER_SIZE) */
    if (filter_count[channel] < FILTER_SIZE)
    {
        filter_count[channel]++;
    }

    /* Return average */
    return (uint16_t)(filter_sum[channel] / filter_count[channel]);
}
