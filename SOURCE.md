# Building eVRlution 0.1.0

Players only need **eVRlution-0.1.0-Full-Windows-x64.zip**. Developers should download **eVRlution-0.1.0-Full-Source.zip** from the same release. The automatic GitHub source downloads reflect the smaller release repository. This source archive contains the modified runtime, Windows build files, installer, icon mapping, model manifests, license files and launchers together.

## What goes where

- `Recompia/runtime/games/pkp` contains game-specific interaction code. Look in `input` for controls, `render` for hands, cards, devices, companions and tabletop, and `ui` for the VR Options panel.
- `Recompia/runtime/src/gfx/xr` contains the XR side of the renderer. `Recompia/game-build` builds the companion runtime DLL. This release targets the Recompia 0.16.0 Windows game host with 655360 game data.
- `distribution/Setup.cs` stages the install, verifies the original artwork, backs up existing files and restores them. `Pictures.cpp` checks the indexed resources in the player's extracted installation and writes local RGBA textures. `icons.map` contains file names, byte ranges, checksums and output ID lists. It contains no texture pixels.
- The completed models and print layouts are data inside the Full Windows ZIP. Extract it under FullDownload before repackaging. The art.sha256 manifest selects the exact prepared files. installed.sha256 covers those assets and all the icons reconstructed from a player’s own game files. FramePortrait.h replicates the original portrait sizing. The launchers directory contains Play eVRlution.bat, its VR settings file evr-performance.ini and Play-Flat.bat. Desktop play uses the existing controls.ini.

The runtime source snapshot comes from revision `d1a42ed6cd48eb990dcc5089e38e9a5a7662f369` of the modified tree. The public runtime identifies itself as `0.16.0-evrlution.0.1.0`. The upstream project is [Recompia](https://github.com/segadreamcat/Recompia). The release has no game executable or lifted game libraries.

## Windows x64 build

Extract to a short local path. Use a Visual Studio x64 Developer PowerShell with C++ build tools and Windows SDK, .NET Framework 4.8, Python 3.13, CMake, Ninja, LLVM 23.1.4 with clang-cl and lld-link, Git and vcpkg. Make the tool binaries available on PATH. The initial dependency fetch needs network access. Start beside this file in the **Source** archive. Use a clean output directory.

```powershell
Set-Location Recompia
python -m pip install -r recomp/requirements.txt
vcpkg install libvpx:x64-windows-static
pwsh -File tools/textures/scripts/fetch_third_party.ps1
pwsh -File tools/textures/scripts/build.ps1
$python = (Get-Command python.exe).Source
$vpx = Join-Path $env:VCPKG_ROOT 'installed/x64-windows-static'
cmake -S game-build -B build/rtdll -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=clang-cl -DCMAKE_CXX_COMPILER=clang-cl "-DNX_PYTHON=$python" "-DPython3_EXECUTABLE=$python" "-DNXRT_LIBVPX_ROOT=$vpx" -DPKP_RT_DLL=ON -DPKP_RELEASE=ON "-DPKP_VERSION=0.16.0-evrlution.0.1.0"
cmake --build build/rtdll --target pkp_rt
Set-Location ..
.\distribution\BuildHelpers.cmd
```

Set VCPKG_ROOT to your vcpkg folder first. CMake accepts offline dependency source directories through FETCHCONTENT_SOURCE_DIR_SDL3, ZSTD, VMA, VOLK, VULKAN_HEADERS and IMGUI (repeat the prefix for each). For a prebuilt texture library, pass its folder as NXRT_A2B_DIR. The installed game provides the companion ASTC decoder DLLs. Only the pkp_rt build target is needed here.

Get the **x64** loader from the [Khronos OpenXR 1.1.49 release](https://github.com/KhronosGroup/OpenXR-SDK-Source/releases/tag/release-1.1.49). Supply its extracted DLL path as the second argument below. Keep its license in the package. Use Python 3 to assemble a fresh output directory.

```powershell
python distribution/MakePlayer.py Recompia/build/rtdll/pkp_rt.dll C:/OpenXR/x64/openxr_loader.dll FullDownload/kit/payload/assets/vr Player
Compress-Archive -Path Player/* -DestinationPath eVRlution-0.1.0-Full-Windows-x64.zip
Get-FileHash -Algorithm SHA256 eVRlution-0.1.0-Full-Windows-x64.zip
```

The interactive installer also accepts `Setup.exe install "C:\Games\MyGame"` and `Setup.exe restore "C:\Games\MyGame"`. Close the game before either operation. Keep installer files outside the game folder. Only named mod targets are swapped. Restoring preserves the replaced mod files in a retired folder.

Keep game files, saves, captures, local settings and logs out of distribution builds. The mod source license covers code. See [artwork credits](ARTWORK.md) for the separate art sources and conditions.
