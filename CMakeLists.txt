prepare_source(newlib mirror/newlib-cygwin 9e09d6ed83cce4777a5950412647ccc603040409 newlib/libc/stdio/vfprintf.c)
set(NEWLIB_LIBC "${CMAKE_CURRENT_SOURCE_DIR}/upstream/newlib/libc")
# Both printf variants in the installed archive export __sbprintf.
add_library(efi64dos_printf OBJECT ${NEWLIB_LIBC}/stdio/vfprintf.c)
target_compile_definitions(efi64dos_printf PRIVATE __sbprintf=__sbprintf_float
    _COMPILING_NEWLIB __wchar_t=__newlib_wchar_t ${NEWLIB_CLOCK_FEATURES})
target_include_directories(efi64dos_printf SYSTEM PRIVATE "${NEWLIB_DIR}/include")
target_compile_options(efi64dos_printf PRIVATE ${COMMON_CFLAGS} -mcmodel=small -U_WIN32 -U_WIN64)
