using UnrealBuildTool;
public class MozaPiloteTarget : TargetRules
{
	public MozaPiloteTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("MozaPilote");
	}
}
