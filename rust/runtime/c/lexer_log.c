// `TSLexer.log` is variadic, so it formats the message here and hands the buffer to Rust.
// The remaining shims expose stdio and file handle APIs needed by the Rust port.
#include <stdarg.h>
#include <stdio.h>
#include "parser.h"

void ts_lexer_log_emit(const TSLexer *self, const char *buffer);

void ts_lexer__log(const TSLexer *self, const char *fmt, ...) {
  char buffer[TREE_SITTER_SERIALIZATION_BUFFER_SIZE];
  va_list args;
  va_start(args, fmt);
  vsnprintf(buffer, TREE_SITTER_SERIALIZATION_BUFFER_SIZE, fmt, args);
  va_end(args);
  ts_lexer_log_emit(self, buffer);
}

FILE *ts_runtime_stderr(void) {
  return stderr;
}

#ifdef _MSC_VER
// The MSVC headers inline these variadic CRT functions.
int ts_runtime_fprintf(FILE *file, const char *format, ...) {
  va_list args;
  va_start(args, format);
  int result = vfprintf(file, format, args);
  va_end(args);
  return result;
}

int ts_runtime_snprintf(char *buffer, size_t size, const char *format, ...) {
  va_list args;
  va_start(args, format);
  int result = vsnprintf(buffer, size, format, args);
  va_end(args);
  return result;
}
#endif

#ifdef _WIN32
#include <io.h>
#include <stdint.h>
#include <windows.h>

int _ts_dup(HANDLE handle) {
  HANDLE copy;
  HANDLE process = GetCurrentProcess();
  if (!DuplicateHandle(process, handle, process, &copy, 0, FALSE, DUPLICATE_SAME_ACCESS)) {
    return -1;
  }
  int fd = _open_osfhandle((intptr_t)copy, 0);
  if (fd < 0) {
    CloseHandle(copy);
  }
  return fd;
}
#endif
