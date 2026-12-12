using UnrealBuildTool;
public class MozaPiloteEditorTarget : TargetRules
{
	public MozaPiloteEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("MozaPilote");
	}
}
