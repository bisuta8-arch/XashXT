# Visual Studio 2022 Win32 build

This solution builds the two Windows game DLLs defined by the legacy Visual C++ 6.0 projects:

- `client/client.vcxproj` -> `temp/client/!release/client.dll`
- `server/server.vcxproj` -> `temp/server/!release/server.dll`

Open `XashXT-Win32.sln` in Visual Studio 2022 and select **Release | Win32**. The solution uses the Visual Studio 2022 v143 toolset and the Multi-Threaded DLL C runtime to retain the legacy projects' Win32 x86 and /MD settings.

The launcher project is intentionally not included yet. Its resource script includes `common.ver`, which is not present in this repository. The engine DLL `xash.dll` is also not present here; the launcher loads it at runtime. This solution therefore builds the client and server DLLs, not a complete runnable game distribution.

The original `.dsp` files remain unchanged. A few stale header entries from those project files are omitted from the new project item lists when the referenced header is absent from the repository; compilation will still report any genuinely required missing include.

CI builds both DLLs with MSBuild on Windows Server 2022 / Visual Studio 2022, targeting Win32 x86, and uploads them as a workflow artifact.
