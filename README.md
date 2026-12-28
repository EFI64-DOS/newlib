# EFI64-DOS kernel Newlib integration

**Deprecated for userland.** Use [musl libc](https://github.com/EFI64-DOS/musl-libc) for new applications. Rebuild existing applications and static libraries with the [current SDK](https://github.com/EFI64-DOS/system#install-the-userland-sdk).

Only the kernel uses the external Newlib headers and libraries under
`/usr/local/efi64dos-newlib/x86_64-elf`. CMake obtains vfprintf from the
pinned upstream tree and builds the kernel printf object. The legacy userland
patch and wrappers are retained here for reference.

Application startup, SDK headers and the TinyCC runtime now live in the
[musl port](https://github.com/EFI64-DOS/musl-libc).

## License

Original EFI64-DOS contributions use [GPL-2.0-only OR GPL-3.0-or-later](LICENSE).

[GitHub mirror at 9e09d6e](https://github.com/mirror/newlib-cygwin/tree/9e09d6ed83cce4777a5950412647ccc603040409/newlib) · [Newlib notices](licenses/Newlib-4.3.0.txt) · [additional notices](licenses/Newlib-stdio.txt)

The kernel compiles Newlib's vfprintf from source. This product includes software developed by the University of California, Berkeley. The separate EFI64-DOS startup, syscall and framebuffer files added by `newlib.patch` and the legacy SDK headers use the [MIT License](LICENSE.MIT). The patch contains no upstream source files.
