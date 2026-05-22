
#ifndef SRC_RC_H_
#define SRC_RC_H_


#include "main.h"

void configure_RECEIVE(void);
void configure_TRANSMIT(void);
void send_char(char c);
char receive_char(void);
void delay(int n);

#endif
