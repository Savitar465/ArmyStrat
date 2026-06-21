// Fill out your copyright notice in the Description page of Project Settings.

using UnrealBuildTool;
using System.Collections.Generic;

public class ArmyStratEditorTarget : TargetRules
{
	public ArmyStratEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V7;

		// Match the installed engine's shared editor build environment (UE 5.8 defaults these to Error).
		CppCompileWarningSettings.UnreachableCodeWarningLevel = WarningLevel.Error;
		CppCompileWarningSettings.ReturnTypeWarningLevel = WarningLevel.Error;
		CppCompileWarningSettings.DanglingWarningLevel = WarningLevel.Error;

		ExtraModuleNames.AddRange( new string[] { "ArmyStrat" } );
	}
}
