using UnrealBuildTool;
public class MozaPilote : ModuleRules
{
	public MozaPilote(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "ProceduralMeshComponent", "ImageWrapper", "Json", "AudioExtensions" });
	}
}
