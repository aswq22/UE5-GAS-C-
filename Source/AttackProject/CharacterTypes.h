#pragma once

UENUM(BlueprintType)
enum class ETargetLockedState : uint8
{
    ELS_TargetLocked     UMETA(DisplayName = "TargetLocked"),
    ELS_UnTargetLocked   UMETA(DisplayName = "UnTargetLocked")
};