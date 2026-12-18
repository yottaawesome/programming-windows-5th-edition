# Programming Windows 5th edition source code

## Introduction

Source code contained in [Charles Petzold's](https://www.charlespetzold.com/) excellent [Programming Windows 5th edition](http://www.charlespetzold.com/pw5/). No representation is made that the source code belongs to me, it's simply reproduced here for convenience (so you don't need to dig up the physical media of the book) and remains the copyright of Charles Petzold. Consult `readme.txt` (the TXT that came with the book) for additional information.

## Building

You'll need Visual Studio 2026 with the _Desktop development with C++_ workload installed. Some samples use MFC, so you'll need to install the _C++ MFC for x64/x86 (Latest MSVC)_ Visual Studio component to build them (MFC is not installed by default in newer versions of Visual Studio). Open `src/AllProjects.sln` to build all the samples for x64. I strongly recommend using the `Show All Files` option in Solution Explorer when exploring the projects with Visual Studio so you can see the actual layout of the source files on disk.

## Summary of changes

* All samples have been updated to use Visual Studio 2026 and retargeted to use the latest Windows SDK. The long obsolete Visual Studio 6 .mak and legacy NMAKE files have all been removed. If you really need them for some reason, the old `*.dep`, `*.dsw`, and `*.dsp` files can be found in the earliest commits of this repo.
* Added a solution file `AllProjects.sln` that aggregates all the projects, allowing you to view everything from one solution rather than opening many different projects.
* An invalid free that was causing crashes in Chapter 9's Environ sample has been fixed.
* A crash in Chapter 10's PoePoem sample has also been fixed.
* Added a true-color fallback for Chapter 16's `AllColor`, `Bounce`, `Fader`, `Pipes`, and `Tunnel` samples. They redraw from the logical palette on modern displays while retaining native 256-color palette animation.
* I've updated the projects to remove deprecated compiler options that were causing noisy build warnings.
* All projects now target x64 (x86_x64) only. Nobody builds new x86 Windows apps anymore (except maybe malware authors), they are firmly in legacy territory, and Microsoft is gradually phasing out things like WOW64. If you really need the old configurations, commit `bc8030d05f326d18e8d4b67236dfcc9c5ff48b0d` was the last commit before these changes were made.
* All .c source files have been migrated to .cpp for better compiler support, given MSVC's historically uneven support of the C language. This required fixing some implicit conversions allowed in C but disallowed in C++.

## Considerations

Most samples still function thanks to Windows backwards compatibility. In Chapter 16, `AllColor`, `Bounce`, `Fader`, `Pipes`, and `Tunnel` use native palette animation on 256-color displays and repaint from the logical palette on true-color displays. `SysPal1`, `SysPal2`, and `SysPal3` still require a live 256-color system palette. To see the original system-palette behavior, use an older Windows environment with an 8-bit display driver and build the samples with a toolchain that targets that version of Windows.

Some samples generate deprecation and security warnings upon compilation, and I strongly recommend you heed those warnings if you intend to use any code in production. The main offenders are `GetVersion()` and various unsafe C-string manipulation functions. However, despite backwards compatibility, this is still decades old Win32 code from the era of Windows 98 -- always consult the [Windows API Index](https://docs.microsoft.com/en-us/windows/win32/apiindex/windows-api-list) for relevant and updated API usage notes, as some APIs may have since been deprecated, had their behaviour modified, or removed entirely in newer versions of Windows.

## Additional resources

### General

* [The Windows API Index](https://docs.microsoft.com/en-us/windows/win32/apiindex/windows-api-list)
* [Jeffrey Richter and Christophe Nasarre's Windows via C/C++ 5th edition](https://www.microsoftpressstore.com/store/windows-via-c-c-plus-plus-9780735639218). An excellent book on Windows system programming. [Source code repo here](https://github.com/yottaawesome/windows-via-c-cpp).

### Samples

* [Microsoft's Windows Classic Samples](https://github.com/microsoft/Windows-classic-samples)
* [Microsoft's C++ samples](https://docs.microsoft.com/en-us/samples/browse/?languages=cpp)

### Related technologies

* [Microsoft's COM and ATL](https://docs.microsoft.com/en-us/cpp/atl/introduction-to-com-and-atl)
* [Microsoft's Universal Windows Platform](https://learn.microsoft.com/en-us/windows/uwp/get-started/)
* [Microsoft's C++/WinRT](https://docs.microsoft.com/en-us/windows/uwp/cpp-and-winrt-apis/). A modern C++17 projection over the Windows Runtime APIs.
* [Microsoft's WinUI 3](https://docs.microsoft.com/en-us/windows/apps/winui/winui3/). WinUI 3 is Microsoft's latest native UI component.

### Tutorials and guides

* [Microsoft's Get Started with Win32 and C++](https://docs.microsoft.com/en-us/windows/win32/learnwin32/learn-to-program-for-windows)
* [Microsoft's Build desktop Windows apps using the Win32 API](https://docs.microsoft.com/en-us/windows/win32/)
* [Microsoft's Modernize Your Desktop Apps](https://docs.microsoft.com/en-us/windows/apps/desktop/modernize/). Contains advice and examples on applying the latest Windows 11 UI features to native Windows apps, including Win32 ones.
* [theForger's Win32 API Programming Tutorial](http://www.winprog.org/tutorial/). The tutorials are old, but still useful. Tutorial source code is available on that site as a zip, and I've [also got a repo of it](https://github.com/yottaawesome/forger-win32-tutorial).
* [ZetCode's Windows API tutorial](https://zetcode.com/gui/winapi/)
