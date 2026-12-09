# Lightweight STL Arduino library
A modular, exception-free implementation of selected C++ STL components - designed for microcontrollers with limited resources.

## Features
This library brings core STL functionality to Arduino platforms, including:
   - iostream-style output streams (cin, cout library for Arduino is included)
   - locale support for formatting
   - containers: vector, list, deque, queue, circular_buffer and map
   - robust error reporting via errorFlags, without exceptions

Unlike standard STL implementations, this library avoids dynamic exceptions that could crash your microcontroller. Instead, all supported classes report runtime issues through the errorFlags() method, allowing graceful error handling.

## Compatibility
Works across AVR, ESP32, and other Arduino-compatible platforms.

