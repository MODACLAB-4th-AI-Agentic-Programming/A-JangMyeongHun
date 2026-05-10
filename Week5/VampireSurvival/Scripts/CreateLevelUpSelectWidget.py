import unreal

ASSET_TOOLS = unreal.AssetToolsHelpers.get_asset_tools()
ASSET_LIB = unreal.EditorAssetLibrary


def recreate_level_up_widget():
    asset_path = "/Game/Survival/UI/WBP_LevelUpSelect"
    parent_class = unreal.load_class(None, "/Script/VampireSurvival.SurvivalLevelUpWidget")
    if not parent_class:
        return "missing /Script/VampireSurvival.SurvivalLevelUpWidget"

    if ASSET_LIB.does_asset_exist(asset_path):
        ASSET_LIB.delete_asset(asset_path)

    factory = unreal.WidgetBlueprintFactory()
    factory.set_editor_property("parent_class", parent_class)
    widget = ASSET_TOOLS.create_asset("WBP_LevelUpSelect", "/Game/Survival/UI", None, factory)
    if not widget:
        return "failed /Game/Survival/UI/WBP_LevelUpSelect"

    try:
        unreal.KismetEditorUtilities.compile_blueprint(widget)
    except Exception as exc:
        unreal.log_warning(f"Could not compile WBP_LevelUpSelect immediately: {exc}")

    ASSET_LIB.save_loaded_asset(widget)
    return "created /Game/Survival/UI/WBP_LevelUpSelect with SurvivalLevelUpWidget parent"


result = recreate_level_up_widget()
unreal.EditorLoadingAndSavingUtils.save_dirty_packages(True, True)
unreal.log(f"Level up widget setup: {result}")
print(result)
