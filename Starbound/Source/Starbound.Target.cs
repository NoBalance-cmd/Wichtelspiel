using UnrealBuildTool;
using System.Collections.Generic;

public class StarboundTarget : Target
{
    public StarboundTarget(TargetInfo Info) : base(Info)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildDefaultBuildSettings.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("Starbound");
    }
}
