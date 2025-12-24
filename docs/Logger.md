Logger API reference
=====================

Overview
--------
This document summarizes the `Logger` class found in `Logger.h` / `Logger.cpp`.
It describes the intended public API, behavior, and usage patterns so you can use the logger without inspecting source code each time.

Logger
------------------
Purpose: Provide a single, thread-safe logger instance that writes timestamped messages to both console and a file.

Primary concepts
- Singleton lifetime: The logger uses a single instance and the filename provided when first obtaining the instance is used to open the log file. Subsequent calls to the getter typically ignore the filename argument.
- Levels: Typical levels are `INFO`, `WARNING`, `ERROR`, `DEBUG`, and `NONE` (used for messages that shouldn't get a level prefix).
- Counters: The logger keeps counts of errors, warnings, debug messages, and info messages. These counts are useful for summaries and final reporting.

Public methods (typical)
- `static Logger &get_instance(const std::string &file = "log.txt")`
  - Returns the singleton logger instance; on first call opens the `file` for appending.
- `void log(const std::string &message, Level level = INFO)`
  - Writes a timestamped line to both stdout and the log file. When `level == NONE`, the message is written without the level/timestamp formatting.
- `void log_finish()`
  - Writes a final summary line including counts of errors, warnings, debug and info messages.
- `int get_errors()` / `get_warnings()` / `get_debug_messages()` / `get_info_messages()`
  - Return the recorded counts.

Thread-safety
-------------
- Logging writes are guarded by a mutex to ensure that complete log entries are not interleaved between threads.

Timestamp generation
--------------------
- The logger generates timestamps (typical format: `YYYY-MM-DD HH:MM:SS`) using `std::chrono` and `std::localtime`.
- Note: `std::localtime` may not be thread-safe on all platforms. In this project it is safe if called under the same mutex used for logging.