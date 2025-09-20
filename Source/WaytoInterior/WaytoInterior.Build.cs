using UnrealBuildTool;

public class WaytoInterior : ModuleRules
{
	public WaytoInterior(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"Slate",
			"SlateCore",
			"UMG",
			"RHI",
			"RenderCore"
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"ToolMenus",
			"EditorStyle",
			"EditorWidgets",
			"UnrealEd"
		});

		PublicIncludePaths.AddRange(new string[]
		{
			"WaytoInterior/Core",
			"WaytoInterior/Viewport",
			"WaytoInterior/UI",
			"WaytoInterior/Managers"
		});
	}
}