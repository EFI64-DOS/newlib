# EFI64-DOS Native C runtime

Provides the startup assembly and syscall implementation via [newlib.patch](newlib.patch), the [native API](include/efi64dos.h) and the `EFI64DOS::runtime` SDK target. The build also needs the target Newlib archives under `/usr/local/efi64dos-newlib/x86_64-elf`.

The runtime provides [process creation, exec, pipes and redirection](https://github.com/EFI64-DOS/system/blob/main/NATIVE_C.md#processes-and-pipes).
Rebuild the kernel, TinyCC and SDK together. If a cached upstream tree lacks
`SYS_GETUID` (or the `CALL(GETUID,...)` wrapper) in `newlib/libc/sys/efi64dos/syscalls.c`, preserve local edits and move that checkout
aside before configuring so CMake applies the current patch.

## Workspace build

This repository is part of the [EFI64-DOS organization](https://github.com/EFI64-DOS). Follow the [workspace clone instructions](https://github.com/EFI64-DOS/system#clone-the-workspace) and [build prerequisites](https://github.com/EFI64-DOS/system#build). Keep `newlib/` and `tinycc/` alongside `system/` and run the following commands from their parent directory.

```sh
cmake -S system -B cmake-build-debug -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/system/x86_64-efi-toolchain.cmake"
cmake --build cmake-build-debug --target efi64dos_newlib -j4
```

CMake fetches the revision pinned in [CMakeLists.txt](CMakeLists.txt) into the ignored `upstream/` directory. Existing checkouts are preserved.

The SDK uses the host EDOS linker to select Newlib objects. The runtime target provides per-application syscalls and the EDOS machine header for the 256-byte x64 jump buffer. Use the installed SDK headers before the external Newlib include directory when compiling static libraries.

## License

Original EFI64-DOS contributions use [GPL-2.0-only](LICENSE).

[GitHub mirror at 9e09d6e](https://github.com/mirror/newlib-cygwin/tree/9e09d6ed83cce4777a5950412647ccc603040409/newlib) · [Newlib notices](licenses/Newlib-4.3.0.txt) · [additional notices](licenses/Newlib-stdio.txt)

The kernel and native application targets compile Newlib's vfprintf from source. The application also uses its C versions of memcpy and memset. This product includes software developed by the University of California, Berkeley. The separate EFI64-DOS startup, syscall and framebuffer files added by `newlib.patch` are GPL-2.0-only. The patch contains no upstream source files.
