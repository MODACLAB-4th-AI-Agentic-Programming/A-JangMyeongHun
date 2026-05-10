import unreal

ASSET_TOOLS = unreal.AssetToolsHelpers.get_asset_tools()
ASSET_LIB = unreal.EditorAssetLibrary


def set_if_possible(obj, prop_name, value):
    try:
        obj.set_editor_property(prop_name, value)
        return True
    except Exception:
        return False


def set_canvas_slot(widget, position, size):
    slot = widget.slot
    set_if_possible(slot, "anchors", unreal.Anchors(0.0, 0.0, 0.0, 0.0))
    set_if_possible(slot, "position", unreal.Vector2D(position[0], position[1]))
    set_if_possible(slot, "size", unreal.Vector2D(size[0], size[1]))
    set_if_possible(slot, "alignment", unreal.Vector2D(0.0, 0.0))


def set_text(widget, text, size=18):
    try:
        widget.set_text(text)
    except Exception:
        set_if_possible(widget, "text", text)

    font = unreal.SlateFontInfo()
    set_if_possible(font, "size", size)
    set_if_possible(widget, "font", font)
    set_if_possible(widget, "color_and_opacity", unreal.SlateColor(unreal.LinearColor(0.92, 0.90, 0.84, 1.0)))


def make_text(tree, root, name, text, position, size, font_size=18):
    widget = tree.construct_widget(unreal.TextBlock, name)
    set_text(widget, text, font_size)
    root.add_child_to_canvas(widget)
    set_canvas_slot(widget, position, size)
    return widget


def make_bar(tree, root, name, position, size, percent, color):
    widget = tree.construct_widget(unreal.ProgressBar, name)
    widget.set_percent(percent)
    widget.set_fill_color_and_opacity(color)
    set_if_possible(widget, "bar_fill_type", unreal.ProgressBarFillType.LEFT_TO_RIGHT)
    root.add_child_to_canvas(widget)
    set_canvas_slot(widget, position, size)
    return widget


def create_hud_blueprint():
    asset_path = "/Game/Survival/UI/WBP_HUD"
    parent_class = unreal.load_class(None, "/Script/VampireSurvival.SurvivalHUDWidget")
    if not parent_class:
        parent_class = unreal.UserWidget

    if ASSET_LIB.does_asset_exist(asset_path):
        ASSET_LIB.delete_asset(asset_path)

    factory = unreal.WidgetBlueprintFactory()
    factory.set_editor_property("parent_class", parent_class)
    hud_bp = ASSET_TOOLS.create_asset("WBP_HUD", "/Game/Survival/UI", None, factory)
    if not hud_bp:
        raise RuntimeError("Failed to create /Game/Survival/UI/WBP_HUD")

    tree = hud_bp.widget_tree
    root = tree.construct_widget(unreal.CanvasPanel, "RootCanvas")
    tree.root_widget = root

    make_text(tree, root, "CharacterNameText", "Antonio Belpaese", (32, 24), (360, 28), 22)
    make_text(tree, root, "WeaponLabelText", "Weapon: Whip", (32, 56), (360, 22), 16)
    make_text(tree, root, "HPLabelText", "HP", (32, 88), (48, 22), 16)
    make_bar(tree, root, "HPBar", (82, 90), (300, 18), 0.78, unreal.LinearColor(0.85, 0.08, 0.12, 1.0))
    make_text(tree, root, "EXPLabelText", "EXP", (32, 118), (48, 22), 16)
    make_bar(tree, root, "EXPBar", (82, 120), (300, 14), 0.42, unreal.LinearColor(0.08, 0.48, 1.0, 1.0))
    make_text(tree, root, "LevelText", "Lv.1   EXP 0/10", (32, 144), (240, 22), 15)
    make_text(tree, root, "RunText", "Time 00:00   Kills 0   Boss 10.0s", (32, 168), (390, 22), 15)
    make_text(tree, root, "WeaponsText", "Weapons: Whip Lv.1", (32, 192), (560, 22), 14)

    try:
        unreal.KismetEditorUtilities.compile_blueprint(hud_bp)
    except Exception as exc:
        unreal.log_warning(f"Could not compile WBP_HUD immediately: {exc}")

    ASSET_LIB.save_loaded_asset(hud_bp)
    return "created designer layout for /Game/Survival/UI/WBP_HUD"


result = create_hud_blueprint()
unreal.EditorLoadingAndSavingUtils.save_dirty_packages(True, True)
unreal.log(f"HUD designer setup: {result}")
print(result)
