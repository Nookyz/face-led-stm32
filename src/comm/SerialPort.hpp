#pragma once

class SerialPort
{
public:
  SerialPort() = default;
  ~SerialPort();

  SerialPort(const SerialPort &) = delete;
  SerialPort &operator=(const SerialPort &) = delete;

  bool open(const char *portName, unsigned long baud);
  bool isOpen() const;
  void sendByte(char c);
  void close();

private:
  void *handle_ = nullptr; // HANDLE, hidden to keep windows.h out of the header
};