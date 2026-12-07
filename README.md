# Asset Import Validator (UE 5.6)

An editor plugin that checks assets against your project's rules **the moment they are imported**, and again whenever Unreal's Data Validation runs.

> Status: early (0.1.0). Today it checks textures; more asset types and auto-fix are planned.

## What it checks

| Asset | Rule | Default |
|---|---|---|
| Texture 2D | Name starts with a required prefix (case-sensitive) | `T_` |
| Texture 2D | Source image is an exact size | 1024×1024 |

Both rules are set in **Project Settings → Plugins → Asset Import Validator**.

## Where it runs

- **On import and re-import.** Problems go to the Output Log and to **Window → Message Log → Asset Import Validator** (click an entry to find the asset). What happens next is set by *Import Failure Action*:
  - *Log only*
  - *Log and notify* (default): one editor notification per import batch
  - *Log, notify and delete the asset*: newly imported assets only, re-imports are never deleted
- **In Data Validation:** right-click an asset or folder → *Validate Assets*, *Tools → Validate Data*, and validate-on-save or on-submit if your project turns those on.
- **From Blueprints and Python:** `UAssetImportValidatorLibrary::ValidateAsset` returns the list of broken rules, empty when the asset passes (Python: `unreal.AssetImportValidatorLibrary.validate_asset(asset)`).
- **In CI:** see below.

## Install

1. Copy `Plugins/AssetImportValidator` into your project's `Plugins` folder.
2. Open the project and rebuild when asked (it is a C++ plugin).
3. Make sure the plugin is enabled in **Edit → Plugins**.

## CI

`Content/Python/CI_AssetValidator.py` imports every image in a folder (default `Content/RawAssets`; pass another folder after the script path) into memory, checks it with the plugin, and makes the editor exit with a non-zero code if anything fails. Nothing is saved to the project.

```powershell
& "<Engine>\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "<Project>\AssetImportValid.uproject" -run=pythonscript -script="<Project>\Content\Python\CI_AssetValidator.py" -nullrhi -unattended -stdout -AllowStdOutLogVerbosity
```

The sample `RawAssets` folder deliberately contains textures that break the rules, so the check fails on it.

## License

See [LICENSE](LICENSE).
