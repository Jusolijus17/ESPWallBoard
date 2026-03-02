#pragma once
#include <ESPTelnet.h>

class TelnetLogger : public Print {
private:
  ESPTelnet telnet;

public:
  void begin(uint16_t port = 23) {
    telnet.begin(port);
  }

  void loop() {
    telnet.loop();
  }

  // Redirige vers Telnet ET Serial (utile pour debug initial)
  size_t write(uint8_t c) override {
    Serial.write(c);
    telnet.print((char)c);
    return 1;
  }

  size_t write(const uint8_t *buf, size_t size) override {
    Serial.write(buf, size);
    for (size_t i = 0; i < size; i++) {
      telnet.print((char)buf[i]);
    }
    return size;
  }
};

extern TelnetLogger Logger;