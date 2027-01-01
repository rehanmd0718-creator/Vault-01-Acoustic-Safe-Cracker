#ifndef DIAL_READER_H
#define DIAL_READER_H

#include <Arduino.h>

namespace DialReader {

void begin();
int  update();
int  getValue();
int  getLastValue();
void syncLastValue();

}  // namespace DialReader

#endif  // DIAL_READER_H
