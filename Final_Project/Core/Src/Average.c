#include "Average.h"

// Initialize the average filter structure
// Sets index and sum to zero, clears the buffer, and marks it as not yet filled
void Average_Init(Average_t* filter) {
    filter->index = 0;
    filter->sum = 0;
    filter->filled = 0;

    // Clear all previous values to start fresh
    for(uint8_t i = 0; i < FILTER_SIZE; i++) {
        filter->buffer[i] = 0;
    }
}

// Add a new value to the filter and return the updated average
// Uses a circular buffer for efficiency: subtracts the oldest value, adds the new one
uint16_t Average_Update(Average_t* filter, uint16_t new_value) {
    // Remove the oldest value from the running sum
    filter->sum -= filter->buffer[filter->index];

    // Store the new value and update the sum
    filter->buffer[filter->index] = new_value;
    filter->sum += new_value;

    // Advance the buffer index, wrap around if we reach the end
    filter->index++;
    if(filter->index >= FILTER_SIZE) {
        filter->index = 0;
        filter->filled = 1;  // Mark that the buffer has wrapped around
    }

    // Compute the average
    if(filter->filled) {
        // Buffer full: divide by the full size
        return (uint16_t)(filter->sum / FILTER_SIZE);
    } else {
        // Buffer partially filled: divide by the number of samples we have so far
        return (uint16_t)(filter->sum / (filter->index == 0 ? FILTER_SIZE : filter->index));
    }
}

// Reset the filter completely
// Clears the buffer, resets sum and index, and marks it as not filled
void Average_Reset(Average_t* filter) {
    Average_Init(filter);  // Just reuse the init function
}
