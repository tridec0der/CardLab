# CardLab 191.0

**480 cards · 18 sets · Windows x64 · Story mode**

Turn the collectible cards of Vice City into a pocket-monster trading card collection. Find cards around the map, turn them in the light to see the foil and fill your binder one pickup at a time. Your existing discoveries carry over.

**[Download CardLab-191.0.zip](https://github.com/tridec0der/CardLab/releases/download/v191.0/CardLab-191.0.zip)** · [Release notes](https://github.com/tridec0der/CardLab/releases/tag/v191.0) · [Report a problem](https://github.com/tridec0der/CardLab/issues)

![A discovered card with its set artwork, attacks and rarity in Collections](Collections.png)

## Before you install

**Tested on VODKA 0.9.2 with VISE core 0.7.1 and Americas 1.0.2.1** on Windows x64. Launch story mode once with VISE working before adding CardLab. Check that both `vise-luau.asi` and `vise-textures.asi` are in the runner’s `plugins` folder. You’ll need about 5 GB free. The installer uses Windows .NET Framework 4.x. Manual installation is available below.

## Quick start

1. Close the game and launcher. Back up your saves and any existing mods. Check the [requirements](#compatibility) below.
2. Download **CardLab-191.0.zip** above. Choose **Extract All** and open the extracted folder. GitHub’s automatic source downloads leave out the game files.
3. Double-click **Install.exe**. Press **Enter** to use `%LOCALAPPDATA%\VODKA` or paste the folder containing `vodka.exe`. You can also drag that folder onto **Install.exe**.
4. Check the path, type **Y** and press **Enter**. Wait for **Installed and verified**. Keep the extracted folder for uninstalling.
5. Use **Prepare & Play** in the launcher and start story mode. Open **Progress → Collections → Collectible Cards** and select a discovered card. Its stats appear automatically. Press **R3** or **C** to flip it.

New save? Find a first card to reveal its set. For a quick art preview, try **Ctrl + F6** with the VISE HUD available. Previewing cards does not unlock them.

<details>
<summary><strong>Prefer drag and drop?</strong></summary>

Close the game. Open the extracted <code>Files</code> folder. Copy <strong>mods</strong>, <strong>scripts</strong> and <strong>plugins</strong> together into the folder containing <code>vodka.exe</code>. Merge folders. If Windows asks to replace a file, stop and back up the previous version first. Check these paths relative to the runner folder.

```text
plugins\CardLabPanel.asi
scripts\CardLab.luau
scripts\CardLabArt\001.jpg
mods\textures\CardLab-World\
```

The other four CardLab texture folders are required too. Keep the folder names intact. No files go in the game archives.
</details>

## What you’ll find

- **On the map** — Existing pickups have new fronts, backs and foil finishes that vary with rarity. Inspect a card to read its description.
- **In your binder** — Each set has pack artwork. Undiscovered cards stay covered. Found cards show their number, type, set, illustrator and year.
- **On both sides** — The detail panel shows HP, abilities and attacks where applicable, weakness, resistance, retreat cost and rarity. No separate tray app is needed.

![Inspecting a foil card in the world](Pickup.png)

## Compatibility

| Component | Reference setup |
| --- | --- |
| Platform | Windows x64, single-player story mode, English text |
| Game | Americas build **1.0.2.1** |
| Runner | **VODKA 0.9.2** with **VISE core 0.7.1** |
| Required plugins | `plugins\vise-luau.asi` and `plugins\vise-textures.asi` |
| Display | A visible, unobstructed collection grid. Start with 16:9 windowed or borderless mode |
| Storage | Allow 5 GB free for the download, extraction and installed files |

Start with a working runner and [VISE](https://github.com/letilav0/VISE) installation. The game, runner and required VISE components are separate. Setup checks for the required files. It cannot confirm their versions. Check the first lines of `vise.log` for the core version and matched game build. Card recognition was tested offline at 720p, 1350p and 1440p with all 480 cards on both sides. This checks matching under simulated conditions. Other builds, modified menu layouts and ultrawide displays are unverified. No online support.

## Controls

| Screen | Input | Action |
| --- | --- | --- |
| Collections | R3 / C | Flip the selected card while keeping its stats visible |
| Pickup inspection | F / R / Ctrl | Show text / flip / put away with default keyboard bindings |
| Story mode | F6 / Ctrl + F6 | Open or close the extra viewer / preview all cards |
| Extra viewer | Arrows or D-pad | Left and right change cards. Up and down change sets |
| Extra viewer | C, R or R3 / F7 | Flip / jump to the next found card |
| Story mode | Ctrl + F7 | Stop tracking and close the extra viewer |

## How the panel works

CardLabPanel checks parts of the visible card grid and preview while the game is in focus. It compares pixels in memory with local card references. It saves no screenshots and sends no data. The panel covers the original stats table. It uses the VISE HUD when available and a click-through Windows overlay when the HUD is unavailable. Recognition can briefly lag during menu transitions. Pickup text is separate.

## Troubleshooting

| Symptom | What to check |
| --- | --- |
| The installer stops | Extract the whole ZIP. Select the runner folder, one level above plugins. If a file is damaged, download again. If a file differs, back it up before upgrading. |
| Original artwork or a crash opening Collections | Check for nested folders like `mods\mods`. Temporarily move competing texture packs out of the runner. Restart and allow extra time for the textures to load. |
| Old numbers or missing panel | Focus the game, clear anything covering the grid and select a found card. Try borderless 16:9. Check `vise.log` for **loaded plugin 'CardLabPanel.asi'**. |
| Artwork works but text or F6 is missing | Check that VISE loaded the Luau plugin and CardLab script. Frame generation can disable the extra viewer’s HUD. Try the regular Collections screen. |
| Still stuck | [Open an issue](https://github.com/tridec0der/CardLab/issues) with the versions, resolution, card and steps to reproduce. Remove personal paths from log excerpts. |

## Update or remove

Close the game and launcher. Run **Uninstall.exe** from the extracted release, select the same runner folder and type **Y**. It removes only matching files from this version. Modified files and empty folders may remain. To update, remove the previous version first. Exit any older CardLab tray helper.

For manual removal, remove only the CardLab files listed below after backing up your changes.

- `plugins\CardLabPanel.asi`, `scripts\CardLab.luau` and `scripts\CardLabArt`
- Under `mods\textures` remove **CardLab-World**, **CardLab-Test**, **CardLab-Extra**, **CardLab-Clubs** and **CardLab-Undiscovered**.

Leave the loader, other mods and saves in place. [Installer source](Setup.cs) · [Download checksum](SHA256SUMS.txt)

## Credits

An independent fan project by [tridec0der](https://github.com/tridec0der). Card illustrations and pack designs belong to their respective artists and rights holders. Card details are drawn from the community trading card database. This project is unaffiliated with the game publisher and card creators.
