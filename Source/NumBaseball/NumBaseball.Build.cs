using UnrealBuildTool;
using System.IO; 

public class NumBaseball : ModuleRules
{
	public NumBaseball(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		
		PublicDependencyModuleNames.AddRange(new string[] { 
			"Core", 
			"CoreUObject", 
			"Engine", 
			"InputCore",
			"UMG",        
			"Slate", 
			"SlateCore" 
		});

		PrivateDependencyModuleNames.AddRange(new string[] {  });

		
		PublicIncludePaths.AddRange(
			new string[] {
				ModuleDirectory,
				Path.Combine(ModuleDirectory, "Game"),
				Path.Combine(ModuleDirectory, "Player"),
				Path.Combine(ModuleDirectory, "UI")
			}
		);
	}
}