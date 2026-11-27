using UnrealBuildTool;

public class VRARCHERY : ModuleRules
{
	public VRARCHERY(ReadOnlyTargetRules target) : base(target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(
		[
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"HeadMountedDisplay",
			"UMG",
			"Slate",
			"SlateCore",
			"Niagara"
		]);
	}
}