import unreal

ASSET_TOOLS = unreal.AssetToolsHelpers.get_asset_tools()
ASSET_LIB = unreal.EditorAssetLibrary


def create_blueprint(asset_name, package_path, parent_class_path):
    asset_path = f"{package_path}/{asset_name}"
    if ASSET_LIB.does_asset_exist(asset_path):
        return f"skipped {asset_path}"

    parent_class = unreal.load_class(None, parent_class_path)
    if not parent_class:
        return f"missing parent {parent_class_path}"

    factory = unreal.BlueprintFactory()
    factory.set_editor_property("parent_class", parent_class)
    bp = ASSET_TOOLS.create_asset(asset_name, package_path, unreal.Blueprint, factory)
    if not bp:
        return f"failed {asset_path}"

    ASSET_LIB.save_loaded_asset(bp)
    return f"created {asset_path}"


results = [
    create_blueprint("BP_SurvivalGameMode", "/Game/Survival/Core", "/Script/VampireSurvival.SurvivalGameMode"),
]

unreal.EditorLoadingAndSavingUtils.save_dirty_packages(True, True)
for result in results:
    unreal.log(f"GameMode setup: {result}")
print(results)
