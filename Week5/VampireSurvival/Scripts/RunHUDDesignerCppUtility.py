import unreal

result = unreal.SurvivalEditorUtility.build_hud_designer_layout()
unreal.EditorLoadingAndSavingUtils.save_dirty_packages(True, True)
unreal.log(f"HUD designer C++ utility result: {result}")
print(result)
