#include "comm/SerialPort.hpp"

#include <windows.h>

SerialPort::~SerialPort()
{
  close();
}

bool SerialPort::open(const char *portName, unsigned long baud)
{
  close();

  HANDLE h = CreateFileA(portName, GENERIC_WRITE, 0, nullptr,
                         OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (h == INVALID_HANDLE_VALUE)
    return false;

  DCB dcb = {};
  dcb.DCBlength = sizeof(DCB);
  if (!GetCommState(h, &dcb))
  {
    CloseHandle(h);
    return false;
  }
  dcb.BaudRate = baud;
  dcb.ByteSize = 8;
  dcb.Parity = NOPARITY;
  dcb.StopBits = ONESTOPBIT;
  if (!SetCommState(h, &dcb))
  {
    CloseHandle(h);
    return false;
  }

  handle_ = h;
  return true;
}

bool SerialPort::isOpen() const
{
  return handle_ != nullptr;
}

void SerialPort::sendByte(char c)
{
  if (!isOpen())
    return;
  DWORD written = 0;
  WriteFile(static_cast<HANDLE>(handle_), &c, 1, &written, nullptr);
}

void SerialPort::close()
{
  if (handle_ != nullptr)
  {
    CloseHandle(static_cast<HANDLE>(handle_));
    handle_ = nullptr;
  }
}