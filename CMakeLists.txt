prepare_source(newlib mirror/newlib-cygwin 9e09d6ed83cce4777a5950412647ccc603040409 newlib/libc/sys/efi64dos/framebuffer.c newlib.patch)
if(EFI64DOS_NEWLIB_SOURCE_ONLY)
    return()
endif()
set(NEWLIB_LIBC "${CMAKE_CURRENT_SOURCE_DIR}/upstream/newlib/libc")
# Both printf variants in the installed archive export __sbprintf.
add_library(efi64dos_printf OBJECT ${NEWLIB_LIBC}/stdio/vfprintf.c)
target_compile_definitions(efi64dos_printf PRIVATE __sbprintf=__sbprintf_float
    _COMPILING_NEWLIB __wchar_t=__newlib_wchar_t ${NEWLIB_CLOCK_FEATURES})
target_include_directories(efi64dos_printf SYSTEM PRIVATE "${NEWLIB_DIR}/include")
target_compile_options(efi64dos_printf PRIVATE ${COMMON_CFLAGS} -mcmodel=small -U_WIN32 -U_WIN64)

add_library(efi64dos_newlib STATIC
        src/sigaction.c
        ${NEWLIB_LIBC}/sys/efi64dos/crt0.S
        ${NEWLIB_LIBC}/sys/efi64dos/fcntl.S
        ${NEWLIB_LIBC}/sys/efi64dos/framebuffer.c
        # The installed archive's x86-64 assembly uses the SysV ABI.
        ${NEWLIB_LIBC}/string/memcpy.c
        ${NEWLIB_LIBC}/string/memset.c
        $<TARGET_OBJECTS:efi64dos_printf>
)
add_library(EFI64DOS::runtime ALIAS efi64dos_newlib)
set_target_properties(efi64dos_newlib PROPERTIES EXPORT_NAME runtime)
# The EDOS setjmp implementation saves 256 bytes of MS x64 state.
# Override only the machine header, retaining the installed Newlib headers.
set(jump_header "${CMAKE_CURRENT_SOURCE_DIR}/../tinycc/include/machine/setjmp.h")
configure_file("${jump_header}" edos-include/machine/setjmp.h COPYONLY)
install(FILES "${jump_header}" DESTINATION include/machine)
target_include_directories(efi64dos_newlib
    INTERFACE "$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/edos-include>"
    PRIVATE ${NEWLIB_LIBC}/string
    PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>" "$<INSTALL_INTERFACE:include>")
target_include_directories(efi64dos_newlib SYSTEM PUBLIC "${NEWLIB_DIR}/include")
target_compile_definitions(efi64dos_newlib INTERFACE __EFI64DOS__=1 __EDOS__=1)
target_compile_definitions(efi64dos_newlib PUBLIC
    ${NEWLIB_CLOCK_FEATURES} __wchar_t=__newlib_wchar_t)
target_compile_options(efi64dos_newlib PUBLIC
    ${COMMON_CFLAGS} -mcmodel=small -U_WIN32 -U_WIN64)
# edos-tcc supplies the ABI-correct Newlib and libm archive group.
# Relink consumers whenever the installed linker (including its archives) changes.
set_property(TARGET efi64dos_newlib APPEND PROPERTY INTERFACE_LINK_DEPENDS
    "$<BUILD_INTERFACE:${CMAKE_BINARY_DIR}/tinycc/edos-tcc>"
    "$<INSTALL_INTERFACE:$<INSTALL_PREFIX>/bin/edos-tcc>")

# Compile syscalls once in the final executable for its EFI64DOS_HEAP_SIZE.
set(SDK_SYSCALLS "${NEWLIB_LIBC}/sys/efi64dos/syscalls.c")
set(is_app "$<STREQUAL:$<TARGET_PROPERTY:TYPE>,EXECUTABLE>")
target_sources(efi64dos_newlib INTERFACE
    "$<BUILD_INTERFACE:$<${is_app}:${SDK_SYSCALLS}>>"
    "$<INSTALL_INTERFACE:$<${is_app}:$<INSTALL_PREFIX>/share/efi64dos/syscalls.c>>")

install(TARGETS efi64dos_newlib EXPORT efi64dosTargets ARCHIVE DESTINATION lib)
install(FILES include/account.h include/efi64dos.h include/os_api.h include/windows.h DESTINATION include)
install(FILES "${SDK_SYSCALLS}" DESTINATION share/efi64dos)
