# Simple Logger

Small project providing a thread-safe singleton `Logger` that writes timestamped messages to console and a file and counts message types.

## Features
- Singleton logger (single global instance opened once).
- Log levels: INFO, WARNING, ERROR, DEBUG, NONE.
- Writes to both `stdout` and a log file (default `log.txt` unless a filename is provided on initialization).
- Internal counters for errors, warnings, debug and info messages.
- Thread-safe writes via a mutex.

### Files
- `example.cpp` — small program that demonstrates the usage of the logger.
- `Logger.h` — Logger class declaration.
- `Logger.cpp` — Logger implementation.

### Build instructions (GCC/MinGW)
```bash
# Compile
g++ -std=c++17 -pthread Logger.cpp example.cpp -o example
# Run
./example
```

## Usage

```cpp
Logger &log = Logger::get_instance("mylog.txt");

log.log("Starting program", Logger::INFO);
log.log("A warning occurred", Logger::WARNING);
log.log("An error occurred", Logger::ERROR);

log.logFinish();
```