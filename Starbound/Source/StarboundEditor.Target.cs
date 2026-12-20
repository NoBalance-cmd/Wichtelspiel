using UnrealBuildTool;
using System.Collections.Generic;

public class StarboundEditorTarget : Target
{
    public StarboundEditorTarget(TargetInfo Info) : base(Info)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildDefaultBuildSettings.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("Starbound");
    }
}
