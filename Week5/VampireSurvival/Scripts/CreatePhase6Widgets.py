import unreal

ASSET_TOOLS = unreal.AssetToolsHelpers.get_asset_tools()
ASSET_LIB = unreal.EditorAssetLibrary


def create_widget_blueprint(asset_name):
    package_path = "/Game/Survival/UI"
    asset_path = f"{package_path}/{asset_name}"
    if ASSET_LIB.does_asset_exist(asset_path):
        return f"skipped {asset_path}"

    parent_class = unreal.UserWidget
    factory = unreal.WidgetBlueprintFactory()
    factory.set_editor_property("parent_class", parent_class)
    widget = ASSET_TOOLS.create_asset(asset_name, package_path, None, factory)
    if not widget:
        return f"failed {asset_path}"

    ASSET_LIB.save_loaded_asset(widget)
    return f"created {asset_path}"


def create_actor_blueprint(asset_name, package_path, parent_class_path):
    asset_path = f"{package_path}/{asset_name}"
    if ASSET_LIB.does_asset_exist(asset_path):
        return f"skipped {asset_path}"

    parent_class = unreal.load_class(None, parent_class_path)
    if not parent_class:
        return f"missing parent {parent_class_path}"

    factory = unreal.BlueprintFactory()
    factory.set_editor_property("parent_class", parent_class)
    blueprint = ASSET_TOOLS.create_asset(asset_name, package_path, unreal.Blueprint, factory)
    if not blueprint:
        return f"failed {asset_path}"

    ASSET_LIB.save_loaded_asset(blueprint)
    return f"created {asset_path}"


results = [
    create_widget_blueprint("WBP_HUD"),
    create_widget_blueprint("WBP_LevelUpSelect"),
    create_actor_blueprint("BP_ExperienceGem", "/Game/Survival/Effects", "/Script/VampireSurvival.ExperienceGem"),
]

unreal.EditorLoadingAndSavingUtils.save_dirty_packages(True, True)
for result in results:
    unreal.log(f"Phase6 asset setup: {result}")
print(results)
