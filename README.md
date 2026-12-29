# Joe's Calibrage

Analog-stick calibration for **Leaf** handhelds (**Miniloong Pocket 1** and
**Anbernic RG DS Plus**), built for the
[Leaf](https://github.com/Utility-Muffin-Research-Kitchen) launcher on xylem.
It measures the stick's real physical range, saves a per-device calibration
profile, and lets Leaf normalize the stick so games and apps see the full range.

This is a UMRK fork of [`Helaas/nextui-Joe-s-Calibrage-pak`](https://github.com/Helaas/nextui-Joe-s-Calibrage-pak),
retargeted from NextUI (Miyoo/TrimUI) to Leaf. The UI runs on **Catastrophe**
(Leaf's toolkit), so it inherits the launcher's theme, font, and chrome.

## The problem it solves

Analog sticks vary in physical throw and resting center from unit to unit.
Leaf ships built-in board defaults (`-1800..1800` centered at `0` with flat
`54` on MLP1 `retrogame_joypad`; `15..940` with deadzone floor `48` on RG DS
Plus `adc-joystick`) so the stick works out of the box. Joe's Calibrage
captures your unit's real range (and resting center on boards whose driver
does not center itself) when you want full travel tuned to your stick.

## How it works

1. **Capture** — the app reads the raw stick from the kernel input device
   (evdev `ABS_X` / `ABS_Y`) while you roll the stick around its edge. On MLP1
   the `rocknix-joypad` driver centers at boot and keeps zero at `0` with a
   deadzone floor of `54`, so only the edge range is captured; on RG DS Plus
   a second step captures the resting center as well.
2. **Profile** — it writes a calibration profile to the durable user-data tree:

   ```text
   $USERDATA_PATH/input/leaf-gamepad-calibration.json
   ```

   On MLP1 that resolves to
   `/mnt/sdcard/.userdata/mlp1/input/leaf-gamepad-calibration.json`, and on
   RG DS Plus to
   `/mnt/sdcard/.userdata/rgdsplus/input/leaf-gamepad-calibration.json`.
3. **Normalize** — Leaf's input proxy (`jawakad`) reads the profile and remaps
   `ABS_X`/`ABS_Y` to the full range on the virtual **Leaf Gamepad** with
   deadzone-aware per-axis scaling, so every consumer — RetroArch and the
   launcher alike — gets the corrected throw. The profile is loaded at
   launcher startup.

## Menu

Both supported boards have a single analog stick, so the UI is single-stick.

- **Test Stick** — live view of the stick position, to confirm what apps see.
- **Calibrate** — roll the stick around the edge, then press **A** to save.
- **View Values** — the current saved calibration and diagnostics.
- **Restore Backup** — restore a previous calibration backup.

Footer: **A** select / save, **B** back / cancel.

## Localization

The UI and engine messages are translated to Simplified Chinese and French, using
the same i18n shape as [Thing-File](../../Thing-File): English strings are the
keys (`T("Calibrate")` in the sources), `i18n/<lang>.po` is the single source of
truth, and `make i18n-build` converts it to the TSV table the app loads
(`build/i18n/<lang>.tsv`, staged into the pak's `res/i18n/` by
`make package-mlp1`).

At startup the language is resolved from `$UMRK_LANGUAGE`, falling back to
`$JAWAKA_LANGUAGE` (both exported by the Leaf launcher's `env.sh`); missing or
unknown means English. The first valid table wins, searched in this order:

1. `$USERDATA_PATH/joes-calibrage/i18n/<lang>.tsv` — live reviewer override
2. `$JOES_CALIBRAGE_I18N_DIR/<lang>.tsv` — native dev build dir
3. `<pak>/res/i18n/<lang>.tsv` — the packaged table (`launch.sh` runs with the
   pak directory as the working directory)

Maintenance: run `make i18n-pot` after any UI-string change (it rewrites
`i18n/joes-calibrage.pot` from the `T()` calls), keep `i18n/*.po` reviewed to
the `make i18n-check` coverage gate, then rebuild the TSVs. Chinese rendering
relies on the Leaf appearance-snapshot font carrying CJK glyphs (the same
shared Source Han face Thing-File uses), so no font ships in this pak.

## Building

Catastrophe and Jawaka resolve as workspace siblings (the canonical UMRK layout:
`joes-calibrage`, `Catastrophe`, `Jawaka` side by side). No submodules.

```bash
# Engine unit tests (toolkit-agnostic, runs on the host)
make test-native

# Cross-compile the aarch64 binary + assemble the .pak (Docker xylem-toolchain)
make package-platform PLATFORM=mlp1
#   -> build/mlp1/package/Joe's Calibrage.pak
make package-platform PLATFORM=rgdsplus
#   -> build/rgdsplus/package/Joe's Calibrage.pak

# Desktop dev build (needs the sibling Catastrophe checkout + brew SDL2)
make mac
```

Leaf stages the app for xylem (`xylem/stage-xylem.sh --bundled`), picking up
each board's package from `make package-platform PLATFORM=<board>`.

## License

MIT, inherited from the upstream project. See [LICENSE](LICENSE). Upstream
attribution to Helaas is retained; the calibration engine (capture math, config
parsing) is the upstream's, adapted here for Leaf's evdev input.
