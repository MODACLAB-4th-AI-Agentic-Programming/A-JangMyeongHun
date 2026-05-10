import unreal

ASSET_TOOLS = unreal.AssetToolsHelpers.get_asset_tools()
ASSET_LIB = unreal.EditorAssetLibrary


def recreate_hud_widget():
    asset_path = "/Game/Survival/UI/WBP_HUD"
    parent_class = unreal.load_class(None, "/Script/VampireSurvival.SurvivalHUDWidget")
    if not parent_class:
        return "missing /Script/VampireSurvival.SurvivalHUDWidget"

    if ASSET_LIB.does_asset_exist(asset_path):
        ASSET_LIB.delete_asset(asset_path)

    factory = unreal.WidgetBlueprintFactory()
    factory.set_editor_property("parent_class", parent_class)
    widget = ASSET_TOOLS.create_asset("WBP_HUD", "/Game/Survival/UI", None, factory)
    if not widget:
        return "failed /Game/Survival/UI/WBP_HUD"

    ASSET_LIB.save_loaded_asset(widget)
    return "created /Game/Survival/UI/WBP_HUD with SurvivalHUDWidget parent"


result = recreate_hud_widget()
unreal.EditorLoadingAndSavingUtils.save_dirty_packages(True, True)
unreal.log(f"HUD setup: {result}")
print(result)
