"""Headless CI check for the Asset Import Validator plugin.

Imports every image in a folder (default: Content/RawAssets) into memory, nothing is saved, and
checks each imported asset with the plugin's rules. When any asset fails or cannot be imported the
script raises an error, which makes the commandlet exit with a non-zero code.

Run with (the folder argument is optional):
    UnrealEditor-Cmd <Project>.uproject -run=pythonscript -script="Content/Python/CI_AssetValidator.py <folder>" -nullrhi -unattended -stdout -AllowStdOutLogVerbosity
"""
import os
import sys

import unreal

IMAGE_EXTENSIONS = (".png", ".jpg", ".jpeg", ".tga")
DESTINATION_PATH = "/Game/CI_Validation"


def make_import_task(filename):
    task = unreal.AssetImportTask()
    task.set_editor_property("filename", filename)
    task.set_editor_property("destination_path", DESTINATION_PATH)
    task.set_editor_property("automated", True)
    task.set_editor_property("replace_existing", True)
    task.set_editor_property("save", False)
    return task


class ValidationFailed(Exception):
    pass


def main():
    if len(sys.argv) > 1:
        raw_assets_dir = os.path.abspath(sys.argv[1])
    else:
        raw_assets_dir = os.path.join(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_content_dir()), "RawAssets")
    if not os.path.isdir(raw_assets_dir):
        unreal.log_warning(f"[CI] No folder at {raw_assets_dir}; nothing to validate.")
        return

    files = sorted(
        os.path.join(raw_assets_dir, name).replace("\\", "/")
        for name in os.listdir(raw_assets_dir)
        if name.lower().endswith(IMAGE_EXTENSIONS)
    )
    if not files:
        unreal.log_warning(f"[CI] {raw_assets_dir} has no images; nothing to validate.")
        return

    tasks = [make_import_task(f) for f in files]
    unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks(tasks)

    failures = 0
    for task in tasks:
        source = os.path.basename(task.get_editor_property("filename"))
        imported_paths = task.get_editor_property("imported_object_paths")
        if not imported_paths:
            unreal.log_error(f"[CI] FAIL {source}: import failed.")
            failures += 1
            continue

        for path in imported_paths:
            asset = unreal.load_asset(path)
            errors = unreal.AssetImportValidatorLibrary.validate_asset(asset)
            if not errors:
                unreal.log(f"[CI] PASS {source}")
            else:
                failures += 1
                for error in errors:
                    unreal.log_error(f"[CI] FAIL {source}: {error}")

    unreal.log(f"[CI] {len(tasks)} file(s) checked, {failures} failure(s).")
    if failures:
        # sys.exit() is not usable here: the commandlet reports any SystemExit, even exit(0), as a
        # script error. An uncaught exception gives a non-zero exit code only when something failed.
        raise ValidationFailed(f"{failures} asset(s) failed validation.")


main()
