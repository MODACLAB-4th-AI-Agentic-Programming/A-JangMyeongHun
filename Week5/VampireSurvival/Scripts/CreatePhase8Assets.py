import unreal

ASSET_TOOLS = unreal.AssetToolsHelpers.get_asset_tools()
ASSET_LIB = unreal.EditorAssetLibrary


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


def load_blueprint_class(asset_path):
    cls = ASSET_LIB.load_blueprint_class(asset_path)
    if cls:
        return cls
    bp = ASSET_LIB.load_asset(asset_path)
    if bp and hasattr(bp, "generated_class"):
        return bp.generated_class()
    return None


results = [
    create_actor_blueprint("BP_BossEnemy", "/Game/Survival/Enemies", "/Script/VampireSurvival.EnemyBase"),
]

try:
    spawn_bp = ASSET_LIB.load_asset("/Game/Survival/Spawners/BP_SpawnManager")
    spawn_cls = load_blueprint_class("/Game/Survival/Spawners/BP_SpawnManager")
    boss_cls = load_blueprint_class("/Game/Survival/Enemies/BP_BossEnemy")
    if spawn_bp and spawn_cls and boss_cls:
        spawn_cdo = unreal.get_default_object(spawn_cls)
        spawn_cdo.set_editor_property("boss_class", boss_cls)
        spawn_cdo.set_editor_property("boss_spawn_interval", 10.0)
        ASSET_LIB.save_loaded_asset(spawn_bp)
        results.append("configured /Game/Survival/Spawners/BP_SpawnManager boss_class")
    else:
        results.append("skipped BP_SpawnManager boss_class configuration")
except Exception as exc:
    results.append(f"failed BP_SpawnManager boss_class configuration: {exc}")

unreal.EditorLoadingAndSavingUtils.save_dirty_packages(True, True)
for result in results:
    unreal.log(f"Phase8 asset setup: {result}")
print(results)
