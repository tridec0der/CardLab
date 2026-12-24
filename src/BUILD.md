# Building CardLab 191.0

This directory contains the panel, script template, compiled-in reference data and optional asset tools. The installer source is one level up. See the root LICENSE and NOTICE for scope. The published release remains a separate, unchanged binary download.

## Windows x64

Use Visual Studio 2022 Build Tools with Desktop development with C++, a Windows SDK, .NET Framework 4.x and Python 3.11 or later on PATH. Download [vise.h](https://raw.githubusercontent.com/letilav0/VISE/76e5dab6a5d1f429a4323a86f4b5f10b5ce341d9/sdk/include/vise.h) separately. The build checks its SHA-256. No game installation is needed to compile.

Open an x64 Native Tools Command Prompt in this directory. Adjust the paths to your local files.

```bat
build.cmd --sdk "D:\SDK\vise.h"
```

This produces out\CardLabPanel.asi and out\CardLab.luau with a generic card type label. The smoke test loads the newly built module into a mock VISE host, checks HUD registration and shuts down. It does not start the game.

To use the original display strings and compile the installer and uninstaller, supply the [191.0 release ZIP](https://github.com/tridec0der/CardLab/releases/tag/v191.0) as the second option.

```bat
build.cmd --sdk "D:\SDK\vise.h" --release "D:\Downloads\CardLab-191.0.zip"
```

The script verifies the archive, reads two display strings and extracts files.sha256. The card script and C++ card table are generated from the editable .in templates. samples.inc holds normalized 14 by 22 RGB reference vectors in slot order, followed by the card back and covers. Keep slot ordering consistent across all three tables. The panel uses the foreground game grid for selection and draws through VISE or a click-through window. No network service is required at runtime.

The installer embeds the original file manifest. A locally compiled binary may differ from the official binary. To distribute a modified build, stage your own Files directory and regenerate files.sha256 with one lowercase SHA-256 digest, two spaces and a forward-slash relative path per file. Review paths before compiling Setup.cs with that resource. Only include material you can distribute. From this directory after building, use the following for a revised manifest in out.

```bat
"%WINDIR%\Microsoft.NET\Framework64\v4.0.30319\csc.exe" /nologo /optimize+ /resource:out\files.sha256,list /out:out\Install.exe ..\Setup.cs
copy /y out\Install.exe out\Uninstall.exe
```

## Optional asset pipeline

These are developer tools. They require separate source artwork or matching texture templates. The repository does not include a complete original art workspace or a one-command rebuild of the asset pack. Run tools from this directory in a scratch checkout.

- Use Node.js with sharp installed locally. Place numbered 001.jpg through 480.jpg and back.png in work/art. Run node qpack.cjs, then node qfix.cjs for corrected slots. The tools write 768 by 1024 RGBA surfaces to work/qraw and viewer images to work/qbuild.
- Run node nativepack.cjs for the atlas mip chains in work/nativeuv. nativewidth.json selects the mapped pickup slots. Run node material.cjs to generate five foil tiers in work.
- vivid.cjs uses the original ordered pack scans in work/packsrc and work/cover19.jpg. av.cjs accepts an array of eight input paths in work/avn.json. The crop coordinates are specific to the original scans. Adjust the order and boxes for replacement images.
- textures.py needs NumPy, Pillow, ispc_texcomp 1.0.1 and the [VISE tools](https://github.com/letilav0/VISE/tree/76e5dab6a5d1f429a4323a86f4b5f10b5ce341d9/scripts). Make scripts/stream-texture and scripts/stream-prop available on PYTHONPATH. Use encode for menu cards, cover for set art, atlas for physical cards and make for foil masks. Pass the encoded bytes to pack with a matching .dgtex template and a new output path. Preserve dimensions, format, tiling and mip counts.
