// Fill out your copyright notice in the Description page of Project Settings.

using UnrealBuildTool;
using System.Collections.Generic;

public class ArmyStratTarget : TargetRules
{
	public ArmyStratTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V7;

		// Match the installed engine's shared build environment (UE 5.8 defaults these to Error).
		CppCompileWarningSettings.UnreachableCodeWarningLevel = WarningLevel.Error;
		CppCompileWarningSettings.ReturnTypeWarningLevel = WarningLevel.Error;
		CppCompileWarningSettings.DanglingWarningLevel = WarningLevel.Error;

		ExtraModuleNames.AddRange( new string[] { "ArmyStrat" } );
	}
}
